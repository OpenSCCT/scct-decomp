// ai_controller_vision.cpp -- how AEAIController sees its enemies, straight and in mirrors
#include "../../actor/level_infos.h"
#include "../../core/cycle_seconds.h"
#include "../../level/check_result.h"
#include "../../level/level.h"
#include "../../mesh/skeletal_mesh.h"
#include "../mission/echelon_level_info.h"
#include "../mission/mission_manager.h"
#include "../objects/gameplay_object.h"
#include "../player/echelon_player_controller.h"
#include "ai_controller_action_views.h"
#include "ai_manager.h"

// The helper of cycle_seconds.h as a function of its own. The name is invented.
DOUBLE appCycleSecondsCall();                                                                       // 0x1340

// AEAIController::CheckMirrors (0x2b3750) -- looks for the enemy in the mirrors of the zone, one step at a time: first
// a line from the eyes to a mirror, then one from the mirror to the enemy. The name is invented.
void AEAIControllerView::CheckMirrors(INT EnemyIndex)
{
    FCheckResult Hit(1.0f);
    AEchelonLevelInfo *Info = (AEchelonLevelInfo *)Level;
    if (bCheckMirrorInProgress) {
        XLevel->SingleLineCheck(Hit, CurrentMirror.MirRef, CurrentMirror.SeePoint, CurrentMirror.Source, 0x80000,
            GDefaultVector, EnemyInfo(CurrentMirror.EnemyIdx).EPawn, 0);
        if (!Hit.Actor || Hit.Actor->bIsPlayerPawn || Hit.Actor->bIsNPCPawn) {
            INT Event = RateVisibility(EnemyInfo(EnemyIndex).EPawn, EPawn->Location, CurrentMirror.ProjPoint,
                CurrentMirror.EnemyIdx, CurrentMirror.MirRef->eventGetAttenuationFactor());
            if (Event < AI_SEE_ENEMY_ALERT) {
                if (Event != AI_SEE_ENEMY_INVISIBLE) {
                    AIEvent.EventTarget = EnemyInfo(CurrentMirror.EnemyIdx).EPawn;
                    AIEvent.EventLocation = EnemyInfo(CurrentMirror.EnemyIdx).EPawn->Location;
                    AIEvent.EventGenericUsage = CurrentMirror.SeePoint;
                    AIEvent.EventType = AI_SEE_ENEMY_MIRROR;
                    AIEvent.iValue = Event;
                    AIEvent.iValueB = CurrentMirror.EnemyIdx;
                    AIManager->AIEventCallBack(this, AIEvent);
                }
            } else {
                UpdateEnemyInfo(CurrentMirror.EnemyIdx, 0, 1, 0, 0);
                AIEvent.EventTarget = EnemyInfo(CurrentMirror.EnemyIdx).EPawn;
                AIEvent.EventLocation = EnemyInfo(CurrentMirror.EnemyIdx).EPawn->Location;
                AIEvent.EventType = AI_BACKUP_ATTACK;
                AIManager->AIEventCallBack(this, AIEvent);
            }
        }
        bCheckMirrorInProgress = 0;
        return;
    }

    for (INT i = CurrMirrorIdx; i < Info->Mirrors.Num(); i++) {
        AEGameplayObject *Mirror = Info->Mirrors(i);
        if (Mirror && Info->Mirrors(i)->HitPoints == Info->Mirrors(i)->InitialHitPoints
            && EnemyInfo(EnemyIndex).EPawn->Region.Zone == Mirror->Region.Zone
            && Mirror->Region.Zone == EPawn->Region.Zone) {
            CurrentMirror.MirRef = Mirror;
            CurrentMirror.Source = EnemyInfo(EnemyIndex).EPawn->Location;
            CurrentMirror.Source.Z += EnemyInfo(EnemyIndex).EPawn->CollisionHeight;
            CurrentMirror.EnemyIdx = EnemyIndex;
            CurrentMirror.Viewer = EPawn->Location;
            CurrentMirror.Viewer.Z += EPawn->CollisionHeight;
            if (!EnemyInfo(EnemyIndex).EPawn->bInvisible && FindMirrorPoint(&CurrentMirror)
                && EPawn->CheckNearVision(CurrentMirror.SeePoint, CurrentMirror.EnemyIdx)) {
                XLevel->SingleLineCheck(Hit, CurrentMirror.MirRef, CurrentMirror.SeePoint, CurrentMirror.Viewer, 0x80000,
                    GDefaultVector, 0, 0);
                if (!Hit.Actor || Hit.Actor == EPawn)
                    bCheckMirrorInProgress = 1;
            }
        }
    }
    CurrMirrorIdx++;
    if (CurrMirrorIdx >= Info->Mirrors.Num())
        CurrMirrorIdx = 0;
}

// AEAIController::LookForEnemy (0x2b3ef0) -- rates how well an enemy is seen and tells the manager about a change. The
// name is invented.
void AEAIControllerView::LookForEnemy(INT EnemyIndex)
{
    INT Event = RateVisibility(EnemyInfo(EnemyIndex).EPawn, EPawn->Location, EnemyInfo(EnemyIndex).EPawn->Location,
        EnemyIndex, 1.0f);
    if (!EPawn->bNotAlteringPlayerIdentifiedStats && (Event == AI_SEE_ENEMY_ALERT || Event == AI_SEE_ENEMY_SURPRISED)
        && EnemyInfo(EnemyIndex).EPawn->bIsPlayerPawn)
        ((AEPlayerController *)EnemyInfo(EnemyIndex).EPawn->Controller)->MISSION->AddStats(STAT_PlayerIdentified, EPawn);
    if (EnemyInfo(EnemyIndex).bEnemySeen) {
        if (Event == AI_SEE_ENEMY_INVISIBLE) {
            NoteEnemyLost(Event, EnemyIndex);
        } else {
            EnemyInfo(EnemyIndex).LastEnemyVisualEvent = Event;
            UpdateEnemyInfo(EnemyIndex, 1, 0, 0, 0);
        }
    } else {
        if (Event >= AI_SEE_ENEMY_ALERT)
            UpdateEnemyInfo(EnemyIndex, 1, 0, 0, 0);
        if ((EnemyInfo(EnemyIndex).LastEnemyVisualEvent != Event || Event < AI_SEE_ENEMY_ALERT)
            && Event != AI_SEE_ENEMY_INVISIBLE) {
            UBOOL bSend = 1;
            if (EnemyInfo(EnemyIndex).LastEnemyVisualEvent == Event && Event < AI_SEE_ENEMY_ALERT
                && Level->TimeSeconds - EnemyInfo(EnemyIndex).LastTimeVisualEvent < EPawn->m_fDelayBetweenSeeEnemyMessages)
                bSend = 0;
            EnemyInfo(EnemyIndex).LastEnemyVisualEvent = Event;
            if (bSend) {
                EnemyInfo(EnemyIndex).LastTimeVisualEvent = Level->TimeSeconds;
                AIEvent.EventTarget = EnemyInfo(EnemyIndex).EPawn;
                AIEvent.EventLocation = EnemyInfo(EnemyIndex).EPawn->Location
                    + FVector(0.0f, 0.0f, EnemyInfo(EnemyIndex).EPawn->CollisionHeight);
                if (IsGrabbing(AIEvent.EventTarget, 1, Event))
                    AIEvent.EventType = AI_NPC_GRABBED;
                if (AIEvent.EventType != AI_NPC_GRABBED) {
                    if (EnemyInfo(EnemyIndex).EPawn == Enemy) {
                        AIEvent.EventType = Event;
                    } else {
                        AIEvent.EventTypeB = Event;
                        AIEvent.EventType = AI_SEE_OTHER_ENEMY;
                    }
                }
                AIManager->AIEventCallBack(this, AIEvent);
            }
        }
    }
    if (ModifierList.Num() > 0)
        ModifierList.Last().EventType = EnemyInfo(EnemyIndex).LastEnemyVisualEvent;
}
