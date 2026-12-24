// echelon_canvas_natives.cpp -- functions at file offsets 0x332a10 to 0x332a50.

#include "../../script/script_frame.h"
#include "../../canvas/ucanvas.h"
#include "../../engine/viewport.h"
#include "echelon_canvas.h"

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
