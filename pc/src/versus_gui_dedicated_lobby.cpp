// versus_gui_dedicated_lobby.cpp -- script native: the lobby of a dedicated server
#include "versus_core_objects.h"

struct FFrame {
    void    *VfTable;
    UObject *Node;
    UObject *Object;
    BYTE    *Code;
};

class UGUIController : public UObject {
public:
    void execGetDedicatedServerLobby(FFrame &Stack, void *const Result);
};

// UGUIController::execGetDedicatedServerLobby: always an empty name
void UGUIController::execGetDedicatedServerLobby(FFrame &Stack, void *const Result)
{
    Stack.Code++;
    *(FString *)Result = (const TCHAR *)0;
}
