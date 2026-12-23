// Work item 0032 (LTCG retry): Versus RVA 0x7130 (destructor), 0x71d0
// (constructor) and 0x7300 (button handler) of the dialog class
// with vtable 0x10c0ec08. Its third button opens the UE2 versions page
// (0x7370, written in item_0032). All three units were link-time optimised.
// Status: 0x71d0 and 0x7300 MATCH with try_ltcg.py (/O2 /Gy /GX). 0x7130 links
// to bytes identical with retail, but the tool flags the devirtualised
// `call [vtable+0x14]` (MaybeDestroy) because it compares the contents
// of our vtable slot with retail's, so it never prints MATCH.
#include "versus_build.h"
#include "versus_malloc.h"
#include "versus_core_names.h"

inline void *operator new(unsigned int Size, const TCHAR *Tag) { return GMalloc->Malloc(Size, Tag); }
inline void operator delete(void *Ptr, const TCHAR *Tag) { GMalloc->Free(Ptr); }

class FArray
{
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;
    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    INT Add(INT Count, INT ElementSize);
};

template <class T> class TArray : public FArray
{
public:
    INT AddItem(const T &Item)
    {
        INT Index = Add(1, sizeof(T));
        ((T *)Data)[Index] = Item;
        return Index;
    }
};

class FString
{
public:
    TCHAR *Data;
    INT ArrayNum;
    INT ArrayMax;
    FString() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FString();                                                  // RVA 0x48b0
};

#include "versus_window_dialogs.h"

inline WCoolButton::WCoolButton(WWindow *InOwner, INT InId, FDelegate InClicked,
    DWORD InFrameFlags)
    : WButton(InOwner, InId, InClicked), unk_94(0), FrameFlags(InFrameFlags)
{
}

// The constructor at 0x4cd0 and the button's at 0x4ed0.
inline WControl::WControl(WWindow *InOwnerWindow, INT InId, WNDPROC InSuperProc)
    : WWindow(FName(NAME_None), InOwnerWindow), WindowDefWndProc(InSuperProc)
{
    ControlId = InId ? InId : InOwnerWindow->NextControlId++;
    OwnerWindow->Controls.AddItem(this);
}

inline WButton::WButton(WWindow *InOwner, INT InId, FDelegate InClicked, WNDPROC InSuperProc)
    : WControl(InOwner, InId, InSuperProc ? InSuperProc : SuperProc), ClickDelegate(InClicked),
      bDown(0)
{
}

inline WCoolButton::~WCoolButton()
{
    MaybeDestroy();
}

// The page at 0x6530 and 0x64d0. Retail keeps this constructor out of line (it is shared by many
// dialogs that are not in this file); noinline stands in for those other callers.
__declspec(noinline) WWizardPage::WWizardPage(const TCHAR *InText, INT InControlId,
    WWindow *InOwner)
    : WDialog(FName(InText, FNAME_Add), InControlId, InOwner), Owner(InOwner)
{
}

WWizardPage::~WWizardPage()
{
    MaybeDestroy();
}

// WConfigPageSafeOptions (item_0031). Only the calls of its constructor matter here.
WConfigPageSafeOptions::WConfigPageSafeOptions(WWizardDialog *InWizard)
    : WWizardPage(L"ConfigPageSafeOptions", 0x7e5, InWizard), Wizard(InWizard),
      NoSoundButton(this, 0x454), DefaultResButton(this, 0x457), ResetConfigButton(this, 0x458),
      NoProcessorButton(this, 0x459), NoJoyButton(this, 0x45a)
{
}

WConfigPageSafeOptions::~WConfigPageSafeOptions()
{
    MaybeDestroy();
}

// RVA 0x71d0
WConfigPageSafeMode::WConfigPageSafeMode(WWizardDialog *InWizard)
    : WWizardPage(L"ConfigPageSafeMode", 0x7e4, InWizard), Wizard(InWizard),
      RunButton(this, 0x454, FDelegate(this, (TDelegate)&WConfigPageSafeMode::OnRunButton)),
      SafeOptionsButton(this, 0x455,
          FDelegate(this, (TDelegate)&WConfigPageSafeMode::OnSafeOptionsButton)),
      WebButton(this, 0x422, FDelegate(this, (TDelegate)&WConfigPageSafeMode::OnWebButton))
{
}

// RVA 0x7130
WConfigPageSafeMode::~WConfigPageSafeMode()
{
    MaybeDestroy();
}

// RVA 0x7300
void WConfigPageSafeMode::OnSafeOptionsButton()
{
    Wizard->Advance(new(L"new") WConfigPageSafeOptions(Wizard));
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
inline void *operator new(unsigned int, void *Memory) { return Memory; }
void Driver_7130(WConfigPageSafeMode *Object)
{
    Object->WConfigPageSafeMode::~WConfigPageSafeMode();
}
WConfigPageSafeMode *Driver_71d0(void *Memory, WWizardDialog *Owner)
{
    Escape(&WButton::SuperProc);
    Escape(&GMalloc);
    return new (Memory) WConfigPageSafeMode(Owner);
}
void Driver_7300(WConfigPageSafeMode *Object)
{
    Escape(&GMalloc);
    Object->OnSafeOptionsButton();
}
