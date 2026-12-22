// versus_mgm_drawable_enter_leave.cpp -- how the base of what Magma elements show passes on the
// pointer entering and leaving
//
// The other input events are in versus_mgm_drawable_events.cpp. Class and member names are
// invented.

#include "versus_mgm_heap.h"
#include "versus_mgm_elements.h"

// MgmContent::OnMouseEntered
bool MgmContent::OnMouseEntered(MgmWidget &Widget)
{
    return Widget.MouseEntered();
}

// MgmContent::OnMouseLeft
bool MgmContent::OnMouseLeft(MgmWidget &Widget)
{
    return Widget.MouseLeft();
}
