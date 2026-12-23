// list_tracking.cpp -- the parts of the Magma list under the mouse and under its button

#include "heap.h"
#include "contents.h"

// MgmList::SetHovered
void MgmList::SetHovered(INT Part)
{
    INT Previous = Hovered;
    Hovered = Part;
    if (Part != Previous) {
        RefreshPart(Previous);
        RefreshPart(Hovered);
    }
}

// MgmList::SetPressed
void MgmList::SetPressed(INT Part)
{
    INT Previous = Pressed;
    Pressed = Part;
    if (Part != Previous) {
        RefreshPart(Previous);
        RefreshPart(Pressed);
    }
}
