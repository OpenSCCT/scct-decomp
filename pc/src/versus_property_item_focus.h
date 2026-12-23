// versus_property_item_focus.h -- the property windows as FPropertyItem::OnItemSetFocus uses them
//
// A shorter form of versus_property_items.h and versus_property_classes.h, whose declarations and
// notes on names it follows. It is separate because recorded units are bound to those files, and
// this function needs what they lack: the constructors of the edit box and the track bar, a list
// box that is sorted on request, and UObject::IsA with its test for a null class, which decides
// where the link expands it.
#ifndef VERSUS_PROPERTY_ITEM_FOCUS_H
#define VERSUS_PROPERTY_ITEM_FOCUS_H

#include "versus_property_core.h"
#include "versus_build.h"
#include "unreal_types.h"

class UClass;
class UStruct;
class UEnum;
class UFunction;
class ULinkerLoad;

class UObject {
public:
    virtual ~UObject();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result = 0);
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Destroy();
    virtual void Virtual10();
    virtual void Virtual11();
    virtual void Virtual12();
    virtual void Virtual13();
    virtual void Virtual14();
    virtual void Virtual15();
    virtual void PostEditChange();
    virtual void Virtual17();
    virtual UBOOL CallFunctionByName(const TCHAR *Text, FOutputDevice &Ar, UObject *Executor);
    virtual void Virtual19();
    virtual void Virtual20();
    virtual void Virtual21();
    virtual void Virtual22();
    virtual void Virtual23();
    virtual void Virtual24();

    const TCHAR *GetName() const { return FName::Names(Name.Index)->Name; }
    FName GetFName() const { return Name; }
    UObject *GetOuter() const { return Outer; }
    UBOOL IsA(const UClass *Base) const;
    const TCHAR *GetPathName(UObject *StopOuter = 0, TCHAR *Text = 0) const;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    static TArray<UObject *> GObjObjects;

    INT Index;
    UObject *HashNext;
    void *StateFrame;
    ULinkerLoad *_Linker;
    INT _LinkerIndex;
    UObject *Outer;
    DWORD ObjectFlags;
    FName Name;
    UClass *Class;
};

class UField : public UObject {
public:
    virtual UClass *GetOwnerClass();
    virtual INT GetPropertiesSize();

    UField *SuperField;
    UField *Next;
};

class UProperty : public UField {
public:
    virtual void Virtual27();
    virtual void Virtual28();
    virtual UBOOL Identical(const void *A, const void *B);
    virtual void Virtual30();
    virtual void Virtual31();
    virtual void ExportTextItem(TCHAR *Text, BYTE *Data, BYTE *Default, INT PortFlags);
    virtual const TCHAR *ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags);
    virtual UBOOL ExportText(INT Index, TCHAR *Text, BYTE *Data, BYTE *Delta, INT PortFlags);
    virtual void CopySingleValue(void *Dest, void *Src, UObject *SuperObject);
    virtual void CopyCompleteValue(void *Dest, void *Src, UObject *SuperObject);
    virtual void DestroyValue(void *Dest);

    short ArrayDim;
    short ElementSize;
    DWORD PropertyFlags;
    FName Category;
    INT Offset;
    INT unk_40[2];
    UProperty *ConstructorLinkNext;
    INT unk_4c[3];

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UBoolProperty : public UProperty {
public:
    DWORD BitMask;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UByteProperty : public UProperty {
public:
    UEnum *Enum;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UIntProperty : public UProperty {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UFloatProperty : public UProperty {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UNameProperty : public UProperty {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UObjectProperty : public UProperty {
public:
    UClass *PropertyClass;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UClassProperty : public UObjectProperty {
public:
    UClass *MetaClass;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UArrayProperty : public UProperty {
public:
    UProperty *Inner;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UStructProperty : public UProperty {
public:
    UStruct *Struct;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UStrProperty : public UProperty {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UEnum : public UField {
public:
    TArray<FName> Names;
};

class UStruct : public UField {
public:
    UBOOL IsChildOf(const UStruct *SomeBase) const
    {
        for (const UStruct *Struct = this; Struct;
             Struct = static_cast<const UStruct *>(Struct->SuperField))
            if (Struct == SomeBase)
                return 1;
        return 0;
    }
    virtual UStruct *GetInheritanceSuper();

    UField *Children;
    INT unk_34[12];
    UProperty *ConstructorLink;
};

class UClass : public UStruct {
public:
    UClass *GetSuperClass() const { return static_cast<UClass *>(SuperField); }

    INT unk_68[8];
    DWORD ClassFlags;
    INT unk_8c;
    FName ClassConfigName;
    INT unk_94[6];
    TArray<BYTE> Defaults;
    INT unk_b8[13];
    TArray<FName> HideCategories;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

inline UBOOL UObject::IsA(const UClass *Base) const
{
    return !Base || Class->IsChildOf(Base);
}

template <class T> inline T *Cast(UObject *Object)
{
    return Object && Object->IsA(T::StaticClass()) ? static_cast<T *>(Object) : 0;
}

typedef unsigned __int64 QWORD;
typedef unsigned int UINT;
typedef long LONG;
typedef void *HANDLE;
typedef struct HWND__ *HWND;
typedef struct HDC__ *HDC;
typedef struct HBRUSH__ *HBRUSH;
typedef struct HMENU__ *HMENU;
typedef struct HINSTANCE__ *HINSTANCE;
typedef LONG (__stdcall *WNDPROC)(HWND, UINT, UINT, LONG);
struct tagCOPYDATASTRUCT;
typedef tagCOPYDATASTRUCT COPYDATASTRUCT;

#define WM_SETFONT 0x0030
#define TBM_SETRANGE 0x0406
#define TBM_SETTICFREQ 0x0414
#define TBS_AUTOTICKS 0x0001
#define ES_MULTILINE 0x0004
#define ES_AUTOVSCROLL 0x0040
#define ES_AUTOHSCROLL 0x0080
#define ES_READONLY 0x0800
#define DEFAULT_GUI_FONT 17
#define WS_EX_CLIENTEDGE 0x0200
#define WS_CHILD 0x40000000
#define WS_VISIBLE 0x10000000
#define WS_VSCROLL 0x00200000
#define CBS_DROPDOWNLIST 0x0003
#define CBS_SORT 0x0100

extern "C" {
__declspec(dllimport) HANDLE __stdcall GetStockObject(INT Object);
__declspec(dllimport) INT __stdcall MoveWindow(HWND Window, INT X, INT Y, INT Width, INT Height,
    INT bRepaint);
}
__declspec(dllimport) LONG __stdcall SendMessageX(HWND Window, UINT Message, UINT wParam,
    LONG lParam);

extern void *hInstance;

inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }

template <class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }

struct FPoint {
    INT X, Y;
    FPoint() {}
    FPoint(INT InX, INT InY) : X(InX), Y(InY) {}
    FPoint operator+(const FPoint &P) const { return FPoint(*this) += P; }
    FPoint operator-(const FPoint &P) const { return FPoint(*this) -= P; }
    FPoint &operator+=(const FPoint &P) { X += P.X; Y += P.Y; return *this; }
    FPoint &operator-=(const FPoint &P) { X -= P.X; Y -= P.Y; return *this; }
};

struct FRect {
    FPoint Min, Max;
    FRect() {}
    FRect(INT X0, INT Y0, INT X1, INT Y1) : Min(X0, Y0), Max(X1, Y1) {}
    FRect(FPoint InMin, FPoint InMax) : Min(InMin), Max(InMax) {}
    INT Width() const { return Max.X - Min.X; }
    INT Height() const { return Max.Y - Min.Y; }
    FRect operator+(const FRect &R) const;
};

class FArchive;
class FTreeItem;
class WControl;

class FCommandTarget {
public:
    virtual void Unused();
};
typedef void (FCommandTarget::*TDelegate)();

class FDelegate {
public:
    FCommandTarget *TargetObject;
    TDelegate TargetInvoke;
    FDelegate(FCommandTarget *InTargetObject = 0, TDelegate InTargetInvoke = 0)
        : TargetObject(InTargetObject), TargetInvoke(InTargetInvoke) {}
    virtual void operator()() { if (TargetObject) (TargetObject->*TargetInvoke)(); }
};

// Told about changes a window makes, and asked to carry out its commands.
class FNotifyHook {
public:
    virtual void NotifyDestroy(void *Source);
    virtual void NotifyPreChange(void *Source);
    virtual void NotifyPostChange(void *Source);
    virtual void NotifyExec(void *Source, const TCHAR *Command);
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

    WWindow(WWindow *InOwnerWindow = 0, FName InPersistentName = NAME_None)
        : hWnd(0), PersistentName(InPersistentName), ControlId(0), NextControlId(0x2000),
          Destroyed(0), MdiChild(0), OwnerWindow(InOwnerWindow), NotifyHook(0), Snoop(0), unk_38(0)
    {
    }
    operator HWND() const { return hWnd; }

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
    virtual void VirtualSlot53();
    virtual UBOOL VirtualSlot54();
    virtual UBOOL VirtualSlot55();
    virtual void OnDestroy();

    void PerformCreateWindowEx(DWORD ExStyle, const TCHAR *WindowName, DWORD Style, INT X, INT Y,
        INT Width, INT Height, HWND Parent, HMENU Menu, HINSTANCE Instance);
    void MoveWindow(FRect Rect, UBOOL bRepaint)
    {
        ::MoveWindow(hWnd, Rect.Min.X, Rect.Min.Y, Rect.Width(), Rect.Height(), bRepaint);
    }
    static LONG __stdcall StaticProc(HWND Window, UINT Message, UINT wParam, LONG lParam);
};

class WControl : public WWindow {
public:
    WNDPROC WindowDefWndProc;
    WControl(WWindow *InOwnerWindow, INT InId, WNDPROC InSuperProc);
};

class WLabel : public WControl {
public:
    static WNDPROC SuperProc;
    WLabel(WWindow *InOwner, INT InId = 0, WNDPROC InSuperProc = 0)
        : WControl(InOwner, InId, InSuperProc ? InSuperProc : SuperProc) {}
    ~WLabel();

    void OpenWindow(UBOOL bVisible)
    {
        WWindow *Parent = OwnerWindow;
        PerformCreateWindowEx(WS_EX_CLIENTEDGE, 0, WS_CHILD | (bVisible ? WS_VISIBLE : 0), 0, 0,
            0, 0, Parent->hWnd, (HMENU)ControlId, (HINSTANCE)hInstance);
        SendMessageX(*this, WM_SETFONT, (UINT)GetStockObject(DEFAULT_GUI_FONT), 0);
    }
};

class WEdit : public WControl {
public:
    FDelegate ChangeDelegate;
    FDelegate SelectionChangeDelegate;
    static WNDPROC SuperProc;
    WEdit(WWindow *InOwner, INT InId = 0, WNDPROC InSuperProc = 0)
        : WControl(InOwner, InId, InSuperProc ? InSuperProc : SuperProc) {}

    void OpenWindow(UBOOL bVisible, UBOOL bMultiline, UBOOL bReadOnly)
    {
        WWindow *Parent = OwnerWindow;
        PerformCreateWindowEx(WS_EX_CLIENTEDGE, 0,
            WS_CHILD | (bVisible ? WS_VISIBLE : 0) | ES_AUTOHSCROLL | ES_AUTOVSCROLL
                | (bMultiline ? ES_MULTILINE | WS_VSCROLL : 0) | (bReadOnly ? ES_READONLY : 0),
            0, 0, 0, 0, Parent->hWnd, (HMENU)ControlId, (HINSTANCE)hInstance);
        SendMessageX(*this, WM_SETFONT, (UINT)GetStockObject(DEFAULT_GUI_FONT), 0);
    }
};

class WTrackBar : public WControl {
public:
    UBOOL ManualTicks;
    FDelegate ThumbTrackDelegate;
    FDelegate ThumbPositionDelegate;
    static WNDPROC SuperProc;
    WTrackBar(WWindow *InOwner, INT InId = 0, WNDPROC InSuperProc = 0)
        : WControl(InOwner, InId, InSuperProc ? InSuperProc : SuperProc), ManualTicks(0) {}

    void OpenWindow(UBOOL bVisible)
    {
        PerformCreateWindowEx(WS_EX_CLIENTEDGE, 0,
            WS_CHILD | (bVisible ? WS_VISIBLE : 0) | (ManualTicks ? 0 : TBS_AUTOTICKS), 0, 0, 0,
            0, *OwnerWindow, (HMENU)ControlId, (HINSTANCE)hInstance);
    }
    void SetTicFreq(INT Frequency) { SendMessageX(*this, TBM_SETTICFREQ, Frequency, 0); }
    void SetRange(INT Low, INT High)
    {
        SendMessageX(*this, TBM_SETRANGE, 1, (_WORD)Low | ((DWORD)(_WORD)High << 16));
    }};

class WComboBox : public WControl {
public:
    FDelegate unk_40;
    FDelegate unk_4c;
    FDelegate unk_58;
    FDelegate unk_64;
    FDelegate unk_70;
    FDelegate unk_7c;
    FDelegate unk_88;
    FDelegate unk_94;
    FDelegate SelectionEndOkDelegate;
    FDelegate SelectionEndCancelDelegate;
    static WNDPROC SuperProc;
    WComboBox(WWindow *InOwner, INT InId = 0, WNDPROC InSuperProc = 0);
    ~WComboBox();

    void OpenWindow(UBOOL bVisible, UBOOL bSort)
    {
        PerformCreateWindowEx(0, 0,
            WS_CHILD | WS_VSCROLL | CBS_DROPDOWNLIST | (bSort ? CBS_SORT : 0)
                | (bVisible ? WS_VISIBLE : 0), 0,
            0, 64, 384, *OwnerWindow, (HMENU)ControlId, (HINSTANCE)hInstance);
        SendMessageX(*this, WM_SETFONT, (UINT)GetStockObject(DEFAULT_GUI_FONT), 0);
    }
    virtual void VirtualSlot57();
    virtual INT AddString(const TCHAR *Text);
    virtual FString GetString(INT Index);
    virtual INT GetCount();
    virtual void VirtualSlot61();
    virtual void SetCurrent(INT Index);
    virtual INT GetCurrent();
    virtual INT FindString(const TCHAR *Text);
};

// A list box.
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

    FTreeItem(WPropertiesBase *InOwnerProperties, FTreeItem *InParent, UBOOL InExpandable = 0)
        : OwnerProperties(InOwnerProperties), Parent(InParent), Expandable(InExpandable),
          Expanded(0), Sorted(1), Selected(0), ButtonWidth(0) {}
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
    virtual void GetCategories(TArray<FName> &Names);
    virtual UBOOL AcceptFlags(DWORD Flags);
    virtual QWORD SortIndex();
    virtual FString GetCaption();
    virtual void OnItemHelp();
    virtual void SetFocusToItem();
    virtual void SetValue(const TCHAR *Value);
    virtual UObject *GetParentObject();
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
    virtual void Expand();
    virtual BYTE *GetBase(BYTE *Base);
    virtual BYTE *GetContents(BYTE *Base);
    virtual FString GetCaption();
    virtual void SetFocusToItem();
    virtual void SnoopChar(WWindow *Window, INT Char);
    virtual void Advance();
    virtual void ReceiveFromControl();
    virtual void SendToControl();

    void OnTrackBarThumbTrack();
    void OnTrackBarThumbPosition();
    void OnArrayAdd();
    void OnArrayInsert();
    void OnArrayDelete();
    void OnBrowse();
    void OnUseCurrent();
    void OnArrayEmpty();
    void OnUseColor();
    void OnFindActor();
    void OnClear();
    void OnChooseColor();
    void OnComboSelectionEndOk();
    void OnComboSelectionEndCancel();
};

// A class that a package registers; 0x3c bytes. The member names are guesses from the keys of the
// .int files.
struct FRegistryObjectInfo {
    FString Object;
    FString Class;
    FString MetaClass;
    FString Description;
    FString Autodetect;

    FRegistryObjectInfo(const FRegistryObjectInfo &Other);
    ~FRegistryObjectInfo();
};

// Lists the registered classes of one kind.
void GetRegistryObjects(TArray<FRegistryObjectInfo> &Results, UClass *Class, UClass *MetaClass,
    UBOOL bForceRefresh);

// Looks a text up in the localization files.
const TCHAR *Localize(const TCHAR *Section, const TCHAR *Key, const TCHAR *Package,
    const TCHAR *LangExt = 0, UBOOL bOptional = 0);
const TCHAR *Localize(const ANSICHAR *Section, const ANSICHAR *Key, const TCHAR *Package,
    const TCHAR *LangExt = 0, UBOOL bOptional = 0);

// Walks every live object of class T.
template <class T> class TObjectIterator {
public:
    TObjectIterator();
    TObjectIterator &operator++();
    operator UBOOL() { return Index < Objects->Num(); }
    T *operator*() { return static_cast<T *>((*Objects)(Index)); }
    T *operator->() { return static_cast<T *>((*Objects)(Index)); }

protected:
    TArray<UObject *> *Objects;
    INT Index;
};

template <class T> TObjectIterator<T>::TObjectIterator() : Objects(&UObject::GObjObjects), Index(-1)
{
    ++*this;
}

template <class T> TObjectIterator<T> &TObjectIterator<T>::operator++()
{
    while (++Index < Objects->Num()
        && (!(*Objects)(Index) || !(*Objects)(Index)->IsA(T::StaticClass())))
        ;
    return *this;
}

#endif // VERSUS_PROPERTY_ITEM_FOCUS_H
