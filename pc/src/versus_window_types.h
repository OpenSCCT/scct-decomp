// versus_window_types.h -- the classes of the Window package (Versus)
//
// The includer brings TArray. Slots and offsets come from the retail tables (WWindow 0x10c0f458,
// WButton 0x10c0f368, WCoolButton 0x10c0e828, WComboBox 0x10bf2180, WTrackBar 0x10bf2098, WListBox
// 0x10c0df60, WEditTerminal 0x10c0ed78, WProperties 0x10bf2298) and from the code that uses them.
// The class names are the ones the package registers (versus_window_registration.cpp). Slots
// nothing identifies keep their numbers; the other names of functions and members are ours.
// SubEval, GrabChar, PersistentName, MdiChild, NotifyHook and PerformCreateWindowEx have no
// recorded source: do not cite them as evidence.
#ifndef VERSUS_WINDOW_TYPES_H
#define VERSUS_WINDOW_TYPES_H

#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_names.h"
#include "windows_dispatch_types.h"
#include "versus_core_notify_hook.h"
#include "versus_windows_gdi_types.h"
#include "versus_window_geometry.h"
#include "versus_window_delegate.h"

class FArchive;
class FString;
class FTreeItem;
class WDragInterceptor;
class WWindow;

struct tagCOPYDATASTRUCT;

// The object a window forwards its key and button messages to before handling them.
class FControlSnoop {
public:
    virtual void SnoopChar(WWindow *Window, INT Char);
    virtual void SnoopKeyDown(WWindow *Window, INT Key);
    virtual void SnoopLeftMouseDown(WWindow *Window, FPoint Location);
    virtual void SnoopRightMouseDown(WWindow *Window, FPoint Location);
};

// A window: 0x3c bytes, 58 virtual functions.
class WWindow : public FCommandTarget {
public:
    WWindow(FName InPersistentName = FName(NAME_None), WWindow *InOwnerWindow = 0)
        : hWnd(0), PersistentName(InPersistentName), ControlId(0), NextControlId(0x2000),
          Destroyed(0), MdiChild(0), OwnerWindow(InOwnerWindow), NotifyHook(0), Snoop(0), unk_38(0)
    {
    }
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
    virtual void VirtualSlot13(HWND Sender, tagCOPYDATASTRUCT *Data);
    virtual void VirtualSlot14(HWND Other);                     // the window receives the focus
    virtual void VirtualSlot15(HWND Other);
    virtual void VirtualSlot16(DWORD Flags, INT Width, INT Height);
    virtual void VirtualSlot17(INT *X, INT *Y, INT *Width, INT *Height);
    virtual void VirtualSlot18(INT X, INT Y);
    virtual void VirtualSlot19(INT Command);
    virtual UBOOL VirtualSlot20(INT Command);
    virtual void VirtualSlot21(UBOOL bActive);
    virtual void VirtualSlot22(TCHAR Char);
    virtual void VirtualSlot23(TCHAR Key);
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27(UBOOL bShow);                    // the window is shown or hidden
    virtual void VirtualSlot28();
    virtual UBOOL VirtualSlot29();
    virtual void VirtualSlot30(UINT wParam, LONG lParam);
    virtual void VirtualSlot31(UINT wParam, LONG lParam);
    virtual void VirtualSlot32(UINT wParam, LONG lParam);
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();                               // the window is created
    virtual void DrawItem(DRAWITEMSTRUCT *Info);
    virtual void VirtualSlot36(MEASUREITEMSTRUCT *Info);
    virtual void OnInitDialog();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44(UBOOL bActive);
    virtual void VirtualSlot45(DWORD Flags, FPoint Location);
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void OnRightButtonDown();
    virtual void VirtualSlot51();                               // a mouse button is released
    virtual void VirtualSlot52();
    virtual void VirtualSlot53(WDragInterceptor *Drag, UBOOL bSuccess);
    virtual UBOOL VirtualSlot54();
    virtual UBOOL CloseWindow();
    virtual void OnDestroy();
    virtual void DrawEdges(HDC DC, RECT *Rect, UBOOL bRaised);

    HWND hWnd;
    FName PersistentName;
    _WORD ControlId;
    _WORD NextControlId;
    BITFIELD Destroyed : 1;
    BITFIELD MdiChild : 1;
    WWindow *OwnerWindow;
    FNotifyHook *NotifyHook;
    FControlSnoop *Snoop;
    TArray<WWindow *> Controls;
    UBOOL bShown;
    UINT LastwParam;
    LONG LastlParam;
    LONG unk_38;

    operator HWND() const { return hWnd; }
    // Destroys the window once: marks it, then calls its destroy function.
    void MaybeDestroy()
    {
        if (!Destroyed) {
            Destroyed = 1;
            DoDestroy();
        }
    }
    FRect GetWindowRect(UBOOL bConvert = 1);
    FRect GetClientRect() const;
    FPoint ScreenToClient(const FPoint &InP);
    FPoint ClientToScreen(const FPoint &InP);
    FRect ScreenToClient(const FRect &InR);
    FRect ClientToScreen(const FRect &InR);
    FPoint GetCursorPos();
    void MoveWindow(FRect Rect, UBOOL bRepaint);
    // Gives the window a new size where it stands.
    void Resize(INT Width, INT Height, UBOOL bRepaint);
    void VerifyPosition();                                      // 0x2157c0
    void PerformCreateWindowEx(DWORD ExStyle, const TCHAR *WindowName, DWORD Style, INT X, INT Y,
        INT Width, INT Height, HWND Parent, HMENU Menu, HINSTANCE Instance);

    static INT ModalCount;
    static LRESULT __stdcall StaticProc(HWND Window, UINT Msg, WPARAM WParam, LPARAM LParam);
    static WNDPROC RegisterWindowClass(const TCHAR *Name, UINT Style);
};

// A window of a system window class: unhandled messages end in that class's own procedure.
class WControl : public WWindow {
public:
    WControl(WWindow *InOwnerWindow, INT InId, WNDPROC InSuperProc);
    ~WControl();
    virtual LONG CallDefaultProc(UINT Message, UINT wParam, LONG lParam);
    static WNDPROC RegisterWindowClass(const TCHAR *Name, const TCHAR *BaseClass);

    WNDPROC WindowDefWndProc;
};

class WLabel : public WControl {
public:
    WLabel(WWindow *InOwner, INT InId = 0, WNDPROC InSuperProc = 0)
        : WControl(InOwner, InId, InSuperProc ? InSuperProc : SuperProc) {}
    ~WLabel();
    virtual void GetWindowClassName(TCHAR *Result);
    void OpenWindow(UBOOL bVisible);

    static WNDPROC SuperProc;
};

// The delegates of the controls are named after the notification that calls them.
class WButton : public WControl {
public:
    WButton(WWindow *InOwner, INT InId = 0, FDelegate InClicked = FDelegate(),
        WNDPROC InSuperProc = 0);
    ~WButton();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual UBOOL VirtualSlot9(UINT Message, UINT wParam, LONG lParam);
    virtual void DrawItem(DRAWITEMSTRUCT *Info);
    virtual void NotifyClicked();

    FDelegate ClickDelegate;
    FDelegate DoubleClickDelegate;
    FDelegate PushDelegate;
    FDelegate UnPushDelegate;
    FDelegate SetFocusDelegate;
    FDelegate KillFocusDelegate;
    HANDLE Bitmap;
    UBOOL bDown;
    INT unk_90;

    static WNDPROC SuperProc;
};

// A button that draws its own frame.
class WCoolButton : public WButton {
public:
    WCoolButton(WWindow *InOwner, INT InId = 0, FDelegate InClicked = FDelegate(),
        DWORD InFrameFlags = 5);
    ~WCoolButton();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual void OnDestroy();
    void OpenWindow(UBOOL bVisible, INT X, INT Y, INT Width, INT Height, const TCHAR *Text);

    HANDLE unk_94;
    DWORD FrameFlags;

    static WCoolButton *Highlighted;
    static WNDPROC SuperProc;
};

class WEdit : public WControl {
public:
    WEdit(WWindow *InOwner, INT InId = 0, WNDPROC InSuperProc = 0)
        : WControl(InOwner, InId, InSuperProc ? InSuperProc : SuperProc) {}
    ~WEdit();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual UBOOL VirtualSlot9(UINT Message, UINT wParam, LONG lParam);
    void OpenWindow(DWORD Style);
    void OpenWindow(UBOOL bVisible, UBOOL bMultiline, UBOOL bReadOnly);
    void SetSelection(INT First, INT Last);
    void SetModify(UBOOL bModified);
    void ReplaceSelection(const TCHAR *Text);
    void ScrollCaret();

    FDelegate ChangeDelegate;
    FDelegate KillFocusDelegate;

    static WNDPROC SuperProc;
};

class WTrackBar : public WControl {
public:
    WTrackBar(WWindow *InOwner, INT InId = 0, WNDPROC InSuperProc = 0)
        : WControl(InOwner, InId, InSuperProc ? InSuperProc : SuperProc), ManualTicks(0) {}
    ~WTrackBar();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual UBOOL VirtualSlot9(UINT Message, UINT wParam, LONG lParam);
    void OpenWindow(UBOOL bVisible);
    void SetTicFreq(INT Frequency);
    void SetRange(INT Low, INT High);
    INT GetPos();
    void SetPos(INT Pos);

    UBOOL ManualTicks;
    FDelegate ThumbTrackDelegate;
    FDelegate ThumbPositionDelegate;

    static WNDPROC SuperProc;
};

class WComboBox : public WControl {
public:
    WComboBox(WWindow *InOwner, INT InId = 0, WNDPROC InSuperProc = 0);
    ~WComboBox();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual LONG WndProc(UINT Message, UINT wParam, LONG lParam);
    virtual UBOOL VirtualSlot9(UINT Message, UINT wParam, LONG lParam);
    virtual INT AddString(const TCHAR *Text);
    virtual FString GetString(INT Index);
    virtual INT GetCount();
    virtual void SelectText(const TCHAR *Text);
    virtual void SetCurrent(INT Index);
    virtual INT GetCurrent();
    virtual INT FindString(const TCHAR *Text);
    virtual INT FindStringExact(const TCHAR *Text);
    void OpenWindow(UBOOL bVisible, UBOOL bSort);

    FDelegate DoubleClickDelegate;
    FDelegate DropDownDelegate;
    FDelegate CloseComboDelegate;
    FDelegate EditChangeDelegate;
    FDelegate EditUpdateDelegate;
    FDelegate SetFocusDelegate;
    FDelegate KillFocusDelegate;
    FDelegate SelectionChangeDelegate;
    FDelegate SelectionEndOkDelegate;
    FDelegate SelectionEndCancelDelegate;

    static WNDPROC SuperProc;
};

class WListBox : public WControl {
public:
    WListBox(WWindow *InOwner, INT InId = 0)
        : WControl(InOwner, InId, SuperProc), bMultiSelect(0) {}
    ~WListBox();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual UBOOL VirtualSlot9(UINT Message, UINT wParam, LONG lParam);
    virtual void OnRightButtonDown();
    INT SetCurrent(INT Index, UBOOL bScrollIntoView);
    void SetCaret(INT Index, UBOOL bScrollIntoView);
    // The entry under a point, or -1.
    INT ItemFromPoint(FPoint Point);

    FDelegate DoubleClickDelegate;
    FDelegate SelectionChangeDelegate;
    FDelegate SelectionCancelDelegate;
    FDelegate SetFocusDelegate;
    FDelegate KillFocusDelegate;
    FDelegate RightClickDelegate;
    UBOOL bMultiSelect;

    static WNDPROC SuperProc;
};

// A list of tree items: each item's data is the item itself.
class WItemBox : public WListBox {
public:
    WItemBox(WWindow *InOwner, INT InId = 0);
    ~WItemBox();
    virtual void GetWindowClassName(TCHAR *Result);
    void OpenWindow(DWORD Style);
    INT GetCount();
    INT GetCurrent();
    INT FindItem(FTreeItem *Item);
    FTreeItem *GetItem(INT Index);
    void AddItem(FTreeItem *Item);
    void DeleteItem(INT Index);
    void InsertItemAfter(FTreeItem *Previous, FTreeItem *Item);
};

// Follows the mouse while a splitter or a column edge is dragged.
class WDragInterceptor : public WWindow {
public:
    WDragInterceptor(WWindow *InOwner, FPoint InUnk44, FRect InDragClamp, FPoint InDrawWidth)
        : WWindow(FName(NAME_None), InOwner), unk_44(InUnk44), DragPos(0, 0),
          DrawWidth(InDrawWidth), DragClamp(InDragClamp), Success(1)
    {
    }
    ~WDragInterceptor();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual void VirtualSlot23(TCHAR Key);
    virtual void VirtualSlot43();
    virtual void VirtualSlot45(DWORD Flags, FPoint Location);
    virtual void VirtualSlot51();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59(HDC DC);

    FPoint OldMouseLocation;
    FPoint unk_44;
    FPoint DragPos;
    FPoint DragStart;
    FPoint DrawWidth;
    FRect DragClamp;
    UBOOL Success;
};

// A window that lists tree items.
class WPropertiesBase : public WWindow, public FControlSnoop {
public:
    WPropertiesBase(FName InPersistentName, WWindow *InOwnerWindow);
    virtual void VirtualSlot21(UBOOL bActive);
    virtual void VirtualSlot33();
    virtual UBOOL VirtualSlot54();
    virtual void OnDestroy();
    virtual void SnoopChar(WWindow *Window, INT Char);
    virtual void SnoopKeyDown(WWindow *Window, INT Key);
    virtual void SnoopLeftMouseDown(WWindow *Window, FPoint Location);
    virtual void SnoopRightMouseDown(WWindow *Window, FPoint Location);
    virtual FTreeItem *GetRoot();
    virtual INT GetDividerWidth();
    virtual void ResizeList();
    virtual void SetItemFocus(UBOOL bFocus);
    virtual void ForceRefresh();
    virtual void BeginSplitterDrag();
    virtual void VirtualSlot64();
    virtual void SetValue(const TCHAR *Value);
    virtual void ExpandAll();

    UBOOL ShowTreeLines;
    WItemBox List;
    FTreeItem *FocusItem;
};

// Its 64-bit members lie on four-byte boundaries.
#pragma pack(push, 4)
// A property window: two columns with a movable split, kept in a list of all such windows.
class WProperties : public WPropertiesBase {
public:
    WProperties(FName InPersistentName, WWindow *InOwnerWindow);
    ~WProperties();
    virtual void Show(UBOOL bShow);
    virtual void DoDestroy();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual void VirtualSlot16(DWORD Flags, INT Width, INT Height);
    virtual INT GetDividerWidth();
    virtual void ResizeList();
    virtual void ForceRefresh();
    virtual void BeginSplitterDrag();
    void OpenWindow(HWND ParentWindow);
    void OnFinishSplitterDrag(WDragInterceptor *Drag, UBOOL bSuccess);
    void OnSelectionChange();
    void OnDoubleClick();

    TArray<unsigned __int64> Remembered;
    unsigned __int64 RememberedTop;
    unsigned __int64 RememberedCurrent;
    WDragInterceptor *DragInterceptor;
    INT DividerWidth;
    UBOOL unk_f8;
    UBOOL unk_fc;
    WWindow *unk_100;
};
#pragma pack(pop)

#endif // VERSUS_WINDOW_TYPES_H
