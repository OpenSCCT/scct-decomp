// button_inst.cpp -- the content of a button, which turns input into states
#include "instances.h"

namespace magma {

// ButtonInst::Accept
void ButtonInst::Accept(Visitor &visitor)
{
    visitor.VisitButtonInst(*this);
}

// ButtonInst::OnKeyDown
bool ButtonInst::OnKeyDown(Widget &widget, const KeyEvent &event)
{
    bool handled = widget.KeyDown(event);
    if (takesInput) {
        switch (event.key) {
        case KEY_Up:
        case KEY_StickUp:
            widget.MoveFocus(DIRECTION_Up);
            return true;
        case KEY_Left:
            widget.MoveFocus(DIRECTION_Left);
            return true;
        case KEY_Right:
            widget.MoveFocus(DIRECTION_Right);
            return true;
        case KEY_Tab:
            if (widget.MoveFocus(DIRECTION_Right) == &widget)
                widget.MoveFocus(DIRECTION_Down);
            return true;
        case KEY_Down:
        case KEY_StickDown:
            widget.MoveFocus(DIRECTION_Down);
            return true;
        }
    }
    return handled;
}

// ButtonInst::OnKeyUp
bool ButtonInst::OnKeyUp(Widget &widget, const KeyEvent &event)
{
    bool handled = widget.KeyUp(event);
    if (takesInput) {
        switch (event.key) {
        case KEY_Enter:
        case KEY_ConfirmButton:
            widget.Press();
            return true;
        case KEY_Escape:
        case KEY_CancelButton:
        case KEY_BackButton:
            widget.Cancel();
            return true;
        }
        widget.SetPressed(false);
    }
    return handled;
}

// ButtonInst::OnMouseDown
bool ButtonInst::OnMouseDown(Widget &widget, const MouseEvent &event)
{
    widget.MouseDown(event);
    if (takesInput)
        widget.SetPressed(true);
    return !takesInput;
}

// ButtonInst::OnMouseUp
bool ButtonInst::OnMouseUp(Widget &widget, const MouseEvent &event)
{
    widget.MouseUp(event);
    if (takesInput && !needsDblClick) {
        widget.SetPressed(false);
        widget.Press();
    }
    return !takesInput;
}

// ButtonInst::OnMouseDblClick
bool ButtonInst::OnMouseDblClick(Widget &widget, const MouseEvent &event)
{
    widget.MouseDblClick(event);
    if (takesInput && needsDblClick) {
        widget.SetPressed(false);
        widget.Press();
    }
    return !takesInput;
}

// ButtonInst::OnMouseEnter
bool ButtonInst::OnMouseEnter(Widget &widget)
{
    widget.MouseEnter();
    if (takesInput) {
        if (!hoversFocused && widget.focused)
            return false;
        widget.SetHovered(true);
    }
    return !takesInput;
}

// ButtonInst::OnMouseLeave
bool ButtonInst::OnMouseLeave(Widget &widget)
{
    widget.MouseLeave();
    if (takesInput) {
        widget.SetHovered(false);
        widget.SetPressed(false);
    }
    return !takesInput;
}

// ButtonInst::OnStateChanged
void ButtonInst::OnStateChanged(Widget &widget)
{
    ButtonArea *area = static_cast<ButtonArea *>(link.area);
    if (area && (area->GetType() == AREA_Button || area->GetType() == AREA_CheckBox)) {
        area->SetState(widget.GetState(), true, link.timing->GetsPlaying());
        time = area->GetTime();
        playing = area->IsPlaying();
    }
}

// ButtonInst::ButtonInst
ButtonInst::ButtonInst()
    : takesInput(true), hoversFocused(false), needsDblClick(false)
{
}

// ButtonInst::GetType
int ButtonInst::GetType() const
{
    return CONTENT_ButtonInst;
}

} // namespace magma
