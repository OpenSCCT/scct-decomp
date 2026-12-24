// radio_button.cpp -- a check button that turns off the others of its group
#include "children.h"
#include <algorithm>

namespace magma {

// RadioButton::RadioButton
RadioButton::RadioButton(Content *inContent)
    : CheckButton(inContent)
{
}

// RadioButton::Accept
void RadioButton::Accept(Visitor &visitor)
{
    visitor.VisitRadioButton(*this);
}

// RadioButton::Press
bool RadioButton::Press()
{
    if (enabled && !checked) {
        SetChecked(true);
        return Activate();
    }
    return false;
}

// RadioButton::ClearGroup turns off every radio button that the links lead to.
void RadioButton::ClearGroup(RadioButtonVector &visited)
{
    for (int i = 0; i < DIRECTION_Count; ++i) {
        RadioButton *button = static_cast<RadioButton *>(neighbors[i]);
        if (button && IsRadioButton(button)
            && std::find(visited.begin(), visited.end(), button) == visited.end()) {
            button->CheckButton::SetChecked(false);
            visited.push_back(button);
            button->ClearGroup(visited);
        }
    }
}

// RadioButton::SetChecked
void RadioButton::SetChecked(bool value)
{
    if (value) {
        RadioButtonVector visited;
        visited.push_back(this);
        ClearGroup(visited);
    }
    CheckButton::SetChecked(value);
}

} // namespace magma
