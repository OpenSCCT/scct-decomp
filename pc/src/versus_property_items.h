// versus_property_items.h -- the property windows' tree items, with all their virtual functions
//
// The slots and offsets are the ones the retail vtables (0x10bf2298, 0x10bf2440, 0x10bf24e8,
// 0x10bf2590) and code show. Functions and members nothing identifies keep their slot numbers and
// offsets.
//
// The executable holds the names of many of these window and item classes as text, and the script
// packages have EdFindable and the EditInline flags. No evidence is recorded for the other names
// here. SubEval, GrabChar, _Offset, PersistentName, MdiChild, NotifyHook and PerformCreateWindowEx
// say more than the code shows, and the executable and the script packages have none of them. Where
// they came from is an open question: do not cite them as evidence. NextControlId is invented.
#ifndef VERSUS_PROPERTY_ITEMS_H
#define VERSUS_PROPERTY_ITEMS_H

#include "versus_property_core.h"
#include "versus_property_classes.h"
#include "versus_build.h"
#include "unreal_types.h"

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

struct tagRECT {
    LONG left, top, right, bottom;
};
typedef tagRECT RECT;
struct tagPOINT {
    LONG x, y;
};
typedef tagPOINT POINT;
struct tagSIZE {
    LONG cx, cy;
};
typedef tagSIZE SIZE;
struct tagDRAWTEXTPARAMS;
struct tagCOPYDATASTRUCT;
typedef tagCOPYDATASTRUCT COPYDATASTRUCT;

#define EM_SETSEL 0x00b1
#define EM_SETMODIFY 0x00b9
#define WM_SETREDRAW 0x000b
#define WM_SETFONT 0x0030
#define TBM_GETPOS 0x0400
#define TBM_SETPOS 0x0405
#define LB_ADDSTRING 0x0180
#define LB_INSERTSTRING 0x0181
#define LB_DELETESTRING 0x0182
#define LB_GETCOUNT 0x018b
#define LB_FINDSTRING 0x018f
#define LB_GETITEMRECT 0x0198
#define LB_GETITEMDATA 0x0199
#define LB_GETCARETINDEX 0x019f
#define DEFAULT_GUI_FONT 17
#define TRANSPARENT 1
#define DT_WINDOW_TEXT 0x8024       // end ellipsis, vertical centre, single line
#define WS_EX_TOOLWINDOW 0x0080
#define WS_EX_CLIENTEDGE 0x0200
#define WS_CHILD 0x40000000
#define WS_VISIBLE 0x10000000
#define WS_VSCROLL 0x00200000
#define CBS_DROPDOWNLIST 0x0003
#define CBS_SORT 0x0100
#define CW_USEDEFAULT ((INT)0x80000000)

extern "C" {
__declspec(dllimport) INT __stdcall FillRect(HDC DC, const RECT *Rect, HBRUSH Brush);
__declspec(dllimport) INT __stdcall SetBkMode(HDC DC, INT Mode);
__declspec(dllimport) DWORD __stdcall SetTextColor(HDC DC, DWORD Color);
__declspec(dllimport) HWND __stdcall SetFocus(HWND Window);
__declspec(dllimport) HDC __stdcall GetDC(HWND Window);
__declspec(dllimport) INT __stdcall ReleaseDC(HWND Window, HDC DC);
__declspec(dllimport) HANDLE __stdcall GetStockObject(INT Object);
__declspec(dllimport) HBRUSH __stdcall CreateSolidBrush(DWORD Color);
__declspec(dllimport) INT __stdcall DeleteObject(HANDLE Object);
__declspec(dllimport) INT __stdcall UpdateWindow(HWND Window);
__declspec(dllimport) INT __stdcall InvalidateRect(HWND Window, const RECT *Rect, INT Erase);
__declspec(dllimport) INT __stdcall MoveWindow(HWND Window, INT X, INT Y, INT Width, INT Height,
    INT bRepaint);
__declspec(dllimport) INT __stdcall GetCursorPos(POINT *Point);
__declspec(dllimport) INT __stdcall ScreenToClient(HWND Window, POINT *Point);
__declspec(dllimport) INT __stdcall GetClientRect(HWND Window, RECT *Rect);
__declspec(dllimport) INT __stdcall ShowWindow(HWND Window, INT Command);
__declspec(dllimport) INT __stdcall DestroyWindow(HWND Window);
__declspec(dllimport) INT __stdcall GetTextExtentPoint32W(HDC DC, const TCHAR *Text, INT Count,
    SIZE *Size);
__declspec(dllimport) INT __stdcall TextOutW(HDC DC, INT X, INT Y, const TCHAR *Text, INT Count);
__declspec(dllimport) INT __stdcall DrawTextExW(HDC DC, TCHAR *Text, INT Count, RECT *Rect,
    UINT Format, tagDRAWTEXTPARAMS *Params);
}
__declspec(dllimport) LONG __stdcall SendMessageX(HWND Window, UINT Message, UINT wParam,
    LONG lParam);

// guess: each text call also had an ANSI form that is never made here. Retail does not show that
// call, only the stack frame its _alloca needs: without it the item drawing functions do not match.
// No evidence is recorded for the names of these macros and conversion functions.
#define GUnicodeOS 1
extern "C" {
__declspec(dllimport) LONG __stdcall SendMessageA(HWND Window, UINT Message, UINT wParam,
    LONG lParam);
__declspec(dllimport) INT __stdcall TextOutA(HDC DC, INT X, INT Y, const ANSICHAR *Text,
    INT Count);
__declspec(dllimport) INT __stdcall DrawTextExA(HDC DC, ANSICHAR *Text, INT Count, RECT *Rect,
    UINT Format, tagDRAWTEXTPARAMS *Params);
void *__cdecl _alloca(unsigned int Size);
}
INT winGetSizeANSI(const TCHAR *Source);
ANSICHAR *winToANSI(ANSICHAR *Dest, const TCHAR *Source, INT Count);
#define TCHAR_TO_ANSI(str) \
    winToANSI((ANSICHAR *)_alloca(winGetSizeANSI(str)), str, winGetSizeANSI(str))
#define TCHAR_CALL_OS(funcW, funcA) (GUnicodeOS ? (funcW) : (funcA))
#define TextOutX(DC, X, Y, Text, Count) \
    TCHAR_CALL_OS(TextOutW(DC, X, Y, Text, Count), \
        TextOutA(DC, X, Y, TCHAR_TO_ANSI(Text), Count))
#define DrawTextExX(DC, Text, Count, Rect, Format, Params) \
    TCHAR_CALL_OS(DrawTextExW(DC, Text, Count, Rect, Format, Params), \
        DrawTextExA(DC, TCHAR_TO_ANSI(Text), Count, Rect, Format, Params))

extern void *hInstance;
extern HINSTANCE hInstanceWindow;
extern HBRUSH BrushBlack;
extern HBRUSH BrushGrayA0;
extern HBRUSH BrushGrayC5;
extern HBRUSH BrushGrayB4;
extern HBRUSH BrushGray80;
extern HBRUSH BrushGray40;
extern HBRUSH BrushGrayA0Alternate;

inline INT appStrlen(const TCHAR *Text) { return wcslen(Text); }
inline TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Src) { return wcscpy(Dest, Src); }
inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }
inline INT appAtoi(const TCHAR *Text) { return _wtoi(Text); }

template <class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }
template <class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }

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
    operator RECT *() const { return (RECT *)this; }
    INT Width() const { return Max.X - Min.X; }
    INT Height() const { return Max.Y - Min.Y; }
    FRect operator+(const FRect &R) const;
    FRect operator+(const FPoint &P) const { return FRect(Min + P, Max + P); }
    FRect operator-(const FPoint &P) const { return FRect(Min - P, Max - P); }
    FRect Inner(FPoint P) const { return FRect(Min + P, Max - P); }
};

class FArchive {
public:
    virtual ~FArchive();
    virtual void Serialize(void *Data, INT Count);
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual FArchive &operator<<(FName &Name);
    virtual FArchive &operator<<(UObject *&Object);
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void Virtual10();
    virtual INT TotalSize();
};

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

class FTreeItem;
class WControl;
struct FVector;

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
    virtual void VirtualSlot53(class WDragInterceptor *Drag, UBOOL bSuccess);
    virtual UBOOL VirtualSlot54();
    virtual UBOOL VirtualSlot55();
    virtual void OnDestroy();

    void PerformCreateWindowEx(DWORD ExStyle, const TCHAR *WindowName, DWORD Style, INT X, INT Y,
        INT Width, INT Height, HWND Parent, HMENU Menu, HINSTANCE Instance);
    FPoint ScreenToClient(const FPoint &InP);
    FPoint GetCursorPos();
    FRect ClientToScreen(const FRect &InR);
    FRect GetClientRect() const
    {
        RECT R;
        ::GetClientRect(hWnd, &R);
        return FRect(R.left, R.top, R.right, R.bottom);
    }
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
    WLabel(WWindow *InOwner, INT InId = 0) : WControl(InOwner, InId, SuperProc) {}
    ~WLabel();

    void OpenWindow(UBOOL bVisible)
    {
        WWindow *Parent = OwnerWindow;
        PerformCreateWindowEx(WS_EX_CLIENTEDGE, 0, WS_CHILD | (bVisible ? WS_VISIBLE : 0), 0, 0,
            0, 0, Parent->hWnd, (HMENU)ControlId, (HINSTANCE)hInstance);
        SendMessageX(*this, WM_SETFONT, (UINT)GetStockObject(DEFAULT_GUI_FONT), 0);
    }
};

class WButton : public WControl {
public:
    FDelegate ClickDelegate;
    FDelegate DoubleClickDelegate;
    FDelegate PushDelegate;
    FDelegate UnPushDelegate;
    FDelegate SetFocusDelegate;
    FDelegate KillFocusDelegate;
    void *unk_88;
    INT unk_8c;
    INT unk_90;
    static WNDPROC SuperProc;
    WButton(WWindow *InOwner, INT InId = 0, FDelegate InClicked = FDelegate(),
        WNDPROC InSuperProc = 0);
    ~WButton();
};

// A button that draws its own frame.
class WCoolButton : public WButton {
public:
    HANDLE unk_94;
    DWORD FrameFlags;
    WCoolButton(WWindow *InOwner, INT InId, FDelegate InClicked, DWORD InFrameFlags);
    ~WCoolButton();

    void OpenWindow(UBOOL bVisible, INT X, INT Y, INT Width, INT Height, const TCHAR *Text)
    {
        WWindow *Parent = OwnerWindow;
        PerformCreateWindowEx(0, L"BUTTON", WS_CHILD | (bVisible ? WS_VISIBLE : 0), X, Y, Width,
            Height, Parent->hWnd, (HMENU)ControlId, (HINSTANCE)hInstance);
        SetText(Text);
        SendMessageX(*this, WM_SETFONT, (UINT)GetStockObject(DEFAULT_GUI_FONT), 0);
    }
};

class WEdit : public WControl {
public:
    FDelegate ChangeDelegate;
    FDelegate SelectionChangeDelegate;

    void OpenWindow(DWORD Style)
    {
        WWindow *Parent = OwnerWindow;
        PerformCreateWindowEx(WS_EX_CLIENTEDGE, 0, Style, 0, 0, 0, 0, Parent->hWnd,
            (HMENU)ControlId, (HINSTANCE)hInstance);
        SendMessageX(*this, WM_SETFONT, (UINT)GetStockObject(DEFAULT_GUI_FONT), 0);
    }
    void SetSelection(INT First, INT Last) { SendMessageX(*this, EM_SETSEL, First, Last); }
    void SetModify(UBOOL bModified) { SendMessageX(*this, EM_SETMODIFY, bModified, 0); }
};

class WTrackBar : public WControl {
public:
    UBOOL ManualTicks;
    FDelegate ThumbTrackDelegate;
    FDelegate ThumbPositionDelegate;

    INT GetPos() { return SendMessageX(*this, TBM_GETPOS, 0, 0); }
    void SetPos(INT Pos) { SendMessageX(*this, TBM_SETPOS, 1, Pos); }
};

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

    void OpenWindow(UBOOL bVisible)
    {
        WWindow *Parent = OwnerWindow;
        PerformCreateWindowEx(0, 0,
            WS_CHILD | WS_VSCROLL | CBS_DROPDOWNLIST | CBS_SORT | (bVisible ? WS_VISIBLE : 0), 0,
            0, 64, 384, Parent->hWnd, (HMENU)ControlId, (HINSTANCE)hInstance);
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

// A list box. The names of its members are ours, after the messages they send.
class WListBox : public WControl {
public:
    INT SetCurrent(INT Index, UBOOL bScrollIntoView);
    INT ItemFromPoint(FPoint Point);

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
public:
    void OpenWindow(DWORD Style)
    {
        bMultiSelect = 0;
        PerformCreateWindowEx(WS_EX_CLIENTEDGE, 0, Style, 0, 0, 0, 0, *OwnerWindow,
            (HMENU)ControlId, hInstanceWindow);
        SendMessageX(*this, WM_SETFONT, (UINT)GetStockObject(DEFAULT_GUI_FONT), 0);
    }
    // Loops that test this count are not turned over, which only a choice in the text explains.
    INT GetCount()
    {
        return TCHAR_CALL_OS(SendMessageX(*this, LB_GETCOUNT, 0, 0),
            SendMessageA(*this, LB_GETCOUNT, 0, 0));
    }
    INT GetCurrent() { return SendMessageX(*this, LB_GETCARETINDEX, 0, 0); }
    INT FindItem(FTreeItem *Item) { return SendMessageX(*this, LB_FINDSTRING, -1, (LONG)Item); }
    FTreeItem *GetItem(INT Index)
    {
        return (FTreeItem *)SendMessageX(*this, LB_GETITEMDATA, Index, 0);
    }
    void AddItem(FTreeItem *Item) { SendMessageX(*this, LB_ADDSTRING, 0, (LONG)Item); }
    void DeleteItem(INT Index) { SendMessageX(*this, LB_DELETESTRING, Index, 0); }
    void InsertItemAfter(FTreeItem *Previous, FTreeItem *Item)
    {
        INT Index = FindItem(Previous);
        SendMessageX(*this, LB_INSERTSTRING, Index + 1, (LONG)Item);
    }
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

// Follows the mouse while a splitter is dragged.
class WDragInterceptor : public WWindow {
public:
    FPoint OldMouseLocation;
    FPoint unk_44;
    FPoint DragPos;
    FPoint DragStart;
    FPoint DrawWidth;
    FRect DragClamp;
    UBOOL Success;

    WDragInterceptor(WWindow *InOwner, FPoint InUnk44, FRect InDragClamp,
        FPoint InDrawWidth)
        : WWindow(InOwner), unk_44(InUnk44), DragPos(0, 0),
          DrawWidth(InDrawWidth), DragClamp(InDragClamp), Success(1)
    {
    }
    virtual void GetWindowClassName(TCHAR *Result);
    virtual void VirtualSlot23(TCHAR Key);
    virtual void VirtualSlot43();
    virtual void VirtualSlot45(DWORD Flags, FPoint Location);
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59(HDC DC);
};

// The window that shows a set of properties.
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
    virtual void ResizeList();
    virtual void ForceRefresh();
    virtual void BeginSplitterDrag();
    virtual void Show(UBOOL bShow);
    void OpenWindow(HWND ParentWindow);
    void OnFinishSplitterDrag(WDragInterceptor *Drag, UBOOL bSuccess);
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
    virtual void GetStates(TArray<FName> &Names);
    virtual UBOOL AcceptFlags(DWORD Flags);
    virtual QWORD SortIndex();
    virtual FString GetCaption();
    virtual void OnItemHelp();
    virtual void SetFocusToItem();
    virtual void SetValue(const TCHAR *Value);
    virtual UObject *GetParentObject();

    BYTE *GetParentReadAddress(UBOOL bRequireSingle = 0)
    {
        return Parent ? Parent->GetReadAddress(this, bRequireSingle) : 0;
    }
    FVector RGBToHSV(FVector Color);
    FVector HSVToRGB(BYTE Hue, BYTE Saturation, BYTE Brightness);
    void OnChooseColor();
    void OnPickColor();
    INT GetDepth();
    void EmptyChildren();
    UBOOL Eval(FString Str, FLOAT *pResult);
    UBOOL SubEval(FString *pStr, FLOAT *pResult, INT Precedence);
    FString GrabChar(FString *pStr);
    FLOAT Val(FString Value);
};

// An item drawn as a raised bar above the items it heads.
class FHeaderItem : public FTreeItem {
public:
    FHeaderItem(WPropertiesBase *InOwnerProperties, FTreeItem *InParent, UBOOL InExpandable = 1)
        : FTreeItem(InOwnerProperties, InParent, InExpandable) {}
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

    FPropertyItemBase(WPropertiesBase *InOwnerProperties, FTreeItem *InParent,
        const TCHAR *InCaption, DWORD InFlagMask);
    ~FPropertyItemBase();

    virtual void Serialize(FArchive &Ar);
};

// The item that heads a set of objects.
class FObjectsItem : public FPropertyItemBase {
public:
    UBOOL ByCategory;
    UBOOL NotifyParent;
    TArray<UObject *> Objects;

    // The unit of this constructor declares the flag mask as a UStruct pointer.
    FObjectsItem(WPropertiesBase *InOwnerProperties, FTreeItem *InParent,
        const TCHAR *InCaption, UStruct *InFlagMask, UBOOL InByCategory, UBOOL InNotifyParent);
    virtual void Serialize(FArchive &Ar);
    virtual void Expand();
    virtual BYTE *GetReadAddress(FTreeItem *Child, UBOOL bRequireSingle = 0);
    virtual void NotifyChange();
    virtual void SetProperty(FTreeItem *Child, const TCHAR *Value);
    virtual void GetStates(TArray<FName> &Names);
    virtual UBOOL AcceptFlags(DWORD Flags);
    virtual FString GetCaption();
    virtual void SetObjects(UObject **InObjects, INT Count);
};

// The configuration window's item for the defaults of one class.
class FObjectConfigItem : public FPropertyItemBase {
public:
    FString ClassName;
    FName Category;
    UClass *Class;
    UBOOL Failed;
    UBOOL Immediate;

    FObjectConfigItem(WPropertiesBase *InOwnerProperties, FTreeItem *InParent,
        const TCHAR *InCaption, const TCHAR *InClassName, UBOOL InImmediate, FName InCategory);
    virtual void Serialize(FArchive &Ar);
    virtual void OnItemSetFocus();
    virtual void Expand();
    virtual BYTE *GetReadAddress(FTreeItem *Child, UBOOL bRequireSingle = 0);
    virtual void SetProperty(FTreeItem *Child, const TCHAR *Value);
    virtual void GetStates(TArray<FName> &Names);
    virtual UBOOL AcceptFlags(DWORD Flags);
    virtual FString GetCaption();
    void LazyLoadClass();
    void OnResetToDefaults();
};

// The item that heads the properties of one category.
class FCategoryItem : public FHeaderItem {
public:
    FName Category;
    UStruct *BaseClass;

    FCategoryItem(WPropertiesBase *InOwnerProperties, FTreeItem *InParent, UStruct *InBaseClass,
        FName InCategory)
        : FHeaderItem(InOwnerProperties, InParent), Category(InCategory), BaseClass(InBaseClass)
    {
    }
    virtual void Serialize(FArchive &Ar);
    virtual void Expand();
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

    FPropertyItem(WPropertiesBase *InOwnerProperties, FTreeItem *InParent, UProperty *InProperty,
        FName InName, INT InOffset, INT InArrayIndex, INT InUnused);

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

    void GetPropertyText(TCHAR *Text);
    void OnTrackBarThumbTrack();
    void OnTrackBarThumbPosition();
    void OnArrayAdd();
    void OnArrayInsert();
    void OnArrayDelete();
    void OnBrowse();
    void OnUseCurrent();
    void OnArrayEmpty();
    void OnChooseColor();
    void OnUseColor();
    void OnFindActor();
    void OnClear();
};

void ResetConfig(UClass *Class);

// The line that offers to make a new object for an empty object property.
class FNewObjectItem : public FHeaderItem {
public:
    UObjectProperty *Property;
    WComboBox *ComboControl;
    WLabel *HolderControl;
    FString ClassName;

    FNewObjectItem(WPropertiesBase *InOwnerProperties, FTreeItem *InParent,
        UObjectProperty *InProperty);
    virtual void Draw(HDC DC);
    virtual INT GetHeight();
    virtual void OnItemSetFocus();
    virtual void OnItemKillFocus(UBOOL bAbort);
    virtual FString GetCaption();

    void OnNew();
    void OnComboSelectionEndOk();
    void OnComboSelectionEndCancel();
};

#endif // VERSUS_PROPERTY_ITEMS_H
