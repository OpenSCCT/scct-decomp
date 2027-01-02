// property_making_views.h -- the property windows and their lines for the constructors of the launcher
//
// Retail expands the constructors of the list and of the base lines but calls those of WListBox and FTreeItem. A file
// that sees the whole classes does it the other way round. So the classes stand here once more, with declarations in
// the places of the two called constructors.
#ifndef CAMPAIGN_WINDOW_PROPERTY_MAKING_VIEWS_H
#define CAMPAIGN_WINDOW_PROPERTY_MAKING_VIEWS_H

#include "../../unreal_types.h"

typedef struct HWND__ *HWND;
typedef long (__stdcall *WNDPROC)(HWND, unsigned int, unsigned int, long);

class UClass;
class UObject;
class WWindow;
class WPropertiesBase;

// VIEW: part of FName, to be joined with object/name.h
struct FName {
    INT Index;

    FName(INT Name) : Index(Name) {}
};

// VIEW: part of TArray, to be joined with core/containers.h
template<class T> class TArray {
public:
    TArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~TArray();

    void *Data;                 // 0x00
    INT ArrayNum;               // 0x04
    INT ArrayMax;               // 0x08
};

// VIEW: part of FString, to be joined with core/containers.h
class FString {
public:
    FString(const TCHAR *In);   // 0xba00
    ~FString();                 // 0xba70
    FString &operator=(const TCHAR *Other);     // 0x7a00

    void *Data;                 // 0x00
    INT ArrayNum;               // 0x04
    INT ArrayMax;               // 0x08
};

// VIEW: FCommandTarget, to be joined with delegate.h
class FCommandTarget {
public:
    virtual void Unused();
};

// VIEW: part of FControlSnoop, to be joined with window.h
class FControlSnoop {
public:
    virtual void SnoopChar(WWindow *Window, INT Char);
};

// VIEW: part of WWindow, to be joined with window.h
class WWindow : public FCommandTarget {
public:
    WWindow(FName InPersistentName, WWindow *InOwnerWindow)
        : hWnd(0), PersistentName(InPersistentName), ControlId(0), NextControlId(0x2000), Destroyed(0), MdiChild(0),
          OwnerWindow(InOwnerWindow), NotifyHook(0), Snoop(0)
    {
    }
    virtual ~WWindow();                 // 0xeb80

    HWND hWnd;                          // 0x04
    FName PersistentName;               // 0x08
    _WORD ControlId;                    // 0x0c
    _WORD NextControlId;                // 0x0e
    BITFIELD Destroyed : 1;             // 0x10
    BITFIELD MdiChild : 1;
    WWindow *OwnerWindow;               // 0x14
    void *NotifyHook;                   // 0x18
    FControlSnoop *Snoop;               // 0x1c
    TArray<WWindow *> Controls;         // 0x20
    INT unk_2c[3];                      // 0x2c
};

// VIEW: part of WListBox, to be joined with window.h
class WListBox : public WWindow {
public:
    WListBox(WWindow *InOwner, INT InId = 0, WNDPROC InSuperProc = 0);      // 0x12b00
    virtual ~WListBox();                                                    // 0x12a70

    INT unk_38[20];                     // 0x38
};

// VIEW: part of WItemBox, to be joined with window.h
class WItemBox : public WListBox {
public:
    WItemBox(WWindow *InOwner, INT InId = 0) : WListBox(InOwner, InId) {}
    virtual ~WItemBox();
};

// VIEW: part of WPropertiesBase, to be joined with window.h
class WPropertiesBase : public WWindow, public FControlSnoop {
public:
    WPropertiesBase(FName InPersistentName, WWindow *InOwnerWindow);        // 0x15b70

    UBOOL ShowTreeLines;                // 0x3c
    WItemBox List;                      // 0x40
    void *FocusItem;                    // 0xc8
};

// VIEW: part of WProperties, to be joined with window.h
class WProperties : public WPropertiesBase {
public:
    WProperties(FName InPersistentName, WWindow *InOwnerWindow);            // 0x15970
    virtual ~WProperties();                                                 // 0x15650

    INT unk_cc[10];                     // 0xcc
};

// VIEW: part of FTreeItemBase, to be joined with tree_item.h
class FTreeItemBase : public FCommandTarget {
};

// VIEW: part of FTreeItem, to be joined with tree_item.h
class FTreeItem : public FTreeItemBase, public FControlSnoop {
public:
    FTreeItem(WPropertiesBase *InOwnerProperties, FTreeItem *InParent, UBOOL InExpandable = 0);     // 0x18ea0
    virtual ~FTreeItem();                                                                           // 0x19210

    INT unk_8[14];                      // 0x08
};

// VIEW: part of FHeaderItem, to be joined with tree_item.h
class FHeaderItem : public FTreeItem {
public:
    FHeaderItem(WPropertiesBase *InOwnerProperties, FTreeItem *InParent, UBOOL InExpandable = 1)
        : FTreeItem(InOwnerProperties, InParent, InExpandable)
    {
    }
    virtual ~FHeaderItem();
};

// VIEW: part of FPropertyItemBase, to be joined with tree_item.h
class FPropertyItemBase : public FHeaderItem {
public:
    // FAKEMATCH: an inline constructor without force
    __forceinline FPropertyItemBase(WPropertiesBase *InOwnerProperties, FTreeItem *InParent, DWORD InFlagMask,
                                    const TCHAR *InCaption)
        : FHeaderItem(InOwnerProperties, InParent), Caption(InCaption), FlagMask(InFlagMask), BaseClass(0)
    {
    }
    virtual ~FPropertyItemBase();

    FString Caption;                    // 0x40
    DWORD FlagMask;                     // 0x4c
    UClass *BaseClass;                  // 0x50
};

// VIEW: part of FObjectsItem, to be joined with tree_item.h
class FObjectsItem : public FPropertyItemBase {
public:
    FObjectsItem(WPropertiesBase *InOwnerProperties, FTreeItem *InParent, DWORD InFlagMask, const TCHAR *InCaption,
                 UBOOL InByCategory, UBOOL InNotifyParent);                 // 0x16520
    virtual ~FObjectsItem();

    UBOOL ByCategory;                   // 0x54
    UBOOL NotifyParent;                 // 0x58
    TArray<UObject *> Objects;          // 0x5c
};

#endif // CAMPAIGN_WINDOW_PROPERTY_MAKING_VIEWS_H
