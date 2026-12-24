// control_classes.cpp -- the ends and the names of the window classes that the program itself brings along
#include "window.h"
#include "window_resources.h"

// WControl::~WControl: the owner forgets the control.
WControl::~WControl()
{
    if (OwnerWindow)
        OwnerWindow->Controls.RemoveItem(this);
}

// The class names are texts of the executable, the names of the functions those of Versus.
WINDOW_FUNCTIONS(WLabel)

WINDOW_FUNCTIONS(WButton)

// WButton::WButton
WButton::WButton(WWindow *InOwner, INT InId, FDelegate InClicked, WNDPROC InSuperProc)
    : WControl(InOwner, InId, InSuperProc ? InSuperProc : SuperProc), ClickDelegate(InClicked), bDown(0)
{
}

WINDOW_FUNCTIONS(WCoolButton)

WINDOW_FUNCTIONS(WEdit)

WINDOW_FUNCTIONS(WListBox)

WINDOW_FUNCTIONS(WItemBox)

WINDOW_FUNCTIONS(WDragInterceptor)

WINDOW_FUNCTIONS(WComboBox)

WINDOW_FUNCTIONS(WTrackBar)
