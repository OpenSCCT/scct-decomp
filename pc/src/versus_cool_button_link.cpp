// versus_cool_button_link.cpp -- how the buttons begin, linked in as context
//
// The bodies follow the units versus-vd-4cd0, versus-vd-4ed0 and versus-vd-4ff0. Never units of
// their own here; noinline stands for the callers this link does not have.
#include "versus_property_items.h"

// WControl::WControl
__declspec(noinline) WControl::WControl(WWindow *InOwnerWindow, INT InId, WNDPROC InSuperProc)
    : WWindow(FName(NAME_None), InOwnerWindow), WindowDefWndProc(InSuperProc)
{
    ControlId = InId ? InId : InOwnerWindow->NextControlId++;
    OwnerWindow->Controls.AddItem(this);
}

// WButton::WButton
__declspec(noinline) WButton::WButton(WWindow *InOwner, INT InId, FDelegate InClicked,
    WNDPROC InSuperProc)
    : WControl(InOwner, InId, InSuperProc ? InSuperProc : SuperProc), ClickDelegate(InClicked),
      bDown(0)
{
}

// WCoolButton::WCoolButton
__declspec(noinline) WCoolButton::WCoolButton(WWindow *InOwner, INT InId, FDelegate InClicked,
    DWORD InFrameFlags)
    : WButton(InOwner, InId, InClicked), unk_94(0), FrameFlags(InFrameFlags)
{
}
