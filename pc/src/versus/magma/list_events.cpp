// list_events.cpp -- mouse and focus events of the Magma list

#include "heap.h"
#include "contents.h"

// MgmList::OnStateChanged
void MgmList::OnStateChanged(MgmWidget &Owner, INT Place)
{
    bSelecting = Owner.bFocused;
    RefreshLine(Selected, Place);
}

// MgmList::OnMouseDown
bool MgmList::OnMouseDown(MgmWidget &Owner, const MgmMouseEvent &Event)
{
    Owner.MouseDown(Event);
    if (bEnabled) {
        SetPressed(FindPart(Event.Position));
        SetHovered(Pressed);
    }
    return !bEnabled;
}

// MgmList::OnMouseMove
bool MgmList::OnMouseMove(MgmWidget &Owner, const MgmMouseEvent &Event)
{
    Owner.MouseMove(Event);
    if (bEnabled) {
        SetHovered(FindPart(Event.Position));
        if (Pressed != Hovered)
            SetPressed(MGMLIST_None);
    }
    return !bEnabled;
}
