// controller_menu_font.cpp -- UGUIController::execGetMenuFont
#include "../build.h"
#include "../core/containers.h"
#include "../object/object_unmerged.h"
#include "../script/script_frame.h"
#include "../engine/interaction.h"
#include "../engine/interactions.h"
#include "gui_core.h"

extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *String1, const TCHAR *String2);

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
