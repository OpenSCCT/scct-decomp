// ai_controller_focus.cpp -- AEAIController finds its place on a patrol way and looks where it looked before
// The names are invented.

#include "ai_controller_move_views.h"
#include "../../actor/info_points.h"
#include "../../actor/level_infos.h"
#include "../../actor/volumes.h"
#include "../../level/level.h"
#include "../../level/model.h"
#include "../../level/primitive.h"
#include "../../math/app_math.h"
#include "../../math/quat_conversions.h"
#include "../../math/segment_distance.h"
#include "../../mesh/skeletal_mesh.h"
#include "../../navigation/nav_mesh.h"
#include "../../engine/game_info_class.h"
#include "../../object/class.h"
#include "../../script/script_params.h"
#include "../interactions/interact_object.h"
#include "../mission/echelon_level_info.h"
#include "../objects/base_door.h"
#include "../objects/dummy_actor.h"
#include "../objects/furniture.h"
#include "../objects/machinery.h"
#include "../objects/weapon.h"
#include "../pawn/ai_pawn.h"
#include "../player/echelon_player_controller.h"
#include "ai_manager.h"
#include "goal.h"
#include "pattern.h"
#include "transition_controller.h"

// FindPatrolNumber -- the number of a patrol of the level, -1 when there is none. Retail has it only put in line.
inline INT FindPatrolNumber(ALevelInfo *Info, FName PatrolID)
{
    for (INT i = 0; i < Info->Patrols.Num(); i++) {
        if (Info->Patrols(i).ID == PatrolID)
            return i;
    }
    return -1;
}

// AEAIController::StopScriptedPatterns (0x29a4f0) -- ends the scripted patterns that lead a character. Invented name.
void AEAIController::StopScriptedPatterns(AEAIController *AI)
{
    AEchelonLevelInfo *Info = (AEchelonLevelInfo *)Level;
    for (INT i = 0; i < Info->Patterns.Num(); i++) {
        for (INT j = 1; j < 10; j++) {
            FPatternInfo &Entry = Info->Patterns(i);
            if (Entry.ScriptedPattern && ((AEPattern *)Entry.ScriptedPattern)->Members[j] == AI && !Entry.bNoStop
                && ((AEPattern *)Entry.ScriptedPattern)->CurrConvType != 3) {
                AEPattern *Scripted = (AEPattern *)Entry.ScriptedPattern;
                for (INT k = 1; k < 10; k++) {
                    if (Scripted->Members[k]) {
                        FName ID(Scripted->GetName(), FNAME_Add);
                        if (Scripted->Members[k] && ((AEAIController *)Scripted->Members[k])->GoalList)
                            ((AEAIController *)Scripted->Members[k])->GoalList->ResetScriptedPatternGoals(ID);
                    }
                }
                Scripted->eventStopPattern();
                Scripted->bInterrupted = 1;
                if (AI->Pattern && !(AI->Pattern->bInSearch || AI->Pattern->bInAttack))
                    AI->Pattern->SendPostSearchPatternEvent();
                break;
            }
        }
    }
}

// AEAIController::GetNextPatrolIndex (0x29efe0) -- the nearest point of a patrol, or the one after an index. Its name
// is invented.
UBOOL AEAIController::GetNextPatrolIndex(FName PatrolID, INT &Index, UBOOL &bBackward, UBOOL bNext)
{
    ALevelInfo *Info = Level;
    FLOAT Best = 1e10f;
    if (!bNext)
        Index = -1;
    INT i = FindPatrolNumber(Info, PatrolID);
    if (i < 0)
        return 0;
    FsPatrol &Patrol = Info->Patrols(i);
    if (!bNext) {
        for (INT j = 0; j < Patrol.Info.Num(); j++) {
            FLOAT Distance = (Patrol.Info(j)->Point->Location - EPawn->Location).Size();
            if (Distance < Best) {
                Best = Distance;
                Index = j;
            }
        }
    } else if (bBackward) {
        Index--;
    }
    if (Index == 0 || Index == Patrol.Info.Num() - 1)
        bBackward = 0;
    return 1;
}

// AEAIController::GetCurrentSubPath -- the same body as the copy at 0x29b8f0 that other files call.
inline FSubPath *AEAIController::GetCurrentSubPath()
{
    FSubPath *Path = 0;
    if (CurrentPatrolPoint.pPathPatrolInfo)
        Path = &CurrentPatrolPoint.pPathPatrolInfo->SubPaths[CurrentPatrolPoint.iSubPathIndex];
    return Path;
}

// AEAIController::FindSplineIndex (0x29f270) -- the point of the way's curve that is so far ahead of the pawn. Invented name.
void AEAIController::FindSplineIndex(UEGoal *Goal, FLOAT Distance)
{
    FSubPath *Path = GetCurrentSubPath();
    if (!CurrentPatrolPoint.bReverse)
        Goal->IndexC = 1;
    else
        Goal->IndexC = Path->Resolution - 3;
    if (Path->ControlPoints.Num() > 2) {
        PatrolSpline.Init(Path->n, Path->t, Path->ControlPoints, Path->Resolution);
        Distance *= Distance;
        if (!CurrentPatrolPoint.bReverse) {
            for (INT i = Goal->IndexC; i < Path->Resolution - 1; i += 5) {
                FVector Point = EPawn->Location;
                PatrolSpline.GetPoint(i, Point);
                if ((Point - EPawn->Location).SizeSquared2D() >= Distance) {
                    Goal->IndexC = i;
                    break;
                }
            }
        } else {
            for (INT i = Goal->IndexC; i > 0; i -= 5) {
                FVector Point = EPawn->Location;
                PatrolSpline.GetPoint(i, Point);
                if ((Point - EPawn->Location).SizeSquared2D() >= Distance) {
                    Goal->IndexC = i;
                    break;
                }
            }
        }
    }
}

// AEAIController::IsFocusValid (0x29f430) -- whether the character can look at the place that it looked at before.
// The name is invented.
UBOOL AEAIController::IsFocusValid()
{
    if (Level->TimeSeconds >= FocusTimer)
        return 0;
    FVector EyeLocation;
    FVector EyeDirection;
    EPawn->GetEyeInfo(EyeLocation, EyeDirection, 0);
    FVector Facing;
    FVector Way;
    FVector Flat;
    Facing = EPawn->Rotation.Vector();
    FLOAT Angle = EPawn->bGunUp || bFlashlight ? EPawn->MaxAimAngle_Default : EPawn->MaxLookAtAngle_Default;
    FLOAT Cos = appCos(Angle * (PI / 180.0));
    Way = PrevStrictFocus - EyeLocation;
    Flat = Way;
    Flat.Z = EyeLocation.Z;
    if ((Flat.SafeNormal() | Way.SafeNormal()) < Cos)
        return 0;
    Way.Z = 0.0f;
    Facing.Z = 0.0f;
    if ((Facing | Way.SafeNormal()) < Cos)
        return 0;
    if (FocusFrameCount++ > 5) {
        FCheckResult Hit(1.0f);
        FocusFrameCount = 0;
        EPawn->XLevel->SingleLineCheck(Hit, this, EyeLocation, PrevStrictFocus, 0x80100, GDefaultVector);
        if (Hit.Actor) {
            invalidCounter++;
            return invalidCounter <= 2;
        }
    }
    invalidCounter = 0;
    return 1;
}
