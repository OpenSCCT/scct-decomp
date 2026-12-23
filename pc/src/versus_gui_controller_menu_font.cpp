// versus_gui_controller_menu_font.cpp -- UGUIController::execGetMenuFont
#include "versus_build.h"
#include "unreal_containers.h"
#include "versus_unreal_object.h"
#include "versus_unreal_script.h"
#include "versus_unreal_interaction.h"

extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *String1, const TCHAR *String2);

class UGUIController;

// GUI.GUI: 0x2c bytes
class UGUI : public UObject {
public:
    UGUIController *Controller;
};

// GUI.GUIFont. Only the key name is used here.
class UGUIFont : public UGUI {
public:
    FString KeyName;
};

// Engine.BaseGUIController: 0xc50 bytes
class UBaseGUIController : public UInteraction {
public:
    BYTE unk_34[0xc50 - 0x34];
};

// GUI.GUIController. Only what this native uses is declared; the other members are declared
// in versus_gui_controller_types.h.
class UGUIController : public UBaseGUIController {
public:
    BYTE               unk_c50[0xc84 - 0xc50];
    TArray<UGUIFont *> FontStack;

    void execGetMenuFont(FFrame &Stack, void *const Result);
};

// UGUIController::execGetMenuFont
// Returns the registered font whose key name matches, ignoring case, or none.
void UGUIController::execGetMenuFont(FFrame &Stack, void *const Result)
{
    FString FontName;
    INT     i;

    Stack.Step(Stack.Object, &FontName);
    Stack.Code++;
    if (FontStack.ArrayNum == 0) {
        *(UGUIFont **)Result = 0;
        return;
    }
    for (i = 0; i < FontStack.ArrayNum; i++) {
        if (_wcsicmp(*FontName, *((UGUIFont **)FontStack.Data)[i]->KeyName) == 0) {
            *(UGUIFont **)Result = ((UGUIFont **)FontStack.Data)[i];
            return;
        }
    }
    *(UGUIFont **)Result = 0;
}
