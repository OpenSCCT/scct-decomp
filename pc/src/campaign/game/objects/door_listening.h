// door_listening.h -- what shuts an opening for sound: the part that sliding and swinging doors have in common
#ifndef CAMPAIGN_GAME_OBJECTS_DOOR_LISTENING_H
#define CAMPAIGN_GAME_OBJECTS_DOOR_LISTENING_H

#include "../../object/class.h"
#include "../../actor/pawns.h"
#include "../../actor/level_infos.h"
#include "../../engine/game_info_class.h"
#include "../hud/eev.h"
#include "../mission/echelon_game_info.h"
#include "../player/echelon_player_controller.h"
#include "base_door.h"
#include "laser_mic_volume.h"

// What is known about a door before its place is looked at. The names are invented.
enum eDoorOpening {
    DOPEN_Unknown,
    DOPEN_Open,
    DOPEN_Forced,
};

// Whether a player listens through the door. The function and its name are invented: both doors have the code.
__forceinline UBOOL IsListenedThrough(AEBaseDoor *Door)
{
    if (Door->Level && Door->Level->Game) {
        for (INT i = 0; i < Door->Level->Game->pPlayerList.Num(); i++) {
            AEPlayerController *EPC = (AEPlayerController *)Door->Level->Game->pPlayerList(i);
            if (EPC && EPC->EEV && EPC->EEV->bActive) {
                if (EPC->m_targetActor == Door)
                    return 1;
                if (EPC->EEV->LaserLocked) {
                    for (INT j = 0; j < EPC->EEV->CurrVolume->LinkedDynamicOccluders.Num(); j++) {
                        if (EPC->EEV->CurrVolume->LinkedDynamicOccluders(j) == Door)
                            return 1;
                    }
                }
            }
        }
    }
    return 0;
}

#endif // CAMPAIGN_GAME_OBJECTS_DOOR_LISTENING_H
