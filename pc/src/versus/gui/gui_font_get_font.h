// gui_font_get_font.h -- UGUIFont::eventGetFont for the sources that have it in line
#ifndef VERSUS_GUI_GUI_FONT_GET_FONT_H
#define VERSUS_GUI_GUI_FONT_GET_FONT_H

#include "gui_core.h"

struct FGUIFont_GetFont_Parms {
    INT    XRes;
    UFont *ReturnValue;
};

// UGUIFont::eventGetFont: the font for the horizontal resolution given
inline UFont *UGUIFont::eventGetFont(INT XRes)
{
    FGUIFont_GetFont_Parms Parms;
    Parms.XRes = XRes;
    Parms.ReturnValue = 0;
    ProcessEvent(FindFunctionChecked(NAME_GetFont, 0), &Parms, 0);
    return Parms.ReturnValue;
}

#endif
