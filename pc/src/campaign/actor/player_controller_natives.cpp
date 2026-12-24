// player_controller_natives.cpp -- the entry level exposed by the player controller
#include "../script/script_frame_partial.h"
#include "pawn.h"
#include "../engine/engine_classes.h"

// APlayerController::execGetEntryLevel
void APlayerController::execGetEntryLevel(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(ALevelInfo **)Result = ((UGameEngine *)XLevel->Engine)->GEntry->GetLevelInfo();
}
