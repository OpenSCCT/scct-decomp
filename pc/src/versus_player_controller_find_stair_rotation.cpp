// versus_player_controller_find_stair_rotation.cpp -- APlayerController::FindStairRotation
#define PLAYER_CONTROLLER_MEMBERS void execFindStairRotation(FFrame &Stack, RESULT_DECL);
#include "versus_controller_layout.h"

#define TRACE_World 0x86
#define TRACE_Shot 0x286

INT appRound(FLOAT F);

// APlayerController::FindStairRotation: the pitch the view should drift to on stairs or a ramp.
// Two or three traces down from the eyes compare the floor ahead with the floor nearby. The view
// looks up for rising ground, down for falling ground.
void APlayerController::execFindStairRotation(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(DeltaTime);
    P_FINISH;

    if (!Pawn || DeltaTime > 0.33) {
        *(INT *)Result = Rotation.Pitch;
        return;
    }

    if (Rotation.Pitch > 32768)
        Rotation.Pitch = (Rotation.Pitch & 65535) - 65536;

    FCheckResult Hit(1.f);
    FVector Dir;
    {
        FRotator LookRot = Rotation;
        LookRot.Pitch = 0;
        Dir = LookRot.Vector();
    }
    FVector EyeSpot = Pawn->Location + FVector(0.f, 0.f, Pawn->BaseEyeHeight);
    FLOAT Height = Pawn->CollisionHeight + Pawn->BaseEyeHeight;
    FVector Slice(Pawn->CollisionRadius, Pawn->CollisionRadius, 1.f);
    FLOAT Reach = 2 * Height;
    XLevel->SingleLineCheck(Hit, this, EyeSpot + Dir * Reach, EyeSpot, TRACE_World, Slice);
    FLOAT Dist = 2 * Height * Hit.Time;
    INT StairRot = 0;
    if (Dist > 0.8f * Height) {
        FVector Slope = Dir * Dist;
        FVector Spot = EyeSpot + Slope * 0.5f;
        FLOAT Down = 3 * Height;
        XLevel->SingleLineCheck(Hit, this, Spot - FVector(0.f, 0.f, Down), Spot, TRACE_World,
                                Slice);
        if (Hit.Time < 1.f) {
            FLOAT FirstDown = Down * Hit.Time;
            if (FirstDown < 0.7f * Height - 6.f) {
                Spot = EyeSpot + Slope;
                XLevel->SingleLineCheck(Hit, this, Spot - FVector(0.f, 0.f, Down), Spot,
                                        TRACE_World, Slice);
                StairRot = Max(0, Rotation.Pitch);
                if (Down * Hit.Time < FirstDown - 10.f)
                    StairRot = 3600;
            } else if (FirstDown > 0.7f * Height + 6.f) {
                const FVector &PawnLoc = Pawn->Location;
                XLevel->SingleLineCheck(Hit, this, PawnLoc + Slope * 0.9f, PawnLoc, TRACE_Shot,
                                        GMath_Zero);
                if (Hit.Time == 1.f) {
                    Spot = EyeSpot + Slope;
                    XLevel->SingleLineCheck(Hit, this, Spot - FVector(0.f, 0.f, Down), Spot,
                                            TRACE_World, Slice);
                    StairRot = Min(0, Rotation.Pitch);
                    if (Down * Hit.Time > FirstDown + 10.f)
                        StairRot = -4000;
                }
            }
        }
    }

    INT Diff = Abs(Rotation.Pitch - StairRot);
    if (Diff > 0 && Level->TimeSeconds - GroundPitchTime > 0.25f) {
        FLOAT RotRate = 4.f;
        if (Diff < 1000)
            RotRate = 4000.f / Diff;
        RotRate = Min(1.f, RotRate * DeltaTime);
        StairRot = appRound(Rotation.Pitch * (1.f - RotRate) + StairRot * RotRate);
    } else {
        if (Diff < 10 && StairRot < 10)
            GroundPitchTime = Level->TimeSeconds;
        StairRot = Rotation.Pitch;
    }
    *(INT *)Result = StairRot;
}

// Scaffolding for the link, not part of the unit.
typedef void (APlayerController::*PlayerControllerNative)(FFrame &, RESULT_DECL);
PlayerControllerNative Driver_FindStair() { return &APlayerController::execFindStairRotation; }
