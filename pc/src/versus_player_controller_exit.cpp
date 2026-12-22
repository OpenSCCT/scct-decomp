// versus_player_controller_exit.cpp -- APlayerController::Exit, a script native
#define PLAYER_CONTROLLER_MEMBERS void execExit(FFrame &Stack, RESULT_DECL);
#include "versus_controller_layout.h"

extern "C" __declspec(dllimport) void __stdcall PostQuitMessage(INT ExitCode);
extern UBOOL GIsRequestingExit;
extern const TCHAR Text_Empty[];        // L"", kept in writable data

// APlayerController::Exit: asks the game to end and gives an empty answer back.
void APlayerController::execExit(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(FString *)Result = Text_Empty;
    PostQuitMessage(0);
    GIsRequestingExit = 1;
}
