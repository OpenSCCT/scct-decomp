// base_door_methods.cpp -- AEBaseDoor: what every kind of door does
#include "../../script/script_frame.h"
#include "../../actor/pawns.h"
#include "../../actor/level_infos.h"
#include "../mission/echelon_level_info.h"
#include "base_door.h"

// AEBaseDoor::execFinishedOpening: script native. The door stands open: plays its sound, starts
// its pattern and tells the characters.
void AEBaseDoor::execFinishedOpening(FFrame &Stack, void *const Result)
{
    P_FINISH;

    if (eStatus != 1 && !DontPlaySound) {
        if (Instigator && Instigator->bIsPlayerPawn)
            PlayActorSound(OpenedSound, 8, 0.0f, 0, 0.0f, 0.0f);
        else
            PlayActorSound(OpenedSound, 0, 0.0f, 0, 0.0f, 0.0f);
    }
    DontPlaySound = 0;
    eStatus = 1;
    if (TriggingType == 0 && PatternID != NAME_None && JumpLabel != NAME_None)
        ((AEchelonLevelInfo *)Level)->sendPatternEvent(PatternID, JumpLabel, 0);
    if (Instigator && Instigator->bIsPlayerPawn) {
        RemoveChangedActor(0);
        AddChangedActor(bBrokenLock ? AI_CHANGED_DOOR_BROKEN : AI_CHANGED_DOOR_OPENED);
    }
}

// AEBaseDoor::execGetLocationSide: script native. The side of the door on which a place lies.
void AEBaseDoor::execGetLocationSide(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(Location);
    P_FINISH;

    *(BYTE *)Result = GetLocationSide(Location);
}
