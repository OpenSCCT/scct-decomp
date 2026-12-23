// versus_player_controller_exit.cpp -- APlayerController::Exit, a script native
#define PLAYER_CONTROLLER_MEMBERS void execExit(FFrame &Stack, RESULT_DECL);
#include "versus_controller_layout.h"
#include "versus_core_globals.h"

extern "C" __declspec(dllimport) void __stdcall PostQuitMessage(INT ExitCode);

// APlayerController::Exit: asks the game to end and gives an empty answer back.
void APlayerController::execExit(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(FString *)Result = L"";
    PostQuitMessage(0);
    GIsRequestingExit = 1;
}
