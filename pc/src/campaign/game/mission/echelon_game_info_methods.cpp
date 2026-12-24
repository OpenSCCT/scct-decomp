// echelon_game_info_methods.cpp -- AEchelonGameInfo: players in zones and names of keys
#include "../../script/script_frame.h"
#include "../../actor/controllers.h"
#include "../../actor/info_points.h"
#include "../../actor/pawns.h"
#include "../../actor/volumes.h"
#include "echelon_level_info.h"
#include "echelon_game_info.h"

// AEchelonGameInfo::execAddPlayerInZones: script native. Switches on the zones in which a player
// begins.
void AEchelonGameInfo::execAddPlayerInZones(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(APawn, Player);
    P_GET_OBJECT(ANavigationPoint, StartPoint);
    P_FINISH;

    for (INT i = 0; i < Level->EAIZones.Num(); i++) {
        AEAIZone *Zone = Level->EAIZones(i);
        if (Zone->bEnableAtStart) {
            if (Level->bMultiplayerMap) {
                if (Zone->StartPoints.FindItemIndex(StartPoint) != -1)
                    Zone->EnableZone(1, Player);
            } else {
                Zone->EnableZone(1, Player);
            }
        }
    }
}

// AEchelonGameInfo::execGetKeyBinding: script native. The key that a name means.
void AEchelonGameInfo::execGetKeyBinding(FFrame &Stack, void *const Result)
{
    P_GET_STR(Key);
    P_FINISH;

    *(INT *)Result = GetKeyBinding(*Key);
}

// AEchelonGameInfo::execGetStringBinding: script native. The name of a key.
void AEchelonGameInfo::execGetStringBinding(FFrame &Stack, void *const Result)
{
    P_GET_BYTE(Key);
    P_FINISH;

    *(FString *)Result = GetStringBinding((eKEY_BIND)Key);
}
