// canvas_reset.cpp -- UCanvas: back to the whole view at the start of a picture
#include "ucanvas.h"
#include "../engine/viewport.h"

// UCanvas::eventReset: lets the script set its values back. The name is that of the script event.
inline void UCanvas::eventReset()
{
    ProcessEvent(FindFunctionChecked(L"Reset"), 0);
}

// UCanvas::Update
//
// Lets the script set its values back and takes the size of the viewport (slot 25 of UCanvas; the name is a guess from
// the order of the slots).
void UCanvas::Update()
{
    eventReset();
    SizeX = ClipX = Viewport->SizeX;
    SizeY = ClipY = Viewport->SizeY;
}
