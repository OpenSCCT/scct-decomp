// versus_gui_numeric_edit_width.cpp -- the text width of the spin edit
#include "versus_gui_control_layout.h"

// UGUIFont::eventGetFont: the font for the horizontal resolution given
inline UFont *UGUIFont::eventGetFont(INT XRes)
{
    struct { INT XRes; UFont *ReturnValue; } Parms;
    Parms.XRes = XRes;
    Parms.ReturnValue = 0;
    ProcessEvent(FindFunctionChecked(FName(NAME_GetFont), 0), &Parms, 0);
    return Parms.ReturnValue;
}

// UGUINumericEdit, slot 43: the width of the value in the font of the control's state
INT UGUINumericEdit::VirtualSlot43(UCanvas *Canvas)
{
    if (!Style)
        return 0;

    INT XL, YL;
    UFont *Font = Style->Fonts[MenuState]->eventGetFont(Canvas->SizeX);
    Canvas->StrLen(Font, 1.f, 1.f, XL, YL, *Value);
    return XL;
}

