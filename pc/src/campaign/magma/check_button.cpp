// check_button.cpp -- a widget that is on or off
#include "children.h"

namespace magma {

// CheckButton::CheckButton
CheckButton::CheckButton(Content *inContent)
    : Widget(inContent), checked(false)
{
}

// CheckButton::Accept
void CheckButton::Accept(Visitor &visitor)
{
    visitor.VisitCheckButton(*this);
}

// CheckButton::GetState
int CheckButton::GetState() const
{
    if (checked) {
        if (!enabled)
            return STATE_CheckedDisabled;
        if (pressed)
            return STATE_CheckedPressed;
        if (hovered)
            return STATE_CheckedOver;
        return focused ? STATE_CheckedSelected : STATE_CheckedEnabled;
    }
    return Widget::GetState();
}

// CheckButton::SetChecked
void CheckButton::SetChecked(bool value)
{
    if (checked != value) {
        checked = value;
        content->OnStateChanged(*this);
    }
}

// CheckButton::Press
bool CheckButton::Press()
{
    if (enabled) {
        SetChecked(!checked);
        return Activate();
    }
    return false;
}

} // namespace magma
