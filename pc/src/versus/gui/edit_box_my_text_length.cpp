// Work item 0143: Versus RVA 0x15ca90-0x15cb2e.
// UGUIEditBox vtable slot 43 (0x15ca90).

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../core/name.h"
#include "../math/core_math.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../canvas/font.h"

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
#include "gui_font_get_font.h"

// Out-of-line helper at retail 0x1009d0. Compiled with /GL so LTCG passes
// InFont in ECX, Text in EAX, and (this, ScaleX, ScaleY, &XL, &YL) on the stack.
void UCanvas::StrLen(UFont *InFont, FLOAT ScaleX, FLOAT ScaleY, INT &XL, INT &YL, const TCHAR *Text)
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

// RVA 0x15ca90: UGUIEditBox::MyTextLength
INT UGUIEditBox::MyTextLength(UCanvas *Canvas)
{
    if (!Style)
        return 0;

    INT XL, YL;
    UFont *Font = Style->Fonts[MenuState]->eventGetFont(Canvas->SizeX);
    Canvas->StrLen(Font, 1.0f, 1.0f, XL, YL, *TextStr);
    return XL;
}

// Scaffolding for the LTCG link of 0x15ca90, not part of the unit.
inline void *operator new(unsigned int, void *Ptr) { return Ptr; }
void Escape(void *);
INT Driver_15ca90(void *Mem, UGUIEditBox *Box, UCanvas *Canvas, UFont *Font, const TCHAR *Text)
{
    Escape(new(Mem) UGUIEditBox);
    INT XL, YL;
    Canvas->StrLen(Font, 1.0f, 1.0f, XL, YL, Text);
    Escape(&XL);
    Escape(&YL);
    return Box->MyTextLength(Canvas);
}
