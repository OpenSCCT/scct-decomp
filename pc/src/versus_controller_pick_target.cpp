// versus_controller_pick_target.cpp -- AController::PickTarget, a script native
#define CONTROLLER_MEMBERS void execPickTarget(FFrame &Stack, RESULT_DECL);
#define LEVEL_MEMBERS ALevelInfo *GetLevelInfo() { return (ALevelInfo *)Actors(0); }
#include "versus_controller_layout.h"

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

#define TRACE_Shot 0x286

// Engine.GameInfo, as far as aiming uses it.
class AGameInfo : public AInfo {
public:
    BITFIELD unk_2f8_0 : 4;
    BITFIELD bTeamGame : 1;
};

// Engine.PlayerReplicationInfo, as far as aiming uses it.
class APlayerReplicationInfo : public AInfo {
public:
    BYTE       unk_2f8[0x3c8 - 0x2f8];
    ATeamInfo *Team;
};

// AController::PickTarget: the enemy pawn nearest to the aim that a shot can reach. The aim and
// the distance of the best target are given back.
void AController::execPickTarget(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT_REF(bestAim);
    P_GET_FLOAT_REF(bestDist);
    P_GET_VECTOR(FireDir);
    P_GET_VECTOR(projStart);
    P_GET_FLOAT(MaxRange);
    P_FINISH;

    APawn *pick = 0;
    FLOAT VerticalAim = *bestAim * 3.f - 2.f;
    FCheckResult Hit;
    MaxRange *= MaxRange;
    FVector ViewPoint = Pawn->Location;
    ViewPoint.Z += Pawn->EyeHeight;

    for (AController *next = XLevel->GetLevelInfo()->ControllerList; next;
         next = next->nextController) {
        if (next != this && next->Pawn && next->Pawn->Health > 0 && next->Pawn->bProjTarget
            && (!PlayerReplicationInfo || !next->PlayerReplicationInfo
                || !Level->Game->bTeamGame
                || PlayerReplicationInfo->Team != next->PlayerReplicationInfo->Team)) {
            const FVector &TargetLoc = next->Pawn->Location;
            FVector AimDir = next->Pawn->Location - projStart;
            FLOAT aim = FireDir | AimDir;
            if (aim > 0.f) {
                FVector FireDir2D = FireDir;
                FireDir2D.Z = 0.f;
                FireDir2D.Normalize();
                FLOAT aim2D = FireDir2D | AimDir;
                FLOAT FireDist = AimDir.SizeSquared();
                if (FireDist < MaxRange
                    || (bIsAPlayerController
                        && FovAngle != ((APlayerController *)this)->DefaultFOV)) {
                    FireDist = (FLOAT)sqrt(FireDist);
                    FLOAT Scale = 1.f / FireDist;
                    aim = Scale * aim;
                    if (aim > *bestAim) {
                        XLevel->SingleLineCheck(Hit, this, TargetLoc, ViewPoint, TRACE_Shot,
                                                GMath_Zero);
                        if (Hit.Actor) {
                            const FVector &PawnLoc = next->Pawn->Location;
                            XLevel->SingleLineCheck(
                                Hit, this, PawnLoc + FVector(0.f, 0.f, next->Pawn->EyeHeight),
                                ViewPoint, TRACE_Shot, GMath_Zero);
                        }
                        if (!Hit.Actor) {
                            pick = next->Pawn;
                            *bestAim = aim;
                            *bestDist = FireDist;
                        }
                    } else if (!pick && Scale * aim2D > *bestAim && aim > VerticalAim) {
                        XLevel->SingleLineCheck(Hit, this, TargetLoc, ViewPoint, TRACE_Shot,
                                                GMath_Zero);
                        if (Hit.Actor) {
                            const FVector &PawnLoc = next->Pawn->Location;
                            XLevel->SingleLineCheck(
                                Hit, this, PawnLoc + FVector(0.f, 0.f, next->Pawn->EyeHeight),
                                ViewPoint, TRACE_Shot, GMath_Zero);
                        }
                        if (!Hit.Actor) {
                            pick = next->Pawn;
                            *bestDist = FireDist;
                        }
                    }
                }
            }
        }
    }
    *(APawn **)Result = pick;
}

// Scaffolding for the link, not part of the unit.
typedef void (AController::*ControllerNative)(FFrame &, RESULT_DECL);
ControllerNative Driver_PickTarget() { return &AController::execPickTarget; }
