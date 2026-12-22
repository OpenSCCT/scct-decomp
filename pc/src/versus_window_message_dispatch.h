// versus_window_message_dispatch.h -- WWindow as its window procedure uses it
//
// The Window package registers WWindow::StaticProc as the procedure of every window class
// (versus_window_registration.cpp). The members below are the ones the message dispatcher at
// file offset 0x214a20 reads; every name of a member or a virtual function here is ours, taken
// from how the code uses it. The WWindow vtable holds Show in slot 2, the window procedure in
// slot 7 directly before the default procedure, GetText in slot 10, SetText in slot 11 and
// CloseWindow in slot 55;
// the other virtual functions are not identified and keep their slot numbers.
#ifndef VERSUS_WINDOW_MESSAGE_DISPATCH_H
#define VERSUS_WINDOW_MESSAGE_DISPATCH_H

#include "versus_build.h"
#include "unreal_types.h"
#include "windows_dispatch_types.h"
#include "versus_stats_arrays.h"

#define WM_CREATE 0x0001
#define WM_DESTROY 0x0002
#define WM_MOVE 0x0003
#define WM_SIZE 0x0005
#define WM_ACTIVATE 0x0006
#define WM_SETFOCUS 0x0007
#define WM_KILLFOCUS 0x0008
#define WM_PAINT 0x000f
#define WM_CLOSE 0x0010
#define WM_ERASEBKGND 0x0014
#define WM_SHOWWINDOW 0x0018
#define WM_ACTIVATEAPP 0x001c
#define WM_SETCURSOR 0x0020
#define WM_DRAWITEM 0x002b
#define WM_MEASUREITEM 0x002c
#define WM_WINDOWPOSCHANGING 0x0046
#define WM_COPYDATA 0x004a
#define WM_NOTIFY 0x004e
#define WM_NCACTIVATE 0x0086
#define WM_KEYDOWN 0x0100
#define WM_KEYUP 0x0101
#define WM_CHAR 0x0102
#define WM_INITDIALOG 0x0110
#define WM_COMMAND 0x0111
#define WM_SYSCOMMAND 0x0112
#define WM_TIMER 0x0113
#define WM_HSCROLL 0x0114
#define WM_VSCROLL 0x0115
#define WM_ENTERIDLE 0x0121
#define WM_MOUSEMOVE 0x0200
#define WM_LBUTTONDOWN 0x0201
#define WM_LBUTTONUP 0x0202
#define WM_LBUTTONDBLCLK 0x0203
#define WM_RBUTTONDOWN 0x0204
#define WM_RBUTTONUP 0x0205
#define WM_RBUTTONDBLCLK 0x0206
#define WM_MBUTTONDBLCLK 0x0209
#define WM_CAPTURECHANGED 0x0215
#define WM_MDIACTIVATE 0x0222
#define WM_CUT 0x0300
#define WM_COPY 0x0301
#define WM_PASTE 0x0302
#define WM_UNDO 0x0304

#define WM_SETTEXT 0x000c
#define WM_GETTEXT 0x000d
#define WM_MDIDESTROY 0x0221
#define SW_HIDE 0
#define SW_SHOW 5
#define SW_RESTORE 9

// The executable makes only the wide call of each pair. All it shows of the other half is the ebp
// frame that an _alloca leaves in the calling function, so that half is a guess. No evidence is on
// file for the names GUnicodeOS, winGetSizeANSI, winToANSI, TCHAR_TO_ANSI and TCHAR_CALL_OS.
#define GUnicodeOS 1
INT winGetSizeANSI(const TCHAR *Source);
ANSICHAR *winToANSI(ANSICHAR *Dest, const TCHAR *Source, INT Count);
#define TCHAR_TO_ANSI(str) \
    winToANSI((ANSICHAR *)_alloca(winGetSizeANSI(str)), str, winGetSizeANSI(str))
#define TCHAR_CALL_OS(funcW, funcA) (GUnicodeOS ? (funcW) : (funcA))

// Stack storage that lasts until the calling function returns.
#define appAlloca(size) ((size == 0) ? 0 : _alloca((size + 7) & ~7))

#define LOWORD(Value) ((_WORD)(Value))
#define HIWORD(Value) ((_WORD)(((DWORD)(Value) >> 16) & 0xffff))

struct tagDRAWITEMSTRUCT {
    UINT CtlType, CtlID, itemID, itemAction, itemState;
    HWND hwndItem;
};
typedef tagDRAWITEMSTRUCT DRAWITEMSTRUCT;
struct tagMEASUREITEMSTRUCT {
    UINT CtlType, CtlID, itemID, itemWidth, itemHeight;
};
typedef tagMEASUREITEMSTRUCT MEASUREITEMSTRUCT;
struct tagWINDOWPOS {
    HWND hwnd, hwndInsertAfter;
    INT x, y, cx, cy;
    UINT flags;
};
typedef tagWINDOWPOS WINDOWPOS;
struct tagCOPYDATASTRUCT;
typedef tagCOPYDATASTRUCT COPYDATASTRUCT;

extern "C" {
__declspec(dllimport) HWND __stdcall GetForegroundWindow();
__declspec(dllimport) DWORD __stdcall GetWindowThreadProcessId(HWND Window, DWORD *ProcessId);
__declspec(dllimport) DWORD __stdcall GetCurrentProcessId();
__declspec(dllimport) BOOL __stdcall IsWindow(HWND Window);
__declspec(dllimport) BOOL __stdcall IsIconic(HWND Window);
__declspec(dllimport) BOOL __stdcall ShowWindow(HWND Window, INT Command);
__declspec(dllimport) BOOL __stdcall DestroyWindow(HWND Window);
struct tagRECT;
__declspec(dllimport) BOOL __stdcall InvalidateRect(HWND Window, const tagRECT *Rect, BOOL Erase);
void *__cdecl _alloca(unsigned int Size);
}
__declspec(dllimport) LONG __stdcall SendMessageX(HWND Window, UINT Message, UINT wParam,
    LONG lParam);
__declspec(dllimport) INT __stdcall DialogBoxParamX(HINSTANCE Instance, const TCHAR *Template,
    HWND Parent, DLGPROC Procedure, LONG Param);
__declspec(dllimport) LONG __stdcall CallWindowProcX(WNDPROC Procedure, HWND Window, UINT Message,
    UINT wParam, LONG lParam);

struct FPoint {
    INT X, Y;
    FPoint(INT InX, INT InY) : X(InX), Y(InY) {}
    INT &operator()(INT i) { return (&X)[i]; }
};

struct FRect {
    FPoint Min, Max;
};

template<class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}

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
    virtual INT VirtualSlot12();
    virtual void VirtualSlot13(HWND Sender, COPYDATASTRUCT *Data);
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
    virtual void VirtualSlot35(DRAWITEMSTRUCT *Info);
    virtual void VirtualSlot36(MEASUREITEMSTRUCT *Info);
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
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual UBOOL VirtualSlot54();
    virtual UBOOL CloseWindow();
    virtual void VirtualSlot56();

    HWND hWnd;
    DWORD unk_8;
    _WORD ControlId;
    _WORD unk_e;
    BITFIELD unk_10 : 1;
    BITFIELD bMdiChild : 1;        // guess: such a window leaves application activation alone
    WWindow *OwnerWindow;
    DWORD unk_18;
    FWindowSnoop *Snoop;
    TArray<WWindow *> Controls;
    UBOOL bShown;
    UINT LastwParam;
    LONG LastlParam;
    LONG unk_38;

    static INT ModalCount;
    static LRESULT __stdcall StaticProc(HWND Window, UINT Msg, WPARAM WParam, LPARAM LParam);
};

// A window of a system window class: unhandled messages end in that class's own procedure.
class WControl : public WWindow {
public:
    virtual LONG VirtualSlot8(UINT Message, UINT wParam, LONG lParam);

    WNDPROC WindowDefWndProc;
};

// guess: WDragInterceptor, the window that tracks the mouse while a splitter or column edge is
// dragged; it is one of the classes versus_window_registration.cpp registers, and nothing in the
// image names this vtable.
class WDragInterceptor : public WWindow {
public:
    virtual void VirtualSlot45(DWORD Flags, FPoint Location);
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59(HANDLE unk);

    FPoint OldMouseLocation;
    FPoint DragIndices;
    FPoint DragPos;
    FPoint unk_54;
    FPoint unk_5c;
    FRect DragClamp;
};

// Every window that exists; the name is ours.
extern TArray<WWindow *> GWindows;

// guess: WDialog, a window made from a dialog template of the module's resources.
class WDialog : public WWindow {
public:
    virtual void VirtualSlot57();
    virtual INT VirtualSlot58(HINSTANCE Instance);
};

// guess: WProperties, the property list window, one of the classes
// versus_window_registration.cpp registers. Only the window handle at offset 0x48 is known.
class WProperties : public WWindow {
public:
    virtual void VirtualSlot16(DWORD Flags, INT Width, INT Height);
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61(UBOOL unk);

    DWORD unk_3c;
    DWORD unk_40;
    DWORD unk_44;
    HWND ListWindow;
};

// Only the two notifications the focus helpers send are used here.
class UClient {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
};
extern UClient *GClient;

#endif // VERSUS_WINDOW_MESSAGE_DISPATCH_H
