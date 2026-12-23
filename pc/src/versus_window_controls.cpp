// versus_window_controls.cpp -- constructors and destructors of the plain controls
//
// Each class is named by its GetWindowClassName function, which slot 6 of its vtable holds. Every
// destructor closes the window once and leaves the rest to WControl.
#include "versus_window_objects.h"
#include "versus_window_terminals.h"
#include "versus_memory_operators.h"

// WControl::WControl
WControl::WControl(WWindow *InOwnerWindow, INT InId, WNDPROC InSuperProc)
    : WWindow(FName(NAME_None), InOwnerWindow), WindowDefWndProc(InSuperProc)
{
    ControlId = InId ? InId : InOwnerWindow->NextControlId++;
    OwnerWindow->Controls.AddItem(this);
}

// WControl::~WControl: the owner forgets its control.
WControl::~WControl()
{
    if (OwnerWindow)
        OwnerWindow->Controls.RemoveItem(this);
}

// WLabel::~WLabel
WLabel::~WLabel()
{
    MaybeDestroy();
}

// WButton::WButton
WButton::WButton(WWindow *InOwner, INT InId, FDelegate InClicked, WNDPROC InSuperProc)
    : WControl(InOwner, InId, InSuperProc ? InSuperProc : SuperProc), ClickDelegate(InClicked),
      bDown(0)
{
}

// WButton::~WButton
WButton::~WButton()
{
    MaybeDestroy();
}

// WCoolButton::WCoolButton
WCoolButton::WCoolButton(WWindow *InOwner, INT InId, FDelegate InClicked, DWORD InFrameFlags)
    : WButton(InOwner, InId, InClicked), unk_94(0), FrameFlags(InFrameFlags)
{
}

// WCoolButton::~WCoolButton
WCoolButton::~WCoolButton()
{
    MaybeDestroy();
}

// WEdit::~WEdit
WEdit::~WEdit()
{
    MaybeDestroy();
}

// WComboBox::~WComboBox
WComboBox::~WComboBox()
{
    MaybeDestroy();
}

// WTrackBar::~WTrackBar
WTrackBar::~WTrackBar()
{
    MaybeDestroy();
}

// WListBox::~WListBox
WListBox::~WListBox()
{
    MaybeDestroy();
}

// WEditTerminal::~WEditTerminal
WEditTerminal::~WEditTerminal()
{
    MaybeDestroy();
}

// WItemBox::WItemBox
WItemBox::WItemBox(WWindow *InOwner, INT InId) : WListBox(InOwner, InId)
{
}

// WItemBox::~WItemBox
WItemBox::~WItemBox()
{
    MaybeDestroy();
}

// Scaffolding for the link, not part of the units.
inline void *operator new(unsigned int, void *Memory) { return Memory; }
void Driver_ControlDestroy(WLabel *Label, WButton *Button, WCoolButton *CoolButton, WEdit *Edit,
    WComboBox *ComboBox, WTrackBar *TrackBar, WEditTerminal *Terminal, WListBox *List,
    WItemBox *Items, WControl *Control)
{
    Label->WLabel::~WLabel();
    Button->WButton::~WButton();
    CoolButton->WCoolButton::~WCoolButton();
    Edit->WEdit::~WEdit();
    ComboBox->WComboBox::~WComboBox();
    TrackBar->WTrackBar::~WTrackBar();
    Terminal->WEditTerminal::~WEditTerminal();
    List->WListBox::~WListBox();
    Items->WItemBox::~WItemBox();
    Control->WControl::~WControl();
}
void Driver_ButtonCreate(BYTE *Memory, WWindow *Owner, WNDPROC Proc, INT Id, FDelegate A,
    FDelegate B, DWORD Flags)
{
    new (Memory + 0x44) WButton(Owner, 0x454, A, Proc);
    new (Memory + 0xe0) WButton(Owner, Id, B, Proc);
    new (Memory + 0x17c) WCoolButton(Owner, Id, A, Flags);
    new (Memory + 0x218) WCoolButton(Owner, 3, B, Flags);
    new (Memory + 0x2b4) WCoolButton(Owner, Id, B, 5);
    new (Memory + 0x350) WCoolButton(Owner, 4, A, 5);
}
void Driver_ItemBoxCreate(WItemBox *Memory, WWindow **Owner, INT *Id)
{
    new (Memory) WItemBox(Owner[0], Id[0]);
    new (Memory + 1) WItemBox(Owner[1], Id[1]);
    new (Memory + 2) WItemBox(Owner[2], Id[2]);
    new (Memory + 3) WItemBox(Owner[3], Id[3]);
}
