// canvas_video_natives.cpp -- UCanvas::execVideoStop
#include "../script/script_frame_partial.h"
#include "canvas.h"

// UCanvas::execVideoStop
void UCanvas::execVideoStop(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    VideoStop(0);
}
