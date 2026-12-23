// versus_mgm_radio_button.cpp -- the radio button of the Magma library

#include "versus_mgm_heap.h"
#include "versus_mgm_contents.h"
#include <algorithm>

// MgmRadioButton::Press
bool MgmRadioButton::Press()
{
    if (bEnabled && !bChecked) {
        SetChecked(true);
        return MgmWidget::Press();
    }
    return false;
}

// MgmRadioButton::ClearGroup
void MgmRadioButton::ClearGroup(MgmRadioButtonVector &Visited)
{
    for (INT i = 0; i < 4; i++) {
        MgmRadioButton *Button = (MgmRadioButton *)Neighbors[i];
        if (Button && IsRadioButton(Button)
            && std::find(Visited.begin(), Visited.end(), Button) == Visited.end()) {
            Button->MgmCheckButton::SetChecked(false);
            Visited.push_back(Button);
            Button->ClearGroup(Visited);
        }
    }
}

// MgmRadioButton::SetChecked
void MgmRadioButton::SetChecked(bool Value)
{
    if (Value) {
        MgmRadioButtonVector Visited;
        Visited.push_back(this);
        ClearGroup(Visited);
    }
    MgmCheckButton::SetChecked(Value);
}
