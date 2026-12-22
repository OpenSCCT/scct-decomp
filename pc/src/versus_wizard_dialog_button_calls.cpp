// versus_wizard_dialog_button_calls.cpp -- the calls that the buttons of two dialogs make
//
// A pointer to a virtual member function is the address of a small function that jumps through the
// object's vtable. The compiler writes one for each slot whose address is taken.
#include "versus_wizard_dialog.h"

// Scaffolding, not part of the units: the delegates that the constructor at 0x66b0 gives the four
// buttons of the wizard.
void BindWizardButtons(WWizardDialog *Dialog, FDelegate *Clicked)
{
    Clicked[0].TargetInvoke = (TDelegate)&WWizardDialog::OnBack;
    Clicked[1].TargetInvoke = (TDelegate)&WWizardDialog::OnNext;
    Clicked[2].TargetInvoke = (TDelegate)&WWizardDialog::VirtualSlot64;
    Clicked[3].TargetInvoke = (TDelegate)&WWizardDialog::OnCancel;
}

// Scaffolding, not part of the units: the delegate of a button of the crash dialog, 0x5690.
void BindCloseButton(FDelegate *Clicked)
{
    Clicked->TargetInvoke = (TDelegate)&WWindow::VirtualSlot25;
}
