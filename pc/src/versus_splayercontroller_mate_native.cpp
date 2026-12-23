// versus_splayercontroller_mate_native.cpp -- the script asks for a team mate to work with
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_splayer_moves.h"

// SBase.SPlayerController.CheckIfCanInteractWithMate
void ASPlayerController::execCheckIfCanInteractWithMate(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT_REF(AActor, MateFound);
    P_FINISH;
    *(BYTE *)Result = CheckIfCanInteractWithMate(MateFound, 0);
}

// Scaffolding for the link, not part of the unit.
typedef void (ASPlayerController::*PlayerNative)(FFrame &Stack, RESULT_DECL);
void EscapeNative(PlayerNative);
void Driver_MateNative()
{
    EscapeNative(&ASPlayerController::execCheckIfCanInteractWithMate);
}
