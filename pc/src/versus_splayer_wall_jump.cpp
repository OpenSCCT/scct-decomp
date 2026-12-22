// versus_splayer_wall_jump.cpp -- where a jump up between two walls leads
#include "versus_splayer_wall_jump_layout.h"

enum { TRACE_Wall = 0x1084 };      // the flags of the traces, name invented

// TraceWall (0x1a57e0) and FindWall (0x1a5910) are recorded from
// versus_splayercontroller_wall_jump_checks.cpp. They stand here because they are this function's
// own helpers and the link settles its registers from their bodies.

// Where a line meets a wall that lets a player jump off it. Name invented.
INT ASPlayerController::TraceWall(FVector &HitLocation, FVector &HitNormal, const FVector &End,
                                  const FVector &Start)
{
    FCheckResult Hit(1.0f);
    GetLevel()->SingleLineCheck(Hit, Pawn, End, Start, TRACE_Wall, GMath_Zero);
    HitLocation = Hit.Location;
    HitNormal = Hit.Normal;
    if (((End - Start) | HitNormal) > 0.0f)
        HitNormal = -HitNormal;
    return Hit.Actor && !Hit.Actor->Physics
           && (Hit.Actor != Level || !Hit.Material || !Hit.Material->bNoSplitJump);
}

// Whether a wall stands close to the pawn; the direction becomes the wall's normal. Name invented.
INT ASPlayerController::FindWall(FVector &Direction)
{
    FVector Start, End, HitLocation;
    Start = Direction * (Pawn->CollisionRadius - 1.0f) + Pawn->Location;
    Start.Z -= Pawn->CollisionHeight * 0.4f;
    End = Start + Direction * 18.0f;
    return TraceWall(HitLocation, Direction, End, Start);
}

// SBase.SPlayerController.CheckWallJump: the first jump takes the wall at hand, the second
// finds the middle between the two walls
void ASPlayerController::execCheckWallJump(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(X);
    P_GET_VECTOR(Y);
    P_GET_VECTOR(Z);
    P_GET_VECTOR_REF(HitNormal);
    P_FINISH;

    // FAKEMATCH: the original is not known here. This local is not used and leaves no code, but the
    // order of the terms in the distances below needs more values than the visible code holds.
    // execCheckGEForWallJump (0x1a6250) declares the same local at the same place.
    FCheckResult Hit(1.0f);
    *(INT *)Result = 0;

    FVector Start, End, FirstLocation, SecondLocation, FirstNormal, SecondNormal;
    INT bFront, bFirst, bSecond;
    FLOAT First, Second, Width, Reach;
    if (SBPawn->nJumpNumber == 1) {
        FVector Front = X;
        bFront = FindWall(Front);
        FirstNormal = Y;
        bFirst = FindWall(FirstNormal);
        SecondNormal = -Y;
        bSecond = FindWall(SecondNormal);
        if (bFirst == bSecond && bFirst > 0) {
            // The results are dropped. The shipped editor still makes both calls.
            FirstNormal.SafeNormal();
            SecondNormal.SafeNormal();
        } else if (bFirst > 0) {
            FirstNormal.Z = 0.0f;
            *HitNormal = FirstNormal;
            *(INT *)Result = 1;
        } else if (bSecond > 0) {
            SecondNormal.Z = 0.0f;
            *HitNormal = SecondNormal;
            *(INT *)Result = 1;
        } else if (bFront > 0) {
            Front.Z = 0.0f;
            *HitNormal = Front;
            *(INT *)Result = 1;
        }

        Start = Pawn->Location - Z * (Pawn->CollisionHeight * 0.4f - 153.0f);
        Start += Pawn->PrePivot - Pawn->GetClass()->GetDefaultActor()->PrePivot;
        End = Start + *HitNormal * 200.0f;
        if (TraceWall(FirstLocation, FirstNormal, End, Start) == 1) {
            DOUBLE Length = (Start - FirstLocation).Size();
            First = Length;
            End = Start - *HitNormal * 200.0f;
            if (TraceWall(SecondLocation, SecondNormal, End, Start) == 1) {
                DOUBLE Length = (Start - SecondLocation).Size();
                Second = Length;
                Width = First + Second;
                Reach = Pawn->CollisionRadius + 3.0f;
                if (Second >= Reach && First >= Reach)
                    *(INT *)Result = 0;
                if (Width >= 200.0f || Width <= 182.0f)
                    *(INT *)Result = 0;
            } else {
                *(INT *)Result = 0;
            }
        } else {
            *(INT *)Result = 0;
        }
    } else if (SBPawn->nJumpNumber == 2) {
        Start = Pawn->Location - Z * (Pawn->CollisionHeight * 0.4f);
        Start += Pawn->PrePivot - Pawn->GetClass()->GetDefaultActor()->PrePivot;
        End = Start + Y * 200.0f;
        if (TraceWall(FirstLocation, FirstNormal, End, Start) == 1) {
            DOUBLE Length = (Start - FirstLocation).Size();
            First = Length;
            End = Start - Y * 200.0f;
            if (TraceWall(SecondLocation, SecondNormal, End, Start) == 1) {
                DOUBLE Length = (Start - SecondLocation).Size();
                Second = Length;
                Width = First + Second;
                Reach = Pawn->CollisionRadius + 3.0f;
                if (Second < Reach) {
                    SecondNormal.Z = 0.0f;
                    *HitNormal = SecondNormal;
                } else if (First < Reach) {
                    FirstNormal.Z = 0.0f;
                    *HitNormal = FirstNormal;
                } else {
                    *(INT *)Result = 0;
                    return;
                }
                if (Width < 198.0f && Width > 180.0f) {
                    SBPawn->vVandammePos = (SecondLocation + FirstLocation) * 0.5f;
                    SBPawn->vVandammePos.Z += Pawn->CollisionHeight * 0.4f;
                    *(INT *)Result = 1;
                }
            }
        }
    }
}

// Scaffolding for the link, not part of the unit.
typedef void (ASPlayerController::*PlayerNative)(FFrame &Stack, RESULT_DECL);
void EscapeNative(PlayerNative);
void Driver_WallJumpChecks()
{
    EscapeNative(&ASPlayerController::execCheckWallJump);
}
