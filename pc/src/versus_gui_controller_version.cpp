// versus_gui_controller_version.cpp -- the version and request natives of GUI.GUIController
#include "versus_build.h"
#include "unreal_containers.h"
#include "versus_unreal_object.h"
#include "versus_unreal_script.h"
#include "versus_unreal_interaction.h"
#include "versus_hud_globals.h"
#include "versus_gui_globals.h"
#include "versus_core_globals.h"

// Engine.BaseGUIController: 0xc50 bytes
class UBaseGUIController : public UInteraction {
public:
    BYTE unk_34[0xc50 - 0x34];
};

// GUI.GUIController. Only the natives defined here are declared; the members are declared
// in versus_gui_controller_types.h.
class UGUIController : public UBaseGUIController {
public:
    void execGetProfileCount(FFrame &Stack, void *const Result);
    void execGetVersion(FFrame &Stack, void *const Result);
    void execGetMasterVersion(FFrame &Stack, void *const Result);
    void execIsRequestJoinIp(FFrame &Stack, void *const Result);
    void execIsCreateServer(FFrame &Stack, void *const Result);
    void execIsAutoValidatePage(FFrame &Stack, void *const Result);
    void execResetAutoValidatePage(FFrame &Stack, void *const Result);
    void execResetJoinIpRequest(FFrame &Stack, void *const Result);
    void execResetCreateServer(FFrame &Stack, void *const Result);
    void execGetDefaultServerPort(FFrame &Stack, void *const Result);
    void execShutdown(FFrame &Stack, void *const Result);
};

// UGUIController::execGetVersion
// Returns the version string, "v 1.67".
void UGUIController::execGetVersion(FFrame &Stack, void *const Result)
{
    Stack.Code++;
    FString Version;    // NOTE: original only constructs and destroys it
    *(FString *)Result = FString::Printf((const TCHAR *)L"v %.2f", 1.67f);
}

// UGUIController::execGetMasterVersion
// Returns the master version string, "v 1.2".
void UGUIController::execGetMasterVersion(FFrame &Stack, void *const Result)
{
    Stack.Code++;
    FString Version;    // NOTE: original only constructs and destroys it
    *(FString *)Result = FString::Printf((const TCHAR *)L"v %.1f", 1.2f);
}

// UGUIController::execIsRequestJoinIp
// Whether the game was started to join a server by its address.
void UGUIController::execIsRequestJoinIp(FFrame &Stack, void *const Result)
{
    Stack.Code++;
    *(UBOOL *)Result = unk_10c92328;
}

// UGUIController::execIsCreateServer
// Whether the game was started to create a server.
void UGUIController::execIsCreateServer(FFrame &Stack, void *const Result)
{
    Stack.Code++;
    *(UBOOL *)Result = unk_10c923b0;
}

// UGUIController::execIsAutoValidatePage
// Whether either request is still open.
void UGUIController::execIsAutoValidatePage(FFrame &Stack, void *const Result)
{
    Stack.Code++;
    *(UBOOL *)Result = unk_10c92328 || unk_10c923b0;
}

// UGUIController::execResetAutoValidatePage
// Clears both requests.
void UGUIController::execResetAutoValidatePage(FFrame &Stack, void *const Result)
{
    Stack.Code++;
    unk_10c92328 = 0;
    unk_10c923b0 = 0;
}

// UGUIController::execResetJoinIpRequest
// Clears the request to join a server.
void UGUIController::execResetJoinIpRequest(FFrame &Stack, void *const Result)
{
    Stack.Code++;
    unk_10c92328 = 0;
}

// UGUIController::execResetCreateServer
// Clears the request to create a server.
void UGUIController::execResetCreateServer(FFrame &Stack, void *const Result)
{
    Stack.Code++;
    unk_10c923b0 = 0;
}

// UGUIController::execGetDefaultServerPort
// Returns the port a server uses unless told otherwise.
void UGUIController::execGetDefaultServerPort(FFrame &Stack, void *const Result)
{
    Stack.Code++;
    *(INT *)Result = unk_10c922ac;
}

// UGUIController::execShutdown
// Asks the main loop to leave the game.
void UGUIController::execShutdown(FFrame &Stack, void *const Result)
{
    Stack.Code++;
    GIsRequestingExit = 1;
}
