// level_services.cpp -- AEchelonLevelInfo: what the level does for its players, patterns and surfaces
#include "../../actor/pawns.h"
#include "../../core/compiled_out_check.h"
#include "../../engine/game_info_class.h"
#include "../../object/class.h"
#include "../ai/ai_controller.h"
#include "../ai/ai_manager.h"
#include "../pawn/ai_pawn.h"
#include "../ai/pattern.h"
#include "../hud/map_system.h"
#include "../objects/changed_actor_manager.h"
#include "../player/echelon_player_controller.h"
#include "echelon_level_info.h"
#include "level_weather_views.h"
#include "mission_manager.h"
#include "zone_info.h"

// AEchelonLevelInfo::NotifyVisitedZone: shows a zone on the map after a visit. The C++ block of the script class
// declares it.
void AEchelonLevelInfo::NotifyVisitedZone(AEZoneInfo *zone)
{
    if (Mini3DMapSystem)
        Mini3DMapSystem->NotifyVisitedZone(zone);
}

// AEchelonLevelInfo::RemoveFromAllUsersAcknowledgeList: makes every character forget that it has seen a changed
// actor. The C++ block of the script class declares it.
void AEchelonLevelInfo::RemoveFromAllUsersAcknowledgeList(AActor *exChangedActor)
{
    if (LevelAIManager && LevelAIManager->ChangedActorManager)
        LevelAIManager->ChangedActorManager->RemoveFromAllUsersAcknowledgeList(exChangedActor);
}

// AEchelonLevelInfo::GetLadderLock: who keeps a ladder. The C++ block of the script class declares it.
FSLadderLock AEchelonLevelInfo::GetLadderLock(INT ID)
{
    FSLadderLock Lock;
    Lock.LockingPawn = 0;
    Lock.GEID = -1;
    Lock.LockInfo = 0;
    for (INT i = 0; i < LadderLockArray.Num(); i++) {
        if (LadderLockArray(i).GEID == ID) {
            Lock = LadderLockArray(i);
            break;
        }
    }
    return Lock;
}

// AEchelonLevelInfo::PostEditLoad: starts the weather of the level. The C++ block of the script class declares it.
void AEchelonLevelInfo::PostEditLoad()
{
    if (Weather && !((UWeatherMethods *)Weather)->IsEditorOnly())
        ((UWeatherMethods *)Weather)->Start(this, 1);
}

// AEchelonLevelInfo::RetreiveInfoFromSurface: the effects of a kind of surface, or of the first kind. The C++
// block of the script class declares it.
const FsSurfaceEffectInfo *AEchelonLevelInfo::RetreiveInfoFromSurface(ESurfaceType surfaceType)
{
    for (INT i = 0; i < SurfaceEffectInfos.Num(); i++) {
        const FsSurfaceEffectInfo *Info = &SurfaceEffectInfos(i);
        if (surfaceType == Info->surfType)
            return Info;
    }
    return &SurfaceEffectInfos(0);
}

// AEchelonLevelInfo::sendPatternEvent: sends the pattern with that id to a label, unless all its members are out.
// The C++ block of the script class declares it.
void AEchelonLevelInfo::sendPatternEvent(FName &PatternID, FName &JumpLabel, AController *PlayerController)
{
    for (INT i = 0; i < Patterns.Num(); i++) {
        AEPattern *Target = (AEPattern *)Patterns(i).ScriptedPattern;
        if (Patterns(i).P_Id == PatternID && Target && !Target->bDisableEventTrigger) {
            if (!Target->bNoStop) {
                INT Total = 0;
                INT Disabled = 0;
                for (INT j = 1; j < 10; j++) {
                    if (Target->Members[j] && ((AEAIController *)Target->Members[j])->EPawn) {
                        Total++;
                        if (((AEAIController *)Target->Members[j])->EPawn->bDisableAI
                            && ((AEAIController *)Target->Members[j])->EPawn->IsReallyDisable()
                            && !((AEAIController *)Target->Members[j])->EPawn->bGhost)
                            Disabled++;
                    }
                }
                if (Total > 0 && Disabled == Total)
                    return;
            }
            if (PlayerController && PlayerController->bIsPlayer)
                Target->Members[0] = PlayerController;
            else
                Target->Members[0] = Game->pPlayerList(0);
            Target->EventJump(JumpLabel);
            return;
        }
    }
}

// AEchelonLevelInfo::AddPlayerStats: counts an action for every player. The C++ block of the script class
// declares it.
void AEchelonLevelInfo::AddPlayerStats(eMMStatAction action, AActor *reference)
{
    for (INT i = 0; i < Game->pPlayerList.Num(); i++)
        ((AEPlayerController *)Game->pPlayerList(i))->MISSION->AddStats(action, reference);
}

// AEchelonLevelInfo::LockLadder: keeps a ladder for a character. The C++ block of the script class declares it.
void AEchelonLevelInfo::LockLadder(INT ID, APawn *LockingPawn, BYTE LockInfo)
{
    for (INT i = 0; i < LadderLockArray.Num(); i++) {
        FSLadderLock &Lock = LadderLockArray(i);
        if (Lock.GEID == ID) {
            Lock.LockInfo = LockInfo;
            return;
        }
    }
    FSLadderLock Lock;
    Lock.LockingPawn = LockingPawn;
    Lock.GEID = ID;
    Lock.LockInfo = LockInfo;
    LadderLockArray.AddItem(Lock);
}

// AEchelonLevelInfo::UnlockLadder: gives a ladder free. The C++ block of the script class declares it.
void AEchelonLevelInfo::UnlockLadder(INT ID)
{
    for (INT i = 0; i < LadderLockArray.Num(); i++) {
        if (LadderLockArray(i).GEID == ID) {
            LadderLockArray.Remove(i);
            return;
        }
    }
}
