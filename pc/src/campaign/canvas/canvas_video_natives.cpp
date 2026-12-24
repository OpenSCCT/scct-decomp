// canvas_video_natives.cpp -- UCanvas::execVideoStop
#include "../script/script_frame.h"
#include "ucanvas.h"

// UCanvas::execVideoStop
void UCanvas::execVideoStop(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    VideoStop(0);
}
