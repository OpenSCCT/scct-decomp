// player_list_native.cpp -- the script native of AEPlayerController that puts the player on the game's list
// Its name and number come from the retail script packages.

#include "../../actor/level_infos.h"
#include "../../engine/game_info_class.h"
#include "../../script/script_params.h"
#include "echelon_player_controller.h"

// AEPlayerController::execUpdatePlayerList (0x2cf400) -- script native 1204. Puts the player on the list of the game.
void AEPlayerController::execUpdatePlayerList(FFrame &Stack, void *const Result)
{
    P_FINISH;

    if (Level) {
        AGameInfo *Game = Level->Game;
        if (Game) {
            for (INT i = 0; i < Game->pPlayerList.Num(); i++) {
                if (this == Game->pPlayerList(i))
                    return;
            }
            Game->pPlayerList.AddItem(this);
        }
    }
}
