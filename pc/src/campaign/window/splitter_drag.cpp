// splitter_drag.cpp -- the lines that follow the mouse while a split is dragged, as the launcher has them
//
// The launcher has the classes of the windows a second time, with tables of its own (0x110b9eec for this one).
#include "window.h"

// WDragInterceptor::OnMouseMove: the lines follow the mouse inside their limits. The name is that of Versus.
void WDragInterceptor::OnMouseMove(DWORD Flags, FPoint Location)
{
    ToggleDraw(0);
    for (INT i = 0; i < 2; i++)
        if (unk_44(i) != -1)
            DragPos(i) = Clamp(DragPos(i) + Location(i) - OldMouseLocation(i), DragClamp.Min(i), DragClamp.Max(i));
    ToggleDraw(0);
    OldMouseLocation = Location;
}
