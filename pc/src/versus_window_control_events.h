// versus_window_control_events.h -- controls that answer the messages of their owner
//
// Offsets and slots are the ones the retail vtables (WWindow 0x10c0f458,
// WButton 0x10c0f368, WCoolButton 0x10c0e828, WComboBox 0x10bf2180, WTrackBar 0x10bf2098,
// WListBox 0x10c0df60, WEdit 0x10c0ed78) and code show.
// The class names come from the window classes the package registers. The delegates are named after
// the notification that calls them; those names and the ones of the functions are invented.
#ifndef VERSUS_WINDOW_CONTROL_EVENTS_H
#define VERSUS_WINDOW_CONTROL_EVENTS_H

#include "versus_build.h"
#include "unreal_types.h"
#include "windows_dispatch_types.h"
#include "versus_stats_arrays.h"

#define WM_KEYDOWN 0x0100
#define WM_COMMAND 0x0111
#define WM_HSCROLL 0x0114
#define WM_VSCROLL 0x0115
#define LB_ITEMFROMPOINT 0x01a9
#define MAKELONG(Low, High) ((LONG)(((_WORD)(Low)) | ((DWORD)((_WORD)(High))) << 16))
#define LOWORD(Value) ((_WORD)(Value))
#define HIWORD(Value) ((_WORD)(((DWORD)(Value) >> 16) & 0xffff))

struct tagRECT {
    LONG left, top, right, bottom;
};
typedef tagRECT RECT;
struct tagPOINT {
    LONG x, y;
};
typedef tagPOINT POINT;
typedef struct HBRUSH__ *HBRUSH;
// A request to draw a control, as the owner window receives it.
struct tagDRAWITEMSTRUCT {
    UINT CtlType, CtlID, itemID, itemAction, itemState;
    HWND hwndItem;
    HDC hDC;
    RECT rcItem;
};
typedef tagDRAWITEMSTRUCT DRAWITEMSTRUCT;

extern "C" {
__declspec(dllimport) BOOL __stdcall MoveWindow(HWND Window, INT X, INT Y, INT Width, INT Height,
    BOOL bRepaint);
__declspec(dllimport) BOOL __stdcall GetCursorPos(POINT *Point);
__declspec(dllimport) BOOL __stdcall ScreenToClient(HWND Window, POINT *Point);
__declspec(dllimport) LONG __stdcall DefWindowProcW(HWND Window, UINT Message, UINT wParam,
    LONG lParam);
__declspec(dllimport) LONG __stdcall DefMDIChildProcW(HWND Window, UINT Message, UINT wParam,
    LONG lParam);
}
__declspec(dllimport) LONG __stdcall SendMessageX(HWND Window, UINT Message, UINT wParam,
    LONG lParam);

struct FPoint {
    INT X, Y;
    FPoint() {}
    FPoint(INT InX, INT InY) : X(InX), Y(InY) {}
};
struct FRect {
    FPoint Min, Max;
    FRect() {}
    FRect(INT X0, INT Y0, INT X1, INT Y1) : Min(X0, Y0), Max(X1, Y1) {}
    FRect(const RECT &R) : Min(R.left, R.top), Max(R.right, R.bottom) {}
    operator RECT *() const { return (RECT *)this; }
    INT Width() const { return Max.X - Min.X; }
    INT Height() const { return Max.Y - Min.Y; }
};

// What a control calls when something happens to it.
class FDelegate {
public:
    virtual void operator()();

    void *TargetObject;
    void *TargetInvoke;
};

class WWindow;

// The object a window forwards its key and button messages to before handling them.
class FWindowSnoop {
public:
    virtual void VirtualSlot0(WWindow *Window, INT Char);
    virtual void VirtualSlot1(WWindow *Window, INT Key);
    virtual void VirtualSlot2(WWindow *Window, FPoint Location);
    virtual void VirtualSlot3(WWindow *Window, FPoint Location);
};

class WWindow {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void Show(UBOOL bShow);
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual LONG WndProc(UINT Message, UINT wParam, LONG lParam);
    virtual LONG VirtualSlot8(UINT Message, UINT wParam, LONG lParam);
    virtual UBOOL VirtualSlot9(UINT Message, UINT wParam, LONG lParam);
    virtual FString GetText();
    virtual void SetText(const TCHAR *Text);
    virtual INT GetLength();
    virtual void VirtualSlot13(HWND Sender, struct tagCOPYDATASTRUCT *Data);
    virtual void VirtualSlot14(HWND Other);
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
    virtual void VirtualSlot27(UBOOL bShow);
    virtual void VirtualSlot28();
    virtual UBOOL VirtualSlot29();
    virtual void VirtualSlot30(UINT wParam, LONG lParam);
    virtual void VirtualSlot31(UINT wParam, LONG lParam);
    virtual void VirtualSlot32(UINT wParam, LONG lParam);
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void DrawItem(DRAWITEMSTRUCT *Info);
    virtual void VirtualSlot36(struct tagMEASUREITEMSTRUCT *Info);
    virtual void VirtualSlot37();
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
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual UBOOL VirtualSlot54();
    virtual UBOOL CloseWindow();
    virtual void OnDestroy();
    virtual void DrawEdges(HDC DC, RECT *Rect, UBOOL bRaised);

    HWND hWnd;
    DWORD unk_8;
    _WORD ControlId;
    _WORD unk_e;
    BITFIELD unk_10 : 1;
    BITFIELD bMdiChild : 1;
    WWindow *OwnerWindow;
    DWORD unk_18;
    FWindowSnoop *Snoop;
    TArray<WWindow *> Controls;
    UBOOL bShown;
    UINT unk_30;
    LONG unk_34;
    LONG unk_38;

    operator HWND() const { return hWnd; }
    FRect GetWindowRect(UBOOL bConvert = 1);
    void PerformCreateWindowEx(DWORD ExStyle, const TCHAR *WindowName, DWORD Style, INT X, INT Y,
        INT Width, INT Height, HWND Parent, HMENU Menu, HINSTANCE Instance);
    FPoint ScreenToClient(const FPoint &InP)
    {
        POINT P;
        P.x = InP.X;
        P.y = InP.Y;
        ::ScreenToClient(hWnd, &P);
        return FPoint(P.x, P.y);
    }
    FPoint GetCursorPos()
    {
        FPoint Mouse;
        ::GetCursorPos((POINT *)&Mouse);
        return ScreenToClient(Mouse);
    }
    // Gives the window a new size where it stands.
    void Resize(INT Width, INT Height, UBOOL bRepaint)
    {
        FRect Rect = GetWindowRect();
        ::MoveWindow(*this, Rect.Min.X, Rect.Min.Y, Width, Height, bRepaint);
    }
};

// A window of a system window class.
class WControl : public WWindow {
public:
    WNDPROC WindowDefWndProc;
};

class WButton : public WControl {
public:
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
};

class WCoolButton : public WButton {
public:
    virtual void OnDestroy();
    static WCoolButton *Highlighted;
};

class WComboBox : public WControl {
public:
    virtual LONG WndProc(UINT Message, UINT wParam, LONG lParam);
    virtual UBOOL VirtualSlot9(UINT Message, UINT wParam, LONG lParam);
    virtual void AddString(const TCHAR *Text);
    virtual FString GetString(INT Index);
    virtual INT GetCount();
    virtual void SelectText(const TCHAR *Text);
    virtual void SetCurrent(INT Index);
    virtual INT GetCurrent();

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
};

class WTrackBar : public WControl {
public:
    virtual UBOOL VirtualSlot9(UINT Message, UINT wParam, LONG lParam);

    UBOOL ManualTicks;
    FDelegate ThumbTrackDelegate;
    FDelegate ThumbPositionDelegate;
};

class WEdit : public WControl {
public:
    virtual UBOOL VirtualSlot9(UINT Message, UINT wParam, LONG lParam);

    void ReplaceSelection(const TCHAR *Text);

    FDelegate ChangeDelegate;
    FDelegate KillFocusDelegate;
};

// guess: WListBox and its item box, which share these functions.
class WListBox : public WControl {
public:
    virtual UBOOL VirtualSlot9(UINT Message, UINT wParam, LONG lParam);
    virtual void OnRightButtonDown();

    INT SetCurrent(INT Index, UBOOL bScrollIntoView);
    // The entry under a point, or -1.
    INT FindItemAt(FPoint Point)
    {
        DWORD Result = SendMessageX(*this, LB_ITEMFROMPOINT, 0, MAKELONG(Point.X, Point.Y));
        return HIWORD(Result) ? -1 : LOWORD(Result);
    }

    FDelegate DoubleClickDelegate;
    FDelegate SelectionChangeDelegate;
    FDelegate SelectionCancelDelegate;
    FDelegate SetFocusDelegate;
    FDelegate KillFocusDelegate;
    FDelegate RightClickDelegate;
    UBOOL bMultiSelect;
};

#endif // VERSUS_WINDOW_CONTROL_EVENTS_H
