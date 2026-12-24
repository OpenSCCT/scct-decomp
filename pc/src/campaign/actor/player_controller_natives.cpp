// player_controller_natives.cpp -- the entry level exposed by the player controller
#include "../script/script_frame.h"
#include "controllers.h"
#include "pawns.h"
#include "../engine/engine.h"
#include "../level/level.h"

// APlayerController::execGetEntryLevel
void APlayerController::execGetEntryLevel(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(ALevelInfo **)Result = ((UGameEngine *)XLevel->Engine)->GEntry->GetLevelInfo();
}
