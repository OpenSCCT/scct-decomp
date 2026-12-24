// canvas_wrapped_text.cpp -- UCanvas: the functions with a text buffer of their own
#include "../core/app_strings.h"
#include "ucanvas.h"

// UCanvas::WrappedStrLenf: measures a formatted text in lines. The name is from Versus.
void __cdecl UCanvas::WrappedStrLenf(UFont *Font, INT &XL, INT &YL, const TCHAR *Format, ...)
{
    TCHAR Text[4096];
    GET_VARARGS(Text, ARRAY_COUNT(Text), Format);
    WrappedPrint(this, 0, XL, YL, Font, 0, Text);
}

// UCanvas::WrappedPrintf: draws a formatted text in lines. The name is from Versus.
void __cdecl UCanvas::WrappedPrintf(UFont *Font, UBOOL Center, const TCHAR *Format, ...)
{
    TCHAR Text[4096];
    GET_VARARGS(Text, ARRAY_COUNT(Text), Format);
    INT XL = 0, YL = 0;
    WrappedPrint(this, 1, XL, YL, Font, Center, Text);
}
