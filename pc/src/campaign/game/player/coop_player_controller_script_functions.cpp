// coop_player_controller_script_functions.cpp -- the functions of AECoopPlayerController that scripts call
// Their names, numbers and parameters come from the retail script packages. A method that a native calls has
// the name of the native.

#include "../../object/class.h"
#include "../../script/script_params.h"
#include "../pawn/echelon_pawn.h"
#include "coop_player_controller.h"


// AECoopPlayerController::execSetClosestFoldPoint (0x2d4680) -- script native 2504.
void AECoopPlayerController::execSetClosestFoldPoint(FFrame &Stack, void *const Result)
{
    P_FINISH;

    FVector FoldLocation = EPawn->ToWorld(FVector(140.0f, 0.0f, -EPawn->CollisionHeight));
    GetClosestFoldPoint(FoldLocation, EPawn->m_orientationEnd, m_tmpMultiVect, 0);
}

// AECoopPlayerController::execSetCenterFoldPoint (0x2d4700) -- script native 2509.
void AECoopPlayerController::execSetCenterFoldPoint(FFrame &Stack, void *const Result)
{
    P_FINISH;

    FVector FoldLocation = EPawn->ToWorld(FVector(140.0f, 0.0f, -EPawn->CollisionHeight));
    GetClosestFoldPoint(FoldLocation, EPawn->m_orientationEnd, m_tmpMultiVect, 1);
}
