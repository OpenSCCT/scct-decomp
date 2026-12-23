// versus_window_crash_box.cpp -- constructor and destructor of the critical error dialog
#include "versus_window_controls.h"
#include "versus_memory_operators.h"

// WControl::WControl: registers the control with its owner, under the next free id when none is given.
__declspec(noinline) WControl::WControl(WWindow *InOwnerWindow, INT InId, WNDPROC InSuperProc)
    : WWindow(FName(NAME_None), InOwnerWindow), WindowDefWndProc(InSuperProc)
{
    ControlId = InId ? InId : InOwnerWindow->NextControlId++;
    OwnerWindow->Controls.AddItem(this);
}

WButton::WButton(WWindow *InOwner, INT InId, FDelegate InClicked, WNDPROC InSuperProc)
    : WControl(InOwner, InId, InSuperProc ? InSuperProc : SuperProc), ClickDelegate(InClicked),
      bDown(0)
{}

inline WCoolButton::WCoolButton(WWindow *InOwner, INT InId, FDelegate InClicked, DWORD InFrameFlags)
    : WButton(InOwner, InId, InClicked), unk_94(0), FrameFlags(InFrameFlags)
{}

WCoolButton::~WCoolButton() { MaybeDestroy(); }
WEdit::~WEdit() { MaybeDestroy(); }

// WCrashBoxDialog::WCrashBoxDialog
WCrashBoxDialog::WCrashBoxDialog(const TCHAR *InCaption, const TCHAR *InMessage)
    : WDialog(FName(NAME_CrashBox), 0x97), Display(this, 1000),
      CopyButton(this, 1, FDelegate(this, (TDelegate)&WCrashBoxDialog::OnCopy)),
      OkButton(this, 2, FDelegate(this, (TDelegate)&WCrashBoxDialog::EndDialogTrue)),
      CancelButton(this, 3, FDelegate(this, (TDelegate)&WCrashBoxDialog::EndDialogFalse)),
      Caption(InCaption), Message(InMessage)
{
}

// WCrashBoxDialog::~WCrashBoxDialog
WCrashBoxDialog::~WCrashBoxDialog()
{
    MaybeDestroy();
}

// Scaffolding for the link, not part of the unit.
inline void *operator new(unsigned int, void *Mem) { return Mem; }
void Driver_5690(void **Mem, const TCHAR *A, const TCHAR *B)
{
    new (Mem[0]) WCrashBoxDialog(A, B);
    new (Mem[1]) WCrashBoxDialog(B, A);
}
void Driver_55d0(WCrashBoxDialog *A, WCrashBoxDialog *B)
{
    A->WCrashBoxDialog::~WCrashBoxDialog();
    B->WCrashBoxDialog::~WCrashBoxDialog();
}
