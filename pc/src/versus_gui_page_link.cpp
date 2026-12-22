// versus_gui_page_link.cpp -- page and controller members, linked in as context
#include "versus_gui_control_layout.h"

// Retail keeps these out of line, each with a register convention of its own that the linker
// chooses from the body.

// UGUIPage::delegateOnCanClose (0x163f20)
__declspec(noinline) BITFIELD UGUIPage::delegateOnCanClose(BITFIELD bCanceled)
{
    FGUIPage_OnCanClose_Parms Parms;
    Parms.bCanceled = bCanceled;
    Parms.ReturnValue = 0;
    ProcessDelegate(FName(NAME_OnCanClose), &__OnCanClose__Delegate, &Parms, 0);
    return Parms.ReturnValue;
}

// UBaseGUIController::eventCloseMenu (0x163e70)
__declspec(noinline) BITFIELD UBaseGUIController::eventCloseMenu(BITFIELD bCanceled,
    FName fnameParam, const FString &Param1, const FString &Param2)
{
    FBaseGUIController_CloseMenu_Parms Parms;
    Parms.ReturnValue = 0;
    Parms.bCanceled = bCanceled;
    Parms.fnameParam = fnameParam;
    Parms.Param1 = Param1;
    Parms.Param2 = Param2;
    ProcessEvent(FindFunctionChecked(FName(NAME_CloseMenu), 0), &Parms, 0);
    return Parms.ReturnValue;
}
