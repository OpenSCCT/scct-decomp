// versus_gui_controller_version.cpp -- the version natives of GUI.GUIController
#include "versus_build.h"
#include "unreal_containers.h"
#include "versus_unreal_object.h"
#include "versus_unreal_script.h"
#include "versus_unreal_interaction.h"

// Engine.BaseGUIController: 0xc50 bytes
class UBaseGUIController : public UInteraction {
public:
    BYTE unk_34[0xc50 - 0x34];
};

// GUI.GUIController. Only the natives defined here are declared; the members are declared
// in versus_gui_controller_types.h.
class UGUIController : public UBaseGUIController {
public:
    void execGetVersion(FFrame &Stack, void *const Result);
    void execGetMasterVersion(FFrame &Stack, void *const Result);
};

// UGUIController::execGetVersion
// Returns the version string, "v 1.67".
void UGUIController::execGetVersion(FFrame &Stack, void *const Result)
{
    Stack.Code++;
    FString Version;
    *(FString *)Result = FString::Printf((const TCHAR *)L"v %.2f", 1.67f);
}

// UGUIController::execGetMasterVersion
// Returns the master version string, "v 1.2".
void UGUIController::execGetMasterVersion(FFrame &Stack, void *const Result)
{
    Stack.Code++;
    FString Version;
    *(FString *)Result = FString::Printf((const TCHAR *)L"v %.1f", 1.2f);
}
