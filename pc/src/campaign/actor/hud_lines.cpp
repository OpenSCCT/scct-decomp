// hud_lines.cpp -- AHUD: lines in the world
#include "../engine/viewport.h"
#include "../object/class.h"
#include "../render/canvas_batches.h"
#include "../script/script_frame.h"
#include "controllers.h"
#include "hud.h"

// AHUD::execDraw3DLine: draws a line in the world. The name comes from the native table.
void AHUD::execDraw3DLine(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(Start);
    P_GET_VECTOR(End);
    P_GET_STRUCT(FColor, LineColor);
    P_FINISH;

    if (PlayerOwner && PlayerOwner->Player) {
        UViewport *Viewport = Cast<UViewport>(PlayerOwner->Player);
        if (Viewport) {
            FLineBatcher LineBatcher(Viewport->RI, 1);
            LineBatcher.DrawLine(Start, End, LineColor);
        }
    }
}
