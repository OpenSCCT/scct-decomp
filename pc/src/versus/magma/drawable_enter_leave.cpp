// drawable_enter_leave.cpp -- how the base of what Magma elements show passes on the
// pointer entering and leaving
//
// The other input events are in magma/drawable.cpp. Class and member names are
// invented.

#include "heap.h"
#include "contents.h"

// MgmContent::OnMouseEnter
bool MgmContent::OnMouseEnter(MgmWidget &Widget)
{
    return Widget.MouseEnter();
}

// MgmContent::OnMouseLeave
bool MgmContent::OnMouseLeave(MgmWidget &Widget)
{
    return Widget.MouseLeave();
}
