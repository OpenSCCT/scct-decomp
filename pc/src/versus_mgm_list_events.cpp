// versus_mgm_list_events.cpp -- mouse and focus events of the Magma list

#include "versus_mgm_heap.h"
#include "versus_mgm_list_events.h"

// MgmListContent::OnStateChanged
void MgmListContent::OnStateChanged(MgmListOwner &Owner, INT Place)
{
    bSelecting = Owner.bFocused;
    RefreshLine(Selected, Place);
}

// MgmListContent::OnMousePressed
bool MgmListContent::OnMousePressed(MgmListOwner &Owner, const MgmMouseEvent &Event)
{
    Owner.MousePressed(Event);
    if (bEnabled) {
        SetPressed(FindPart(Event.Position));
        SetHovered(Pressed);
    }
    return !bEnabled;
}

// MgmListContent::OnMouseMoved
bool MgmListContent::OnMouseMoved(MgmListOwner &Owner, const MgmMouseEvent &Event)
{
    Owner.MouseMoved(Event);
    if (bEnabled) {
        SetHovered(FindPart(Event.Position));
        if (Pressed != Hovered)
            SetPressed(MGMLIST_None);
    }
    return !bEnabled;
}
