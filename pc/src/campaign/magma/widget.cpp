// widget.cpp -- the states of a child that takes input, and what it tells its handlers
#include "children.h"
#include "contents.h"

namespace magma {

// Widget::Accept
void Widget::Accept(Visitor &visitor)
{
    visitor.VisitWidget(*this);
}

// Widget::GetState
int Widget::GetState() const
{
    if (!enabled)
        return STATE_Disabled;
    if (pressed)
        return STATE_Pressed;
    if (focused)
        return STATE_Selected;
    if (hovered)
        return STATE_Over;
    return STATE_Enabled;
}

// Widget::SetEnabled
void Widget::SetEnabled(bool value)
{
    if (enabled != value) {
        enabled = value;
        if (!enabled) {
            pressed = false;
            hovered = false;
        }
        content->OnStateChanged(*this);
    }
}

// Widget::SetPressed
void Widget::SetPressed(bool value)
{
    if (pressed != value && enabled) {
        pressed = value;
        content->OnStateChanged(*this);
    }
}

// Widget::SetFocused
void Widget::SetFocused(bool value)
{
    if (focused != value && enabled) {
        focused = value;
        content->OnStateChanged(*this);
    }
}

// Widget::SetHovered
void Widget::SetHovered(bool value)
{
    if (hovered != value && enabled) {
        hovered = value;
        content->OnStateChanged(*this);
    }
}

// Widget::MoveFocus gives the focus to the next enabled neighbor.
Widget *Widget::MoveFocus(Direction direction)
{
    Widget *next = this;
    do {
        next = next->neighbors[direction];
    } while (next && !next->enabled && next != this);
    if (!next || next == this)
        return this;
    EndFocus();
    next->BeginFocus();
    return next;
}

// Widget::SetFocus
bool Widget::SetFocus()
{
    for (WidgetHandlerVector::reverse_iterator it = handlers.rbegin(); it != handlers.rend(); ++it) {
        if ((*it)->active && (*it)->OnSetFocus(*this))
            return true;
    }
    return false;
}

// Widget::KillFocus
bool Widget::KillFocus()
{
    for (WidgetHandlerVector::reverse_iterator it = handlers.rbegin(); it != handlers.rend(); ++it) {
        if ((*it)->active && (*it)->OnKillFocus(*this))
            return true;
    }
    return false;
}

// Widget::Activate
bool Widget::Activate()
{
    for (WidgetHandlerVector::reverse_iterator it = handlers.rbegin(); it != handlers.rend(); ++it) {
        if ((*it)->active && (*it)->OnActivate(*this))
            return true;
    }
    return false;
}

// Widget::Escape
bool Widget::Escape()
{
    for (WidgetHandlerVector::reverse_iterator it = handlers.rbegin(); it != handlers.rend(); ++it) {
        if ((*it)->active && (*it)->OnEscape(*this))
            return true;
    }
    return false;
}

// Widget::KeyDown
bool Widget::KeyDown(const KeyEvent &event)
{
    for (WidgetHandlerVector::reverse_iterator it = handlers.rbegin(); it != handlers.rend(); ++it) {
        if ((*it)->active && (*it)->OnKeyDown(*this, event))
            return true;
    }
    return false;
}

// Widget::KeyUp
bool Widget::KeyUp(const KeyEvent &event)
{
    for (WidgetHandlerVector::reverse_iterator it = handlers.rbegin(); it != handlers.rend(); ++it) {
        if ((*it)->active && (*it)->OnKeyUp(*this, event))
            return true;
    }
    return false;
}

// Widget::MouseDown
bool Widget::MouseDown(const MouseEvent &event)
{
    for (WidgetHandlerVector::reverse_iterator it = handlers.rbegin(); it != handlers.rend(); ++it) {
        if ((*it)->active && (*it)->OnMouseDown(*this, event))
            return true;
    }
    return false;
}

// Widget::MouseUp
bool Widget::MouseUp(const MouseEvent &event)
{
    for (WidgetHandlerVector::reverse_iterator it = handlers.rbegin(); it != handlers.rend(); ++it) {
        if ((*it)->active && (*it)->OnMouseUp(*this, event))
            return true;
    }
    return false;
}

// Widget::MouseDblClick
bool Widget::MouseDblClick(const MouseEvent &event)
{
    for (WidgetHandlerVector::reverse_iterator it = handlers.rbegin(); it != handlers.rend(); ++it) {
        if ((*it)->active && (*it)->OnMouseDblClick(*this, event))
            return true;
    }
    return false;
}

// Widget::MouseMove
bool Widget::MouseMove(const MouseEvent &event)
{
    for (WidgetHandlerVector::reverse_iterator it = handlers.rbegin(); it != handlers.rend(); ++it) {
        if ((*it)->active && (*it)->OnMouseMove(*this, event))
            return true;
    }
    return false;
}

// Widget::MouseEnter
bool Widget::MouseEnter()
{
    for (WidgetHandlerVector::reverse_iterator it = handlers.rbegin(); it != handlers.rend(); ++it) {
        if ((*it)->active && (*it)->OnMouseEnter(*this))
            return true;
    }
    return false;
}

// Widget::MouseLeave
bool Widget::MouseLeave()
{
    for (WidgetHandlerVector::reverse_iterator it = handlers.rbegin(); it != handlers.rend(); ++it) {
        if ((*it)->active && (*it)->OnMouseLeave(*this))
            return true;
    }
    return false;
}

// Widget::BeginFocus
bool Widget::BeginFocus()
{
    if (enabled) {
        focused = true;
        content->OnStateChanged(*this);
        return SetFocus();
    }
    return false;
}

// Widget::EndFocus
bool Widget::EndFocus()
{
    focused = false;
    content->OnStateChanged(*this);
    return KillFocus();
}

// Widget::Press
bool Widget::Press()
{
    return enabled ? Activate() : false;
}

// Widget::Cancel
bool Widget::Cancel()
{
    return enabled ? Escape() : false;
}

// Widget::~Widget
Widget::~Widget()
{
}

// Widget::PopHandler
WidgetHandlerReference Widget::PopHandler()
{
    WidgetHandlerReference handler;
    if (!handlers.empty()) {
        handler = handlers.back();
        handlers.pop_back();
    }
    return handler;
}

// Widget::ClearHandlers
void Widget::ClearHandlers()
{
    handlers.clear();
}

// Widget::Widget
Widget::Widget(Content *inContent)
    : Child(inContent), isDefault(false), enabled(true), pressed(false), focused(false), hovered(false)
{
    for (int i = 0; i < DIRECTION_Count; ++i)
        neighbors[i] = 0;
}

// Widget::PushHandler
void Widget::PushHandler(WidgetHandlerReference handler)
{
    handlers.push_back(handler);
}

} // namespace magma
