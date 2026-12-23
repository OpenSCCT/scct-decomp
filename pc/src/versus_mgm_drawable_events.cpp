// versus_mgm_drawable_events.cpp -- how the base of what Magma elements show passes input on

#include "versus_mgm_heap.h"
#include "unreal_types.h"
#include "versus_mgm_contents.h"

// Class and member names are invented.


// MgmContent::OnKeyDown
bool MgmContent::OnKeyDown(MgmWidget &Widget, const MgmKeyEvent &Event)
{
    return Widget.KeyDown(Event);
}

// MgmContent::OnKeyUp
bool MgmContent::OnKeyUp(MgmWidget &Widget, const MgmKeyEvent &Event)
{
    return Widget.KeyUp(Event);
}

// MgmContent::OnMouseDown
bool MgmContent::OnMouseDown(MgmWidget &Widget, const MgmMouseEvent &Event)
{
    return Widget.MouseDown(Event);
}

// MgmContent::OnMouseUp
bool MgmContent::OnMouseUp(MgmWidget &Widget, const MgmMouseEvent &Event)
{
    return Widget.MouseUp(Event);
}

// MgmContent::OnMouseDblClick
bool MgmContent::OnMouseDblClick(MgmWidget &Widget, const MgmMouseEvent &Event)
{
    return Widget.MouseDblClick(Event);
}

// MgmContent::OnMouseMove
bool MgmContent::OnMouseMove(MgmWidget &Widget, const MgmMouseEvent &Event)
{
    return Widget.MouseMove(Event);
}
