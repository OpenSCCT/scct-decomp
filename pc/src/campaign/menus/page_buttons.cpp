// page_buttons.cpp -- the two buttons that every page of the menus has
#include "page.h"

extern const magma::Id BackButton;  // B_Back
extern const magma::Id ExitButton;  // B_Exit

// CMenuPage::OnActivate: leaves the game or the page with the two buttons of a page; the class name is invented
bool CMenuPage::OnActivate(magma::Widget &Widget)
{
    bool bHandled = false;
    if (Widget.GetId() == ExitButton) {
        Manager->GetController()->VirtualSlot184(0x28, 0, 0);
        bHandled = true;
    } else if (Widget.GetId() == BackButton) {
        return OnEscape(Widget);
    }
    Manager->bKeyHandled = bHandled;
    return bHandled;
}
