// versus_window_properties.cpp -- the property windows and the items they show
#include "versus_window_properties.h"
#include "versus_core_config_cache.h"
#include "versus_core_names.h"
#include "versus_core_name_table.h"
#include "versus_window_globals.h"
#include "versus_memory_operators.h"

// WControl::WControl: registers the control with its owner, under the next free id when none is given.
__declspec(noinline) WControl::WControl(WWindow *InOwnerWindow, INT InId, WNDPROC InSuperProc)
    : WWindow(FName(NAME_None), InOwnerWindow), WindowDefWndProc(InSuperProc)
{
    ControlId = InId ? InId : InOwnerWindow->NextControlId++;
    OwnerWindow->Controls.AddItem(this);
}

// WItemBox::WItemBox
__declspec(noinline) WItemBox::WItemBox(WWindow *InOwner, INT InId) : WListBox(InOwner, InId) {}

// WPropertiesBase::WPropertiesBase: the list hands its input to the window first.
__declspec(noinline) WPropertiesBase::WPropertiesBase(FName InPersistentName,
    WWindow *InOwnerWindow)
    : WWindow(InPersistentName, InOwnerWindow), ShowTreeLines(1), List(this), FocusItem(0)
{
    List.Snoop = static_cast<FControlSnoop *>(this);
}

// FTreeItem::EmptyChildren
void FTreeItem::EmptyChildren()
{
    for (INT i = 0; i < Children.ArrayNum; i++)
        delete Children(i);
    Children.Empty();
}

// FTreeItem::~FTreeItem
FTreeItem::~FTreeItem()
{
    EmptyChildren();
}

inline FPreferencesInfo::FPreferencesInfo() : Category(NAME_None), Immediate(0) {}

inline FPreferencesInfo::FPreferencesInfo(const FPreferencesInfo &Other)
    : Caption(Other.Caption), ParentCaption(Other.ParentCaption), Class(Other.Class),
      Category(Other.Category), Immediate(Other.Immediate)
{
}

// FPreferencesInfo::~FPreferencesInfo
FPreferencesInfo::~FPreferencesInfo()
{
}

// WProperties::WProperties: reads where the divider was left and joins the list of such windows.
WProperties::WProperties(FName InPersistentName, WWindow *InOwnerWindow)
    : WPropertiesBase(InPersistentName, InOwnerWindow), DragInterceptor(0), DividerWidth(128), unk_fc(0),
      unk_100(0)
{
    if (PersistentName.Index)
        GConfig->GetInt(L"WindowPositions", 0,
            *(FString(FName::Names(PersistentName.Index)->Name) + L".Split"), DividerWidth, 0);
    PropertyWindows.AddItem(this);
    List.DoubleClickDelegate = FDelegate(this, (TDelegate)&WProperties::OnDoubleClick);
    List.SelectionChangeDelegate = FDelegate(this, (TDelegate)&WProperties::OnSelectionChange);
    unk_f8 = 1;
}

// FPropertyItemBase::FPropertyItemBase
FPropertyItemBase::FPropertyItemBase(WPropertiesBase *InOwnerProperties, FTreeItem *InParent,
    const TCHAR *InCaption, DWORD InFlagMask)
    : FHeaderItem(InOwnerProperties, InParent), Caption(InCaption), FlagMask(InFlagMask),
      BaseClass(0)
{
}

// FObjectsItem::FObjectsItem
FObjectsItem::FObjectsItem(WPropertiesBase *InOwnerProperties, FTreeItem *InParent,
    const TCHAR *InCaption, DWORD InFlagMask, UBOOL InByCategory, UBOOL InNotifyParent)
    : FPropertyItemBase(InOwnerProperties, InParent, InCaption, InFlagMask),
      ByCategory(InByCategory), NotifyParent(InNotifyParent)
{
}

// FConfigItem::FConfigItem
FConfigItem::FConfigItem(const FPreferencesInfo &InPrefs, WPropertiesBase *InOwnerProperties,
    FTreeItem *InParent)
    : FHeaderItem(InOwnerProperties, InParent), Prefs(InPrefs)
{
}

// WObjectProperties::WObjectProperties
WObjectProperties::WObjectProperties(FName InPersistentName, DWORD InFlagMask,
    const TCHAR *InCaption, WWindow *InOwnerWindow, UBOOL InByCategory)
    : WProperties(InPersistentName, InOwnerWindow),
      Root(this, 0, InCaption, InFlagMask, InByCategory, 0)
{
}

// WConfigProperties::WConfigProperties
WConfigProperties::WConfigProperties(FName InPersistentName, const TCHAR *InTitle)
    : WProperties(InPersistentName, 0), Root(FPreferencesInfo(), this, 0)
{
    Root.Prefs.Caption = InTitle;
}

// Scaffolding for the link, not part of the unit.
inline void *operator new(unsigned int, void *Mem) { return Mem; }
void Driver_6080(void **Mem, FName *Names, UStruct **Classes, const TCHAR **Text, WWindow *Owner,
    UBOOL Flag)
{
    new (Mem[0]) WObjectProperties(Names[0], (DWORD)Classes[0], Text[0], Owner, Flag);
    new (Mem[1]) WObjectProperties(Names[1], (DWORD)Classes[1], Text[1], Owner, 1);
    new (Mem[2]) WConfigProperties(Names[2], Text[2]);
    new (Mem[3]) WConfigProperties(Names[3], Text[3]);
}
void Driver_5f20(void **Mem, WPropertiesBase *Owner, FTreeItem *Parent, const TCHAR **Text,
    UStruct **Classes, UBOOL *Flags)
{
    new (Mem[0]) FObjectsItem(Owner, Parent, Text[0], (DWORD)Classes[0], Flags[0], Flags[1]);
    new (Mem[1]) FObjectsItem(Owner, Parent, Text[1], (DWORD)Classes[1], Flags[2], Flags[3]);
    new (Mem[2]) FObjectsItem(Owner, 0, Text[1], (DWORD)Classes[1], Flags[2], Flags[3]);
}
void Driver_5ed0(FPropertyItemBase *A, FPropertyItemBase *B)
{
    A->FPropertyItemBase::~FPropertyItemBase();
    B->FPropertyItemBase::~FPropertyItemBase();
}
void Driver_5a30(void **Mem, FName *Names, WWindow *Owner)
{
    new (Mem[0]) WPropertiesBase(Names[0], Owner);
    new (Mem[1]) WPropertiesBase(Names[1], Owner);
}
void Driver_5b50(FTreeItem *A, FTreeItem *B)
{
    A->FTreeItem::~FTreeItem();
    B->EmptyChildren();
}
void Driver_6200(FPreferencesInfo *A, FPreferencesInfo *B, FConfigItem *C)
{
    A->~FPreferencesInfo();
    B->~FPreferencesInfo();
    C->FConfigItem::~FConfigItem();
}
