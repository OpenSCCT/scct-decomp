// versus_canvas_coded_text_native.cpp -- UCanvas: the script native that draws text with button codes
#include "versus_canvas_natives.h"

// UCanvas::execDrawTextTRC: draws wrapped text whose codes stand for controller buttons. The
// Engine native registration table names it.
void UCanvas::execDrawTextTRC(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(InText);
    P_GET_UBOOL_OPTX(CR, 1);
    P_FINISH;

    if (!Style)
        return;
    if (!Font) {
        Stack.Logf(NAME_Warning, L"DrawText: No font");
        return;
    }
    INT XL = 0, YL = 0;
    WrappedPrintTRCButton(Style, XL, YL, Font, ClipX * (1.0 / 640.0), ClipY * (1.0 / 480.0), bCenter,
        *InText);
    CurX += XL;
    CurYL = Max(CurYL, static_cast<FLOAT>(YL));
    if (CR) {
        CurX = 0.f;
        CurY += CurYL;
        CurYL = 0.f;
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_CanvasCodedText(Native *Out)
{
    Out[0] = reinterpret_cast<Native>(&UCanvas::execDrawTextTRC);
    Escape(GNatives);
}
