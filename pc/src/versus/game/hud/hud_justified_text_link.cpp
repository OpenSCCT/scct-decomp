// hud_justified_text_link.cpp -- UCanvas::DrawTextJustified, kept a call, as context
// for the HUD functions that call it
#define VERSUS_MATRIX_TRANSFORM_VECTOR_CALLED   // retail calls the copy out of line
#include "hud_layout.h"

INT GetVarArgs(TCHAR *Dest, INT Count, const TCHAR *Format, void *Arguments);
void DrawJustifiedText(UCanvas *Canvas, BYTE Justification, FLOAT X1, FLOAT Y1, FLOAT X2, FLOAT Y2,
                       const TCHAR *Text);

// UCanvas::DrawTextJustified
// FAKEMATCH: the original is UCanvas::DrawTextJustified, 0x102e40; this keeps only its use of the
// arguments
__declspec(noinline) void __cdecl UCanvas::DrawTextJustified(BYTE Justification, FLOAT X1, FLOAT Y1,
                                                             FLOAT X2, FLOAT Y2,
                                                             const TCHAR *Format, ...)
{
    TCHAR Text[4096];
    GetVarArgs(Text, 4096, Format, &Format + 1);
    CurX = 0;
    CurY = 0;
    DrawJustifiedText(this, Justification, X1, Y1, X2, Y2, Text);
}

// Scaffolding for the link, not part of the unit.
void Driver_HudJustifiedText(UCanvas *Canvas, const TCHAR *Text)
{
    Canvas[0].DrawTextJustified(0, 1.0f, 2.0f, 3.0f, 4.0f, Text);
    Canvas[1].DrawTextJustified(1, 2.0f, 3.0f, 4.0f, 5.0f, Text + 1);
}
