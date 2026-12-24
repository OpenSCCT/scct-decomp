// page.cpp -- the widgets of a page, and what the page tells its handlers
#include "areas.h"
#include "children.h"
#include "contents.h"
#include "render_state.h"

namespace magma {

// Page::GetType
int Page::GetType() const
{
    return AREA_Page;
}

// Page::Accept
void Page::Accept(Visitor &visitor)
{
    visitor.VisitPage(*this);
}

// Page::SelectFocused finds the widget that has the focus.
void Page::SelectFocused()
{
    for (int i = 0; i < GetChildCount(); ++i) {
        Widget *widget = static_cast<Widget *>(GetChild(i));
        if (IsWidget(widget) && widget->focused) {
            focused = widget;
            break;
        }
    }
}

// Page::PushWidgetHandler lets every widget tell a handler about its events.
void Page::PushWidgetHandler(WidgetHandlerReference handler)
{
    for (int i = 0; i < GetChildCount(); ++i) {
        if (IsWidget(GetChild(i)))
            static_cast<Widget *>(GetChild(i))->PushHandler(handler);
    }
}

// Page::ClearWidgetHandlers
void Page::ClearWidgetHandlers()
{
    for (int i = 0; i < GetChildCount(); ++i) {
        if (IsWidget(GetChild(i)))
            static_cast<Widget *>(GetChild(i))->ClearHandlers();
    }
}

// Page::PushDrawHandler
void Page::PushDrawHandler(DrawHandlerReference handler)
{
    for (int i = 0; i < GetChildCount(); ++i)
        GetChild(i)->PushDrawHandler(handler);
}

// Page::ClearDrawHandlers
void Page::ClearDrawHandlers()
{
    for (int i = 0; i < GetChildCount(); ++i)
        GetChild(i)->ClearDrawHandlers();
}

// Page::DrawCursor
void Page::DrawCursor(const Point &position)
{
    if (!cursors.empty()) {
        PositionKeyframe key(position);
        PositionKeyframe combined;
        renderState->Combine(combined, key);
        renderState->PushPosition(combined);
        cursors.back()->Draw();
        renderState->PopPosition();
    }
}

// Page::HitTest gives the topmost widget under a point.
Widget *Page::HitTest(const Point &position) const
{
    for (int i = GetChildCount() - 1; i >= 0; --i) {
        Widget *widget = static_cast<Widget *>(GetChild(i));
        if (IsWidget(widget) && widget->visible) {
            Region bounds;
            widget->content->GetBounds(bounds);
            if (bounds.Contains(position))
                return widget;
        }
    }
    return 0;
}

// Page::KeyDown
bool Page::KeyDown(const KeyEvent &event)
{
    if (focused) {
        bool handled = false;
        if (!IsWidget(focused) || focused->enabled)
            handled = focused->content->OnKeyDown(*focused, event);
        SelectFocused();
        return handled;
    }
    return false;
}

// Page::KeyUp
bool Page::KeyUp(const KeyEvent &event)
{
    if (focused) {
        bool handled = focused->content->OnKeyUp(*focused, event);
        SelectFocused();
        return handled;
    }
    return false;
}

// Page::MouseDown gives the widget under the mouse the focus.
bool Page::MouseDown(const MouseEvent &event)
{
    pressed = captured ? captured : HitTest(event.position);
    if (pressed) {
        if (!pressed->content->OnMouseDown(*pressed, event)) {
            if (focused && focused != pressed)
                focused->EndFocus();
            focused = pressed;
            focused->BeginFocus();
        } else {
            SelectFocused();
        }
        SetCaptured(pressed);
        return true;
    }
    return false;
}

// Page::MouseUp
bool Page::MouseUp(const MouseEvent &event)
{
    bool handled = false;
    if (captured) {
        captured->content->OnMouseUp(*captured, event);
        SelectFocused();
        SetCaptured(captured);
        handled = true;
    } else {
        Widget *hit = HitTest(event.position);
        if (hit && hit == pressed) {
            hit->content->OnMouseUp(*hit, event);
            SelectFocused();
            SetCaptured(hit);
            handled = true;
        }
    }
    pressed = 0;
    return handled;
}

// Page::MouseDblClick
bool Page::MouseDblClick(const MouseEvent &event)
{
    Widget *hit = captured;
    if (!hit)
        hit = HitTest(event.position);
    if (hit) {
        hit->content->OnMouseDblClick(*hit, event);
        SelectFocused();
        SetCaptured(hit);
        return true;
    }
    return false;
}

// Page::MouseMove
bool Page::MouseMove(const MouseEvent &event)
{
    if (captured) {
        captured->content->OnMouseMove(*captured, event);
        return true;
    }
    Widget *hit = HitTest(event.position);
    if (hit != hovered) {
        if (hovered)
            hovered->content->OnMouseLeave(*hovered);
        hovered = hit;
        if (hit)
            hit->content->OnMouseEnter(*hit);
    }
    if (hit)
        hit->content->OnMouseMove(*hit, event);
    return true;
}

// Page::PopCursor
Cursor *Page::PopCursor()
{
    Cursor *cursor = 0;
    if (!cursors.empty()) {
        cursor = cursors.back();
        cursors.pop_back();
    }
    return cursor;
}

// Page::Activate
void Page::Activate()
{
    for (PageHandlerVector::reverse_iterator it = handlers.rbegin(); it != handlers.rend(); ++it) {
        if ((*it)->Activate(this))
            break;
    }
}

// Page::Deactivate
void Page::Deactivate()
{
    if (hovered) {
        hovered->content->OnMouseLeave(*hovered);
        hovered = 0;
    }
    if (captured)
        captured = 0;
    for (PageHandlerVector::reverse_iterator it = handlers.rbegin(); it != handlers.rend(); ++it) {
        if ((*it)->Deactivate(this))
            break;
    }
}

// Page::PagePushed
void Page::PagePushed(Page *pushed)
{
    for (PageHandlerVector::reverse_iterator it = handlers.rbegin(); it != handlers.rend(); ++it) {
        if ((*it)->PagePushed(this, pushed))
            break;
    }
}

// Page::PagePopped
void Page::PagePopped(Page *popped)
{
    for (PageHandlerVector::reverse_iterator it = handlers.rbegin(); it != handlers.rend(); ++it) {
        if ((*it)->PagePopped(this, popped))
            break;
    }
}

// Page::Tick
void Page::Tick(int elapsed)
{
    Area::Tick(elapsed);
    if (!cursors.empty())
        cursors.back()->Tick(elapsed);
    for (PageHandlerVector::reverse_iterator it = handlers.rbegin(); it != handlers.rend(); ++it) {
        if ((*it)->Tick(this, elapsed))
            break;
    }
}

// Page::PopHandler
PageHandlerReference Page::PopHandler()
{
    PageHandlerReference handler;
    if (!handlers.empty()) {
        handler = handlers.back();
        handlers.pop_back();
    }
    return handler;
}

// Page::ClearHandlers
void Page::ClearHandlers()
{
    handlers.clear();
}

// Page::PushCursor
void Page::PushCursor(Cursor *cursor, bool play)
{
    cursor->SetTime(0, true);
    cursor->SetPlaying(play);
    cursors.push_back(cursor);
}

// Page::Page
Page::Page()
    : focused(0), hovered(0), pressed(0), captured(0)
{
}

// Page::PushHandler
void Page::PushHandler(PageHandlerReference handler)
{
    handlers.push_back(handler);
}

} // namespace magma
