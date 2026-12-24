// content_base.cpp -- the base of what a child shows, which passes the input on to the widget's handlers
#include "contents.h"
#include "children.h"

namespace magma {

// Content::~Content
Content::~Content()
{
}

// Content::GetBounds
Region &Content::GetBounds(Region &bounds)
{
    if (HasRectKeyframe(GetType())) {
        const RectKeyframe *rect = static_cast<RectKeyframe *>(keyframe);
        bounds.left = rect->region.left;
        bounds.top = rect->region.top;
        bounds.right = rect->region.right;
        bounds.bottom = rect->region.bottom;
    }
    return bounds;
}

// Content::OnKeyDown
bool Content::OnKeyDown(Widget &widget, const KeyEvent &event)
{
    return widget.KeyDown(event);
}

// Content::OnKeyUp
bool Content::OnKeyUp(Widget &widget, const KeyEvent &event)
{
    return widget.KeyUp(event);
}

// Content::OnMouseDown
bool Content::OnMouseDown(Widget &widget, const MouseEvent &event)
{
    return widget.MouseDown(event);
}

// Content::OnMouseUp
bool Content::OnMouseUp(Widget &widget, const MouseEvent &event)
{
    return widget.MouseUp(event);
}

// Content::OnMouseDblClick
bool Content::OnMouseDblClick(Widget &widget, const MouseEvent &event)
{
    return widget.MouseDblClick(event);
}

// Content::OnMouseMove
bool Content::OnMouseMove(Widget &widget, const MouseEvent &event)
{
    return widget.MouseMove(event);
}

// Content::OnMouseEnter
bool Content::OnMouseEnter(Widget &widget)
{
    return widget.MouseEnter();
}

// Content::OnMouseLeave
bool Content::OnMouseLeave(Widget &widget)
{
    return widget.MouseLeave();
}

// Content::GetAnchor gives the point a tool tip hangs at.
Point Content::GetAnchor()
{
    Region bounds;
    GetBounds(bounds);
    return Point(bounds.left + (bounds.right - bounds.left) / 2, bounds.bottom - (bounds.bottom - bounds.top) / 4);
}

} // namespace magma
