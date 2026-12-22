// versus_canvas_text_natives.cpp -- UCanvas: the script natives that draw text
//
// The Engine native registration table names each function.
#include "versus_canvas_natives.h"

// UCanvas::execDrawText: draws wrapped text at the pen, scaled from a 640x480 layout.
void UCanvas::execDrawText(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(InText);
    P_GET_UBOOL_OPTX(CR, 1);
    P_FINISH;

    if (!Style)
        return;
    if (!Font) {
        Stack.Logf(NAME_ScriptWarning, L"DrawText: No font");
        return;
    }
    INT XL = 0, YL = 0;
    WrappedPrint(Style, XL, YL, Font, ClipX * (1.0 / 640.0), ClipY * (1.0 / 480.0), bCenter,
        const_cast<TCHAR *>(*InText));
    CurX += XL;
    CurYL = Max(CurYL, static_cast<FLOAT>(YL));
    if (CR) {
        CurX = 0.f;
        CurY += CurYL;
        CurYL = 0.f;
    }
}

// UCanvas::execDrawTextStretched: draws wrapped text at the pen with the given scales.
void UCanvas::execDrawTextStretched(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(InText);
    P_GET_FLOAT(ScaleX);
    P_GET_FLOAT(ScaleY);
    P_FINISH;

    if (!Style || ScaleX <= 0.f || ScaleY <= 0.f)
        return;
    if (!Font) {
        Stack.Logf(NAME_ScriptWarning, L"DrawText: No font");
        return;
    }
    INT XL = 0, YL = 0;
    WrappedPrint(Style, XL, YL, Font, ScaleX, ScaleY, bCenter, const_cast<TCHAR *>(*InText));
    CurX += XL;
    CurYL = Max(CurYL, static_cast<FLOAT>(YL));
}

// UCanvas::execDrawTextClipped: draws one line of text at the pen, cut at the clip region.
void UCanvas::execDrawTextClipped(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(InText);
    P_FINISH;

    if (!Font) {
        Stack.Logf(L"DrawTextClipped: No font");
        return;
    }
    DrawGlyphLine(Font, 1.f, 1.f, CurX, CurY, *InText, 1);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_CanvasTextNatives(Native *Out)
{
    Out[0] = reinterpret_cast<Native>(&UCanvas::execDrawText);
    Out[1] = reinterpret_cast<Native>(&UCanvas::execDrawTextStretched);
    Out[2] = reinterpret_cast<Native>(&UCanvas::execDrawTextClipped);
    Escape(GNatives);
}
