// canvas_text_clipped_print.cpp -- UCanvas: one line of text at the pen
#include "../build.h"
#include "../object/object_unmerged.h"
#include "../math/core_math.h"
#include "canvas.h"

// UCanvas::ClippedPrint (0x103ed0): one line at the pen, cut at the borders. This build ignores
// Center.
__declspec(noinline) void UCanvas::ClippedPrint(UFont *InFont, FLOAT ScaleX, FLOAT ScaleY,
    UBOOL Center, const TCHAR *Text)
{
    DrawGlyphLine(InFont, ScaleX, ScaleY, (INT)CurX, (INT)CurY, Text, 1);
}

// Scaffolding for the link, not part of the unit: retail's callers.
void Driver_103ed0(UCanvas *C, UFont *F, const TCHAR *T, const TCHAR *T2)
{
    C->ClippedPrint(F, 1.f, 1.f, 0, T);
    C->ClippedPrint(F, 1.f, 1.f, 1, T2);
}
