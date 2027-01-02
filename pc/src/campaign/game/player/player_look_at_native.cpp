// player_look_at_native.cpp -- the script native that turns the head of the player's character
// Its name, number and parameter come from the retail script packages.

#include "../../script/script_params.h"
#include "../pawn/echelon_pawn.h"
#include "echelon_player_controller.h"

// AEPlayerController::execManagePawnLookAt (0x2cc960) -- script native 2522. Goes on with the current state of
// looking unless it is about to change.
void AEPlayerController::execManagePawnLookAt(FFrame &Stack, void *const Result)
{
    P_GET_INT(inMode);
    P_FINISH;

    if (EPawn && EPawn->IsAnimating(18))
        return;
    UpdateLookAtState();
    if (m_LookatCurState != m_LookatDesiredState)
        return;
    switch (m_LookatCurState) {
    case 1:
        LookAtState1();
        break;
    case 2:
        LookAtState2();
        break;
    case 3:
        break;
    case 4:
        LookAtState4();
        break;
    case 5:
        LookAtState5();
        break;
    default:
        LookAtDefault(inMode);
        break;
    }
}
