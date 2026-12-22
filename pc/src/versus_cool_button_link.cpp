// versus_cool_button_link.cpp -- how a button begins, linked in as context
//
// The body follows the unit versus-vd-4ff0. Never a unit of its own; noinline stands for the
// callers this link does not have.
#include "versus_property_items.h"

// WCoolButton::WCoolButton
__declspec(noinline) WCoolButton::WCoolButton(WWindow *InOwner, INT InId, FDelegate InClicked,
    DWORD InFrameFlags)
    : WButton(InOwner, InId, InClicked), unk_94(0), FrameFlags(InFrameFlags)
{
}
