// gui_events.cpp -- calls from the GUI's C++ into its scripts
//
// The functions are the inline members of gui/script_layout.h; the driver below makes the
// compiler emit them.
#include "script_layout.h"

// FGUIListElem::~FGUIListElem: out of line in retail
__declspec(noinline) FGUIListElem::~FGUIListElem() {}

// Scaffolding for the link, not part of the unit.
void Driver_Events(UGUIMultiColumnList *Columns, UGUISlider *Slider, UGUIList *List,
    UGUIController *Controller, UGUIPage *Page, FString &A, FString &B, UmoListEditBox *Box,
    BYTE &Key)
{
    A = Columns->eventGetSortString(1);
    B = Columns->eventGetSortString(2);
    A = Slider->delegateOnDrawCaption();
    B = Slider->delegateOnDrawCaption();
    FGUIListElem X, Y;
    Page->Tag = List->delegateCompareItem(X, Y);
    List->Tag = List->delegateCompareItem(Y, X);
    Box->eventAddItem(A, B);
    Box->eventAddItem(B, A);
    A = Controller->eventGetStringGameMode(3);
    B = Controller->eventGetStringGameMode(4);
    if (Page->delegateOnCanClose(0))
        Page->Tag += Page->delegateOnCanClose(1);
    Page->Tag += Controller->eventCloseMenu(0, NAME_ByteProperty, A, B);
    Page->Tag += Controller->eventCloseMenu(1, NAME_IntProperty, B, A);
    Page->delegateOnKeyType(Key, A);
    Page->delegateOnKeyType(Key, B);
}
