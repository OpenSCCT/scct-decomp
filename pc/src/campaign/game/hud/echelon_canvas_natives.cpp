// echelon_canvas_natives.cpp -- functions at file offsets 0x332a10 to 0x332a50.

#include "../../script/script_frame_partial.h"
#include "../../canvas/canvas.h"
#include "../../engine/player.h"

// UECanvas::execViewportSizeX
void UECanvas::execViewportSizeX(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(INT *)Result = Viewport->SizeX;
}

// UECanvas::execViewportSizeY
void UECanvas::execViewportSizeY(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(INT *)Result = Viewport->SizeY;
}
