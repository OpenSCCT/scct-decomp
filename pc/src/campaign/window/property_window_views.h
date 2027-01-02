// property_window_views.h -- the property windows and their lines for the destructors of the launcher
//
// Retail expands the destructors of the list and of the lines inside those of the windows, but calls
// WWindow::MaybeDestroy (0x7280) for the list. A file that sees the whole classes does it the other way round. So the
// classes stand here once more, with the virtual functions up to DoDestroy.
#ifndef CAMPAIGN_WINDOW_PROPERTY_WINDOW_VIEWS_H
#define CAMPAIGN_WINDOW_PROPERTY_WINDOW_VIEWS_H

#include "../../unreal_types.h"

class FArchive;
class UObject;

// VIEW: part of TArray, to be joined with core/containers.h
template<class T> class TArray {
public:
    ~TArray();

    void *Data;                 // 0x00
    INT ArrayNum;               // 0x04
    INT ArrayMax;               // 0x08
};

// VIEW: part of FString, to be joined with core/containers.h
class FString {
public:
    ~FString();                 // 0xba70

    void *Data;                 // 0x00
    INT ArrayNum;               // 0x04
    INT ArrayMax;               // 0x08
};

// VIEW: FCommandTarget, to be joined with delegate.h
class FCommandTarget {
public:
    virtual void unk_slot0();
};

// VIEW: FControlSnoop, to be joined with window.h
class FControlSnoop {
public:
    virtual void SnoopChar(class WWindow *Window, INT Char);
};

// VIEW: part of WWindow, to be joined with window.h
class WWindow : public FCommandTarget {
public:
    virtual ~WWindow();                                         // 0xeb80
    virtual void Show(UBOOL bShow);
    virtual void Serialize(FArchive &Ar);
    virtual const TCHAR *GetPackageName();
    virtual void DoDestroy();
    void MaybeDestroy();                                        // 0x7280

    void *hWnd;                         // 0x04
    INT PersistentName;                 // 0x08
    _WORD ControlId;                    // 0x0c
    _WORD NextControlId;                // 0x0e
    BITFIELD Destroyed : 1;             // 0x10
    BITFIELD MdiChild : 1;
    INT unk_14[9];                      // 0x14

    // FAKEMATCH: MaybeDestroy, which retail expands in the destructors of the windows and calls for the list
    void DestroyOnce()
    {
        if (!Destroyed) {
            Destroyed = 1;
            DoDestroy();
        }
    }
};

// VIEW: part of WListBox, to be joined with window.h
class WListBox : public WWindow {
public:
    virtual ~WListBox();                                        // 0x12a70

    INT unk_38[20];                     // 0x38
};

// VIEW: part of WItemBox, to be joined with window.h
class WItemBox : public WListBox {
public:
    // FAKEMATCH: an inline destructor without force
    __forceinline ~WItemBox() { MaybeDestroy(); }
};

// VIEW: part of WPropertiesBase, to be joined with window.h
// FAKEMATCH: novtable and the forced destructor stand for the destructor that the compiler makes by itself.
class __declspec(novtable) WPropertiesBase : public WWindow, public FControlSnoop {
public:
    __forceinline ~WPropertiesBase() {}

    UBOOL ShowTreeLines;                // 0x3c
    WItemBox List;                      // 0x40
    void *FocusItem;                    // 0xc8
};

// VIEW: part of WProperties, to be joined with window.h
class WProperties : public WPropertiesBase {
public:
    virtual ~WProperties();                                     // 0x15650

    TArray<unsigned __int64> Remembered;    // 0xcc
    INT unk_d8[7];                          // 0xd8
};

// VIEW: part of FTreeItem, to be joined with tree_item.h
class FTreeItem : public FCommandTarget, public FControlSnoop {
public:
    virtual ~FTreeItem();                                       // 0x19210

    INT unk_8[14];                      // 0x08
};

// VIEW: FHeaderItem, to be joined with tree_item.h
// FAKEMATCH: novtable and the forced destructors here and below stand for the destructors that the compiler makes by
// itself.
class __declspec(novtable) FHeaderItem : public FTreeItem {
public:
    __forceinline ~FHeaderItem() {}
};

// VIEW: part of FPropertyItemBase, to be joined with tree_item.h
class __declspec(novtable) FPropertyItemBase : public FHeaderItem {
public:
    __forceinline ~FPropertyItemBase() {}

    FString Caption;                    // 0x40
    DWORD FlagMask;                     // 0x4c
    void *BaseClass;                    // 0x50
};

// VIEW: part of FObjectsItem, to be joined with tree_item.h
class __declspec(novtable) FObjectsItem : public FPropertyItemBase {
public:
    __forceinline ~FObjectsItem() {}

    UBOOL ByCategory;                   // 0x54
    UBOOL NotifyParent;                 // 0x58
    TArray<UObject *> Objects;          // 0x5c
};

// VIEW: part of FObjectConfigItem, to be joined with tree_item.h
class __declspec(novtable) FObjectConfigItem : public FPropertyItemBase {
public:
    virtual ~FObjectConfigItem();                               // 0x1d430

    FString ClassName;                  // 0x54
};

// VIEW: part of WObjectProperties, to be joined with property_window.h
class WObjectProperties : public WProperties {
public:
    virtual ~WObjectProperties();                               // 0x1b180

    FObjectsItem Root;                  // 0xf4
};

#endif // CAMPAIGN_WINDOW_PROPERTY_WINDOW_VIEWS_H
