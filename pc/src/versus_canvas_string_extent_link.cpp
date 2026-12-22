// versus_canvas_string_extent_link.cpp -- UCanvas::StrLen linked in as context for its callers
#include "versus_build.h"
#include "versus_canvas.h"
#include "versus_canvas_font.h"

// UCanvas::StrLen (0x1009d0, a unit of versus_canvas_text_size.cpp)
void UCanvas::StrLen(UFont *InFont, FLOAT ScaleX, FLOAT ScaleY, INT &XL, INT &YL, const TCHAR *Text)
{
    XL = 0;
    YL = 0;
    if (!InFont) {
        // A caller reads its font again after the call, as retail does, only when StrLen reads the
        // member through a reference. The code of StrLen itself is the same either way.
        UFont *&CanvasFont = Font;
        InFont = CanvasFont;
        if (!InFont)
            return;
    }

    for (INT i = 0; Text[i]; ++i) {
        INT Width, Height;
        InFont->GetCharSize(Text[i], Width, Height);
        INT ScaledWidth;
        if (Text[i + 1])
            ScaledWidth = (INT)((Width + InFont->Kerning) * ScaleX);
        else
            ScaledWidth = (INT)(Width * ScaleX);
        INT ScaledHeight = (INT)(Height * ScaleY);
        XL += ScaledWidth;
        if (YL < ScaledHeight)
            YL = ScaledHeight;
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_CanvasStringExtent(UCanvas *Canvas, UFont *Font, INT *Size, const TCHAR *Text)
{
    Canvas->StrLen(Font, 1.f, 2.f, Size[0], Size[1], Text);
    Canvas->StrLen(Canvas->Font, 2.f, 1.f, Size[2], Size[3], Text + 1);
}
