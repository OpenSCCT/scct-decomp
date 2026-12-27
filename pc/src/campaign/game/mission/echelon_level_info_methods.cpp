// echelon_level_info_methods.cpp -- AEchelonLevelInfo: ladders, map and mission manager of a level
#include "../../script/script_frame.h"
#include "../../actor/pawns.h"
#include "../../engine/engine.h"
#include "../../level/level.h"
#include "../../object/class.h"
#include "../hud/map_system.h"
#include "echelon_level_info.h"
#include "global_mission_manager.h"
#include "zone_info.h"

// AEchelonLevelInfo::execIsLadderLocked: script native. Whether anybody keeps a ladder for
// himself.
void AEchelonLevelInfo::execIsLadderLocked(FFrame &Stack, void *const Result)
{
    P_GET_INT(LadderID);
    P_GET_INT(Direction);
    P_FINISH;

    *(UBOOL *)Result = GetLadderLock(LadderID).GEID >= 0;
}

// AEchelonLevelInfo::execIsLadderLockedBy: script native. Whether a character keeps a ladder for
// himself.
void AEchelonLevelInfo::execIsLadderLockedBy(FFrame &Stack, void *const Result)
{
    P_GET_INT(LadderID);
    P_GET_OBJECT(APawn, LockingPawn);
    P_FINISH;

    *(UBOOL *)Result = GetLadderLock(LadderID).LockingPawn == LockingPawn;
}

// AEchelonLevelInfo::execNativeBeginPlay: script native. Makes the manager of the missions.
void AEchelonLevelInfo::execNativeBeginPlay(FFrame &Stack, void *const Result)
{
    P_FINISH;

    GMM = new(GetOuter()) UEGlobalMissionManager;
}

// AEchelonLevelInfo::execNotifyVisitedZone: script native. Shows a zone on the map after a visit.
void AEchelonLevelInfo::execNotifyVisitedZone(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AEZoneInfo, Zone);
    P_FINISH;

    if (Mini3DMapSystem)
        Mini3DMapSystem->NotifyVisitedZone(Zone);
}

// IsNetworkGame: whether a level is played over a network. The name is invented.
static inline UBOOL IsNetworkGame(ULevel *Level)
{
    if (Level->Engine->bMultiplayer && Level->Engine->bOnline)
        return 1;
    return 0;
}

// AEchelonLevelInfo::execIsPlayingOnline: script native. Whether the game goes over a network.
void AEchelonLevelInfo::execIsPlayingOnline(FFrame &Stack, void *const Result)
{
    P_FINISH;

    *(UBOOL *)Result = IsNetworkGame(XLevel);
}

// AEchelonLevelInfo::execLockLadder: script native. Keeps a ladder for a character.
void AEchelonLevelInfo::execLockLadder(FFrame &Stack, void *const Result)
{
    P_GET_INT(LadderID);
    P_GET_OBJECT(APawn, LockingPawn);
    P_GET_UBOOL(bClimbingUp);
    P_GET_UBOOL(bClimbingDown);
    P_GET_UBOOL(bAtTop);
    P_GET_UBOOL(bAtBottom);
    P_FINISH;

    if (bClimbingUp)
        LockLadder(LadderID, LockingPawn, 1);
    else if (bClimbingDown)
        LockLadder(LadderID, LockingPawn, 2);
    else if (bAtTop)
        LockLadder(LadderID, LockingPawn, 4);
    else if (bAtBottom)
        LockLadder(LadderID, LockingPawn, 8);
}

// AEchelonLevelInfo::IncrementHackingLevel: makes the next hack of a device harder.
void AEchelonLevelInfo::IncrementHackingLevel(AEGameplayObject *device)
{
    FstHackedDevice *Found = 0;
    for (INT i = 0; i < HackedDevices.Num(); i++) {
        if (HackedDevices(i).device == device) {
            Found = &HackedDevices(i);
            break;
        }
    }
    Found->increment++;
}
