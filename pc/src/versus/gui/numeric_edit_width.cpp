// numeric_edit_width.cpp -- the text width of the spin edit
#include "control_layout.h"
#include "gui_font_get_font.h"

// UGUINumericEdit, slot 43: the width of the value in the font of the control's state
INT UGUINumericEdit::MyTextLength(UCanvas *Canvas)
{
    if (!Style)
        return 0;

    INT XL, YL;
    UFont *Font = Style->Fonts[MenuState]->eventGetFont(Canvas->SizeX);
    Canvas->StrLen(Font, 1.f, 1.f, XL, YL, *Value);
    return XL;
}
