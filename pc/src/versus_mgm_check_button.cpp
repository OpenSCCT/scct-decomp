// versus_mgm_check_button.cpp -- the check button of the Magma library

#include "versus_mgm_heap.h"
#include "versus_mgm_contents.h"

// MgmCheckButton::MgmCheckButton
MgmCheckButton::MgmCheckButton(MgmContent *InContent)
    : MgmWidget(InContent), bChecked(false)
{
}

// MgmCheckButton::SetChecked
void MgmCheckButton::SetChecked(bool Value)
{
    if (bChecked != Value) {
        bChecked = Value;
        Content->OnStateChanged(*this, 0);
    }
}

// MgmCheckButton::Press
bool MgmCheckButton::Press()
{
    if (bEnabled) {
        SetChecked(!bChecked);
        return MgmWidget::Press();
    }
    return false;
}
