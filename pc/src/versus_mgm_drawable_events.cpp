// versus_mgm_drawable_events.cpp -- how the base of what Magma elements show passes input on

#include "versus_mgm_heap.h"
#include "unreal_types.h"

// Class and member names are invented.

struct MgmKeyEvent;
struct MgmMouseEvent;

// The widget that shows the drawable. Each member offers the event to the widget's handlers. True
// means one of them took it.
class MgmWidget {
public:
    bool KeyDown(const MgmKeyEvent &Event);
    bool KeyUp(const MgmKeyEvent &Event);
    bool MousePressed(const MgmMouseEvent &Event);
    bool MouseReleased(const MgmMouseEvent &Event);
    bool DispatchSlot10(const MgmMouseEvent &Event);
    bool MouseMoved(const MgmMouseEvent &Event);
};

// The base of images, texts, sliders and lists: vtable at VA 0x10bf0e60. The slots before the
// input events are declared in versus_mgm_drawable_bounds.cpp.
class MgmDrawable {
public:
    virtual bool OnKeyDown(MgmWidget &Widget, const MgmKeyEvent &Event);
    virtual bool OnKeyUp(MgmWidget &Widget, const MgmKeyEvent &Event);
    virtual bool OnMousePressed(MgmWidget &Widget, const MgmMouseEvent &Event);
    virtual bool OnMouseReleased(MgmWidget &Widget, const MgmMouseEvent &Event);
    virtual bool DrawableSlot12(MgmWidget &Widget, const MgmMouseEvent &Event);
    virtual bool OnMouseMoved(MgmWidget &Widget, const MgmMouseEvent &Event);
};

// MgmDrawable::OnKeyDown
bool MgmDrawable::OnKeyDown(MgmWidget &Widget, const MgmKeyEvent &Event)
{
    return Widget.KeyDown(Event);
}

// MgmDrawable::OnKeyUp
bool MgmDrawable::OnKeyUp(MgmWidget &Widget, const MgmKeyEvent &Event)
{
    return Widget.KeyUp(Event);
}

// MgmDrawable::OnMousePressed
bool MgmDrawable::OnMousePressed(MgmWidget &Widget, const MgmMouseEvent &Event)
{
    return Widget.MousePressed(Event);
}

// MgmDrawable::OnMouseReleased
bool MgmDrawable::OnMouseReleased(MgmWidget &Widget, const MgmMouseEvent &Event)
{
    return Widget.MouseReleased(Event);
}

// MgmDrawable::DrawableSlot12
bool MgmDrawable::DrawableSlot12(MgmWidget &Widget, const MgmMouseEvent &Event)
{
    return Widget.DispatchSlot10(Event);
}

// MgmDrawable::OnMouseMoved
bool MgmDrawable::OnMouseMoved(MgmWidget &Widget, const MgmMouseEvent &Event)
{
    return Widget.MouseMoved(Event);
}
