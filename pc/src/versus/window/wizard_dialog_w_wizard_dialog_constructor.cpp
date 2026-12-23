// Work item 0029 (LTCG retry): Versus RVA 0x65e0 / 0x66b0, launcher dialog code.
//
// The constructor and the destructor of WWizardDialog, the base of the dialog at
// 0x6a80/0x6b20. Both functions are link-time generated: the
// object was compiled /GL and its callers pass `this` on the stack.
//
// try_ltcg.py, /O2 /Gy /GX: the constructor (0x66b0) MATCHes. The destructor
// (0x65e0) is byte-identical after binding, but the tool flags the operand of
// `call [vtable+0x14]` (inlined MaybeDestroy -> DoDestroy) as a constant that
// differs, because it compares the vtable's contents (stub pointers) with retail.

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "../core/windows_gdi_types.h"
#include "delegate.h"
#include "../core/containers.h"
#include "../core/array_add_item.h"

typedef struct HWND__ *HWND;
typedef unsigned int UINT, WPARAM;
typedef long LONG, LPARAM, LRESULT;

inline void *operator new(unsigned int, void *Mem) { return Mem; }

template<class T> __declspec(noinline) TArray<T>::~TArray() { FArray::Remove(0, ArrayNum, sizeof(T)); }

#include "dialog.h"

inline WCoolButton::WCoolButton(WWindow *InOwner, INT InId, FDelegate InClicked,
    DWORD InFrameFlags)
    : WButton(InOwner, InId, InClicked), unk_94(0), FrameFlags(InFrameFlags)
{
}

// WWizardDialog::WWizardDialog
WWizardDialog::WWizardDialog()
    : WDialog(FName(NAME_WizardDialog), 0x68),
      BackButton(this, 3, FDelegate(this, (TDelegate)&WWizardDialog::OnBack)),
      NextButton(this, 1004, FDelegate(this, (TDelegate)&WWizardDialog::OnNext)),
      FinishButton(this, 1005, FDelegate(this, (TDelegate)&WWizardDialog::VirtualSlot64)),
      CancelButton(this, 2, FDelegate(this, (TDelegate)&WWizardDialog::OnCancel)),
      PageHolder(this, 1061), unk_2f8(0)
{
}

// WWizardDialog::~WWizardDialog
WWizardDialog::~WWizardDialog()
{
    MaybeDestroy();
}

// Out-of-line callees, defined here so the link gives them their LTCG conventions.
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

WCoolButton::~WCoolButton() { MaybeDestroy(); }
WLabel::~WLabel() { MaybeDestroy(); }

// Scaffolding for the link, not part of the unit.
void Driver_66b0(void *Mem) { new (Mem) WWizardDialog; }
void Driver_65e0(WWizardDialog *D) { D->WWizardDialog::~WWizardDialog(); }
