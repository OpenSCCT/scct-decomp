// w4_item_0145.cpp -- Versus RVA 0x15d390 (UGUIVertList::PreDraw)

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../core/name.h"
#include "../math/core_math.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../canvas/font.h"

extern "C" __declspec(dllimport) double __cdecl floor(double);

inline INT appFloor(FLOAT F)
{
    return (INT)floor(F);
}

struct FGuid;
class UFunction;

struct FCharRemapPair {
    INT   HashNext;
    TCHAR Key;
    TCHAR Value;
};

#include "../canvas/canvas.h"
#include "../canvas/character_map_find.h"
#include "../canvas/font_char_size.h"
#include "gui_controls.h"

struct UGUIFont_eventGetFont_Parms {
    INT    XRes;
    UFont *ReturnValue;
};

// UGUIVertList::PreDraw (RVA 0x15d390)
void UGUIVertList::PreDraw(UCanvas *Canvas)
{
    if (!bVisible || !Style)
        return;

    UGUIComponent::PreDraw(Canvas);

    Canvas->Font = Style->Fonts[MenuState]->eventGetFont(Canvas->SizeX);
    if (!Canvas->Font)
        return;

    INT XL, YL;
    Canvas->StrLen(Canvas->Font, 1.0f, 1.0f, XL, YL, L"WQ,2");
    ItemHeight = YL;
    ItemsPerPage = appFloor((ClientBounds[3] - ClientBounds[1]) / YL);
}

// Scaffolding for the LTCG link of 0x15d390, not part of the unit.
#pragma auto_inline(off)
void UCanvas::StrLen(UFont *InFont, FLOAT ScaleX, FLOAT ScaleY,
                            INT &XL, INT &YL, const TCHAR *Text)
{
    XL = 0;
    YL = 0;
    if (!InFont) {
        InFont = Font;
        if (!InFont)
            return;
    }
    for (INT i = 0; Text[i]; i++) {
        INT W, H;
        InFont->GetCharSize(Text[i], W, H);
        if (Text[i + 1])
            W += InFont->Kerning;
        XL += (INT)(W * ScaleX);
        INT ScaledH = (INT)(H * ScaleY);
        if (YL < ScaledH)
            YL = ScaledH;
    }
}

UFont *UGUIFont::eventGetFont(INT XRes)
{
    UGUIFont_eventGetFont_Parms Parms;
    Parms.ReturnValue = 0;
    Parms.XRes = XRes;
    ProcessEvent(FindFunctionChecked(NAME_GetFont), &Parms);
    return Parms.ReturnValue;
}
#pragma auto_inline(on)

inline void *operator new(unsigned int, void *Ptr) { return Ptr; }
void Escape(void *);
void Driver_15d390(void *Mem, UGUIList *List, UCanvas *Canvas, UGUIFont *GuiFont,
                   UFont *Font, INT XRes, const TCHAR *Text)
{
    Escape(new(Mem) UGUIList);
    Escape(GuiFont->eventGetFont(XRes));
    INT XL, YL;
    Canvas->StrLen(Font, 1.0f, 1.0f, XL, YL, Text);
    Escape(&XL);
    Escape(&YL);
    List->UGUIVertList::PreDraw(Canvas);
}
