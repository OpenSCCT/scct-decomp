// dedicated_lobby.cpp -- script native: the lobby of a dedicated server
#include "../object/objects.h"
#include "gui_core.h"
#include "../script/frame.h"

// UGUIController::execGetDedicatedServerLobby: always an empty name
void UGUIController::execGetDedicatedServerLobby(FFrame &Stack, void *const Result)
{
    Stack.Code++;
    *(FString *)Result = (const TCHAR *)0;
}
