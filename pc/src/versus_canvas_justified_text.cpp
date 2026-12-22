// versus_canvas_justified_text.cpp -- UCanvas: formatted text placed inside a rectangle
#include "versus_canvas_natives.h"

typedef char *va_list;
#define va_start(ap, v) (ap = (va_list)&(v) + sizeof(v))
#define va_end(ap) (ap = (va_list)0)

extern "C" {
__declspec(dllimport) int __cdecl _vsnwprintf(TCHAR *, unsigned int, const TCHAR *, va_list);
__declspec(dllimport) TCHAR *__cdecl wcschr(const TCHAR *, TCHAR);
}

// UCanvas::DrawTextJustified: draws text in the rectangle (X1, Y1)-(X2, Y2), centred in height.
// Justification 0 is left, 1 centred, 2 right and 3 filled to the width; 10 more understands
// button codes.
void __cdecl UCanvas::DrawTextJustified(BYTE Justification, FLOAT X1, FLOAT Y1, FLOAT X2, FLOAT Y2,
    const TCHAR *Format, ...)
{
    TCHAR Text[4096];
    va_list ArgPtr;
    va_start(ArgPtr, Format);
    _vsnwprintf(Text, 4096, Format, ArgPtr);
    va_end(ArgPtr);
    if (wcschr(Text, '\\'))
        ReplaceTextTokens(Text);

    CurX = 0.f;
    CurY = 0.f;
    INT XL, YL;
    StrLen(Font, 1.f, 1.f, XL, YL, Text);
    FLOAT Y = (Y2 - Y1) * 0.5f - YL / 2;
    CurY = Y;

    UBOOL bCoded = Justification > 9;
    if (bCoded)
        Justification -= 10;
    if (Justification == 0) {
        CurX = 0.f;
    } else if (Justification == 1) {
        if (XL > X2 - X1)
            CurX = 0.f;
        else
            CurX = (X2 - X1) * 0.5f - XL / 2;
    } else if (Justification == 2) {
        CurX = X2 - X1 - XL;
    }

    INT OldClipX = static_cast<INT>(ClipX);
    INT OldClipY = static_cast<INT>(ClipY);
    INT OldOrgX = static_cast<INT>(OrgX);
    INT OldOrgY = static_cast<INT>(OrgY);
    FLOAT Width = X2 - X1;
    OrgX = X1;
    OrgY = Y1;
    ClipX = Width;
    ClipY = Y2 - Y1;
    if (Justification == 3)
        DrawJustifiedLine(Font, 1.f, 1.f, static_cast<INT>(CurX), static_cast<INT>(Y),
            static_cast<INT>(Width), bCoded, Text, 1);
    else if (bCoded)
        DrawCodedGlyphLine(Font, 1.f, 1.f, static_cast<INT>(CurX), static_cast<INT>(Y), Text, 1);
    else
        DrawGlyphLine(Font, 1.f, 1.f, static_cast<INT>(CurX), static_cast<INT>(Y), Text, 1);
    ClipX = static_cast<FLOAT>(OldClipX);
    ClipY = static_cast<FLOAT>(OldClipY);
    OrgX = static_cast<FLOAT>(OldOrgX);
    OrgY = static_cast<FLOAT>(OldOrgY);
}

// Scaffolding for the link, not part of the unit.
void Driver_CanvasJustifiedText(UCanvas *Canvas, BYTE Justification, FLOAT *Box)
{
    Canvas->DrawTextJustified(Justification, Box[0], Box[1], Box[2], Box[3], L"%s", Box);
    Canvas->DrawTextJustified(Justification, Box[1], Box[2], Box[3], Box[0], L"%i", 1);
}
