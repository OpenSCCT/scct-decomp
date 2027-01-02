// soldier_enemies.cpp -- which enemies a soldier looks after, and where his team mates stand
#include "../../actor/info_points.h"
#include "../../actor/level_infos.h"
#include "../../actor/volumes.h"
#include "../../core/compiled_out_check.h"
#include "../../level/check_result.h"
#include "../../level/level.h"
#include "../../math/app_math.h"

#include "../../object/class.h"
#include "../../script/script_params.h"
#include "../interactions/interact_object.h"
#include "../objects/base_door.h"
#include "../objects/weapon.h"
#include "../pawn/ai_pawn.h"
#include "ai_manager.h"
#include "civilian_views.h"
#include "goal.h"
#include "nav_mesh_views.h"
#include "pattern.h"
#include "soldier_views.h"

// ABaseSoldier::UpdateChokeZone (0x48960): notes in which choke zone an enemy is. The name is
// invented.
void ABaseSoldierView::UpdateChokeZone(INT EnemyIdx)
{
    UENavMesh *NavMesh = AI->CurrentNavMesh;
    if (AI->EnemyInfo(EnemyIdx).LastKnownEnemyLocation != GDefaultVector) {
        INT OldZone = AI->EnemyInfo(EnemyIdx).iChokeZone;
        AI->EnemyInfo(EnemyIdx).iChokeZone =
            AI->AIManager->FindZone(NavMesh, AI->EnemyInfo(AI->iEnemy).LastKnownEnemyLocation);
        if (OldZone != AI->EnemyInfo(EnemyIdx).iChokeZone)
            AI->EnemyInfo(EnemyIdx).LastTimeChokeZoneChanged = Level->TimeSeconds;
        return;
    }
    AI->EnemyInfo(EnemyIdx).iChokeZone = -1;
    AI->EnemyInfo(EnemyIdx).LastTimeChokeZoneChanged = 0.0f;
}

// ABaseSoldier::FindOtherEnemy (0x48a70): chooses a second enemy to look after. The name is
// invented.
void ABaseSoldierView::FindOtherEnemy()
{
    bShouldHandleOtherEnemy = 0;
    FLOAT BestDist = -1.0f;
    INT Best = -1;
    for (INT i = 0; i < AI->EnemyInfo.Num(); i++) {
        if (i != AI->iEnemy && AI->EnemyInfo(i).EPawn->Health > 0
            && SwitchWithOtherEnemy(AI->EnemyInfo(i).EPawn)
            && !(AI->EnemyInfo(i).EPawn->bIsNPCPawn
                && ((AEAIController *)AI->EnemyInfo(i).EPawn->Controller)->bNotResponsive)) {
            if (AI->EnemyInfo(i).LastEnemyVisualEvent > 3) {
                AI->iOtherEnemy = i;
                bShouldHandleOtherEnemy = 1;
                break;
            }
            if (AI->EnemyInfo(i).LastKnownEnemyLocation == GDefaultVector)
                continue;
            {
                FLOAT Dist = (AI->EnemyInfo(i).LastKnownEnemyLocation - AI->EPawn->Location).Size();
                if ((BestDist < 0.0f || Dist < BestDist)
                    && Level->TimeSeconds - AI->EnemyInfo(i).LastKnownEnemyTime < 15.0f) {
                    Best = i;
                    BestDist = Dist;
                }
            }
        }
    }
    if (!bShouldHandleOtherEnemy && Best >= 0) {
        AI->iOtherEnemy = Best;
        bShouldHandleOtherEnemy = 1;
    }
}

// ABaseSoldier::VirtualSlot167 (0x494c0): looks for the player when nobody has seen the enemies for
// a while. The name is not known.
void ABaseSoldier::VirtualSlot167()
{
    ABaseCivilian::VirtualSlot167();
    if (bInAttack && ((ABaseSoldierView *)this)->AreEnemiesLost())
        eventLookForPlayer();
}

// ABaseSoldier::RestartCornerSearch (0x53b50): begins the search for a corner again. The name is
// invented.
void ABaseSoldierView::RestartCornerSearch()
{
    bCheckingNearestAttackCorner = 1;
    PollFindCorner.CurrentStep = 0;
    PollFindCorner.Corners.Reset();
    PollFindCorner.SortedCorners.Reset();
    PollFindCorner.bAdvance = 0;
    PollFindCorner.RetreatHelper = 0;
    PollFindCorner.TargetChokeZone = -1;
}

// ABaseSoldier::GetGroupCornerDistance (0x53cd0): how far from the enemy the corner of a team mate
// in the state PeekFire lies at most. The name is invented.
FLOAT ABaseSoldierView::GetGroupCornerDistance()
{
    FLOAT Farthest = 0.0f;
    TArray<AEPawn *> Members;
    AI->AIManager->GetGroupMembers(AI->EPawn, Members, 0, 1);
    for (INT i = 0; i < Members.Num(); i++) {
        AEAIController *Member = (AEAIController *)Members(i)->Controller;
        if (Member->Pattern && Member->Pattern->IsInState(PeekFire) && Member->Pattern->bIsSoldier
            && Member->Pattern->LastTimeCoverFailed == 0.0f
            && ((ABaseSoldier *)Member->Pattern)->PeekCorner.WDistFromEnemy > Farthest)
            Farthest = ((ABaseSoldier *)Member->Pattern)->PeekCorner.WDistFromEnemy;
    }
    return Farthest;
}
