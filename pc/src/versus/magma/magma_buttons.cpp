// magma_buttons.cpp -- the check button of the Magma library
#include "heap.h"
#include "contents.h"

// MgmCheckBoxContent::MgmCheckBoxContent
inline MgmCheckBoxContent::MgmCheckBoxContent()
{
}

// MgmRadioButtonContent::MgmRadioButtonContent
MgmRadioButtonContent::MgmRadioButtonContent()
{
}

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
        return Activate();
    }
    return false;
}
