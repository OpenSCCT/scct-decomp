// versus_property_item_order.h -- the property windows with the small overrides of their items
//
// A shorter form of versus_property_items.h, whose declarations and notes on names it follows. It is
// separate because recorded units are bound to that file, and it lacks the functions declared here:
// SortIndex, Collapse, GetStates and GetParentObject of the derived items, FPropertyItem's
// OnItemDoubleClick and the list box callbacks of WProperties. The slots are the ones of the
// retail vtables 0x10bf2298, 0x10bf2440, 0x10bf24e8, 0x10bf2590, 0x10c0e1c0, 0x10c0e2f0, 0x10c0dbf8.
#ifndef VERSUS_PROPERTY_ITEM_ORDER_H
#define VERSUS_PROPERTY_ITEM_ORDER_H

#include "versus_property_core.h"
#include "versus_property_classes.h"
#include "versus_build.h"
#include "unreal_types.h"

typedef unsigned __int64 QWORD;
typedef unsigned int UINT;
typedef long LONG;
typedef struct HWND__ *HWND;
typedef struct HDC__ *HDC;
typedef struct HBRUSH__ *HBRUSH;
typedef LONG (__stdcall *WNDPROC)(HWND, UINT, UINT, LONG);
struct tagCOPYDATASTRUCT;
typedef tagCOPYDATASTRUCT COPYDATASTRUCT;

struct FPoint {
    INT X, Y;
};

struct FRect {
    FPoint Min, Max;
};

class FArchive;
class FTreeItem;
class FNotifyHook;
class WControl;
class WDragInterceptor;
class WEdit;
class WTrackBar;
class WComboBox;
class WLabel;

class FCommandTarget {
public:
    virtual void Unused();
};
typedef void (FCommandTarget::*TDelegate)();

class FDelegate {
public:
    FCommandTarget *TargetObject;
    TDelegate TargetInvoke;
    virtual void operator()();
};

class WWindow : public FCommandTarget {
public:
    HWND hWnd;
    FName PersistentName;
    _WORD ControlId, NextControlId;
    BITFIELD Destroyed : 1;
    BITFIELD MdiChild : 1;
    WWindow *OwnerWindow;
    FNotifyHook *NotifyHook;
    void *Snoop;
    TArray<WControl *> Controls;
    INT unk_2c[3];
    INT unk_38;

    virtual ~WWindow();
    virtual void Show(UBOOL bShow);
    virtual void Serialize(FArchive &Ar);
    virtual const TCHAR *GetPackageName();
    virtual void DoDestroy();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual LONG WndProc(UINT Message, UINT wParam, LONG lParam);
    virtual LONG CallDefaultProc(UINT Message, UINT wParam, LONG lParam);
    virtual UBOOL VirtualSlot9(UINT Message, UINT wParam, LONG lParam);
    virtual FString GetText();
    virtual void SetText(const TCHAR *Text);
    virtual INT GetLength();
    virtual void VirtualSlot13(HWND Sender, COPYDATASTRUCT *Data);
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19(INT Command);
    virtual UBOOL VirtualSlot20(INT Command);
    virtual void VirtualSlot21(UBOOL bActive);
    virtual void VirtualSlot22(TCHAR Char);
    virtual void VirtualSlot23(TCHAR Key);
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27(UBOOL bShow);
    virtual void VirtualSlot28();
    virtual UBOOL VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45(DWORD Flags, FPoint Location);
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53(WDragInterceptor *Drag, UBOOL bSuccess);
    virtual UBOOL VirtualSlot54();
    virtual UBOOL VirtualSlot55();
    virtual void OnDestroy();
};

class WControl : public WWindow {
public:
    WNDPROC WindowDefWndProc;
};

// A list box. The names of its members are ours, after the messages they send.
class WListBox : public WControl {
public:
    FDelegate unk_40;
    FDelegate unk_4c;
    FDelegate unk_58;
    FDelegate unk_64;
    FDelegate unk_70;
    FDelegate unk_7c;
    UBOOL bMultiSelect;
};

// A list of tree items: each item's data is the item itself.
class WItemBox : public WListBox {
};

// Receives the input of the control it is attached to.
class FControlSnoop {
public:
    virtual void SnoopChar(WWindow *Window, INT Char);
    virtual void SnoopKeyDown(WWindow *Window, INT Key);
    virtual void SnoopLeftMouseDown(WWindow *Window, FPoint Location);
    virtual void SnoopRightMouseDown(WWindow *Window, FPoint Location);
};

// A window that lists tree items.
class WPropertiesBase : public WWindow, public FControlSnoop {
public:
    UBOOL ShowTreeLines;
    WItemBox List;
    FTreeItem *FocusItem;

    virtual void VirtualSlot21(UBOOL bActive);
    virtual void VirtualSlot33();
    virtual UBOOL VirtualSlot54();
    virtual void SnoopChar(WWindow *Window, INT Char);
    virtual void SnoopKeyDown(WWindow *Window, INT Key);
    virtual void SnoopLeftMouseDown(WWindow *Window, FPoint Location);
    virtual void SnoopRightMouseDown(WWindow *Window, FPoint Location);
    virtual void VirtualSlot57();
    virtual FTreeItem *GetRoot();
    virtual INT GetDividerWidth();
    virtual void ResizeList();
    virtual void SetItemFocus(UBOOL bFocus);
    virtual void ForceRefresh();
    virtual void BeginSplitterDrag();
    virtual void VirtualSlot64();
    virtual void SetValue(const TCHAR *Value);
    virtual void ExpandAll();
    virtual void OnDestroy();
};

// The window that shows a set of properties. Packed to 4: in WObjectProperties the item that
// follows starts at 0x104, although this class holds 64-bit members.
#pragma pack(push, 4)
class WProperties : public WPropertiesBase {
public:
    TArray<QWORD> Remembered;
    QWORD RememberedTop;
    QWORD RememberedCurrent;
    WDragInterceptor *DragInterceptor;
    INT DividerWidth;
    UBOOL unk_f8;
    UBOOL unk_fc;
    WWindow *unk_100;

    virtual void DoDestroy();
    virtual INT GetDividerWidth();
    virtual void ResizeList();
    virtual void ForceRefresh();
    virtual void BeginSplitterDrag();
    virtual void Show(UBOOL bShow);
    void OnSelectionChange();
    void OnDoubleClick();
};
#pragma pack(pop)

class FTreeItemBase : public FCommandTarget {
public:
    virtual void Draw(HDC DC);
    virtual INT GetHeight();
    virtual void SetSelected(UBOOL bSelected);
    virtual UBOOL IsProperty();
};

// One line of a property window, with its buttons and its children.
class FTreeItem : public FTreeItemBase, public FControlSnoop {
public:
    WPropertiesBase *OwnerProperties;
    FTreeItem *Parent;
    UBOOL Expandable;
    UBOOL Expanded;
    UBOOL Sorted;
    UBOOL Selected;
    INT ButtonWidth;
    TArray<WControl *> Buttons;
    TArray<FTreeItem *> Children;

    virtual void SnoopChar(WWindow *Window, INT Char);
    virtual void SnoopKeyDown(WWindow *Window, INT Key);

    virtual ~FTreeItem();
    virtual HBRUSH GetBackgroundBrush(UBOOL bSelected);
    virtual DWORD GetTextColor(UBOOL bSelected);
    virtual void Serialize(FArchive &Ar);
    virtual UBOOL SetCursor();
    virtual FRect GetRect();
    virtual void Redraw();
    virtual void OnItemSetFocus();
    virtual void OnItemKillFocus(UBOOL bAbort);
    virtual void AddButton(const TCHAR *Text, FDelegate Action);
    virtual void OnItemLeftMouseDown(FPoint Point);
    virtual void OnItemRightMouseDown(FPoint Point);
    virtual INT GetIndentPixels(UBOOL bText);
    virtual FRect GetExpanderRect();
    virtual UBOOL GetSelected();
    virtual void DrawTreeLines(HDC DC, FRect Rect, UBOOL bTop);
    virtual void Collapse();
    virtual void Expand();
    virtual void ToggleExpansion();
    virtual void OnItemDoubleClick();
    virtual BYTE *GetBase(BYTE *Base);
    virtual BYTE *GetContents(BYTE *Base);
    virtual BYTE *GetReadAddress(FTreeItem *Child, UBOOL bRequireSingle = 0);
    virtual void NotifyChange();
    virtual void SetProperty(FTreeItem *Child, const TCHAR *Value);
    virtual void GetStates(TArray<FName> &Names);
    virtual UBOOL AcceptFlags(DWORD Flags);
    virtual QWORD SortIndex();
    virtual FString GetCaption();
    virtual void OnItemHelp();
    virtual void SetFocusToItem();
    virtual void SetValue(const TCHAR *Value);
    virtual UObject *GetParentObject();

    void EmptyChildren();
};

// An item drawn as a raised bar above the items it heads.
class FHeaderItem : public FTreeItem {
public:
    virtual void Draw(HDC DC);
    virtual INT GetHeight();
    virtual void OnItemSetFocus();
    virtual void OnItemKillFocus(UBOOL bAbort);
};

// An item with a caption that stands for a structure.
class FPropertyItemBase : public FHeaderItem {
public:
    FString Caption;
    DWORD FlagMask;
    UClass *BaseClass;

    virtual void Serialize(FArchive &Ar);
    virtual QWORD SortIndex();
};

// The item that heads a set of objects.
class FObjectsItem : public FPropertyItemBase {
public:
    UBOOL ByCategory;
    UBOOL NotifyParent;
    TArray<UObject *> Objects;

    virtual void Serialize(FArchive &Ar);
    virtual void Expand();
    virtual BYTE *GetReadAddress(FTreeItem *Child, UBOOL bRequireSingle = 0);
    virtual void NotifyChange();
    virtual void SetProperty(FTreeItem *Child, const TCHAR *Value);
    virtual void GetStates(TArray<FName> &Names);
    virtual UBOOL AcceptFlags(DWORD Flags);
    virtual FString GetCaption();
    virtual UObject *GetParentObject();
    virtual void SetObjects(UObject **InObjects, INT Count);
};

// The item that heads the properties of one category.
class FCategoryItem : public FHeaderItem {
public:
    FName Category;
    UStruct *BaseClass;

    virtual void Serialize(FArchive &Ar);
    virtual void Collapse();
    virtual void Expand();
    virtual QWORD SortIndex();
    virtual FString GetCaption();
};

// The line of one property.
class FPropertyItem : public FTreeItem {
public:
    UProperty *Property;
    INT _Offset;
    INT ArrayIndex;
    WEdit *EditControl;
    WTrackBar *TrackControl;
    WComboBox *ComboControl;
    WLabel *HolderControl;
    UBOOL ComboChanged;
    UBOOL EditInline;
    UBOOL EditInlineUse;
    UBOOL EditInlineNotify;
    UBOOL EdFindable;
    UBOOL SingleSelect;
    FName Name;
    FString Equation;

    virtual void Draw(HDC DC);
    virtual void Serialize(FArchive &Ar);
    virtual UBOOL SetCursor();
    virtual void OnItemSetFocus();
    virtual void OnItemKillFocus(UBOOL bAbort);
    virtual void OnItemLeftMouseDown(FPoint Point);
    virtual void Collapse();
    virtual void Expand();
    virtual void OnItemDoubleClick();
    virtual BYTE *GetBase(BYTE *Base);
    virtual BYTE *GetContents(BYTE *Base);
    virtual QWORD SortIndex();
    virtual FString GetCaption();
    virtual void SetFocusToItem();
    virtual void SnoopChar(WWindow *Window, INT Char);
    virtual void Advance();
    virtual void ReceiveFromControl();
    virtual void SendToControl();

    void OnComboSelectionEndCancel();
};

// The line that offers to make a new object for an empty object property.
class FNewObjectItem : public FHeaderItem {
public:
    UObjectProperty *Property;
    WComboBox *ComboControl;
    WLabel *HolderControl;
    FString ClassName;

    virtual void Draw(HDC DC);
    virtual INT GetHeight();
    virtual void OnItemSetFocus();
    virtual void OnItemKillFocus(UBOOL bAbort);
    virtual QWORD SortIndex();
    virtual FString GetCaption();
};

// One line the configuration files register for the preferences window.
struct FPreferencesInfo {
    FString Caption;
    FString ParentCaption;
    FString Class;
    FName Category;
    UBOOL Immediate;
};

// The heading above the lines whose parent it is.
class FConfigItem : public FHeaderItem {
public:
    FPreferencesInfo Prefs;

    virtual void Collapse();
    virtual void Expand();
    virtual QWORD SortIndex();
    virtual FString GetCaption();
};

// The property window for objects.
class WObjectProperties : public WProperties {
public:
    FObjectsItem Root;

    virtual FTreeItem *GetRoot();
};

#endif // VERSUS_PROPERTY_ITEM_ORDER_H
