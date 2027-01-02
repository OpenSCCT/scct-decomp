// driver_api.h -- the functions of Windows that only the driver of the window needs: keys, mouse, hot keys,
// settings of the system
#ifndef CAMPAIGN_WINDRV_DRIVER_API_H
#define CAMPAIGN_WINDRV_DRIVER_API_H

#include "../window/window_api.h"
#include "../core/windows_api.h"

#define CS_OWNDC 0x0020
#define IDC_ARROW MAKEINTRESOURCE(32512)
#define IDC_WAIT MAKEINTRESOURCE(32514)
#define IDC_CROSS MAKEINTRESOURCE(32515)
#define IDC_SIZENWSE MAKEINTRESOURCE(32642)
#define IDC_SIZENESW MAKEINTRESOURCE(32643)
#define IDC_SIZEWE MAKEINTRESOURCE(32644)
#define IDC_SIZENS MAKEINTRESOURCE(32645)
#define IDC_SIZEALL MAKEINTRESOURCE(32646)
#define WS_POPUP 0x80000000
#define WS_CAPTION 0x00c00000
#define WS_SYSMENU 0x00080000
#define WS_THICKFRAME 0x00040000
#define WS_EX_APPWINDOW 0x00040000
#define BITSPIXEL 12
#define WM_CREATE 0x0001
#define WM_DESTROY 0x0002
#define WM_SIZE 0x0005
#define WM_ACTIVATE 0x0006
#define WM_SETFOCUS 0x0007
#define WM_KILLFOCUS 0x0008
#define WM_PAINT 0x000f
#define WM_ERASEBKGND 0x0014
#define WM_ACTIVATEAPP 0x001c
#define WM_CANCELMODE 0x001f
#define WM_SETCURSOR 0x0020
#define WM_MOUSEACTIVATE 0x0021
#define WM_POWER 0x0048
#define WM_DISPLAYCHANGE 0x007e
#define WM_KEYUP 0x0101
#define WM_SYSKEYDOWN 0x0104
#define WM_SYSKEYUP 0x0105
#define WM_SYSCHAR 0x0106
#define WM_SYSCOMMAND 0x0112
#define WM_LBUTTONDOWN 0x0201
#define WM_LBUTTONUP 0x0202
#define WM_LBUTTONDBLCLK 0x0203
#define WM_RBUTTONDOWN 0x0204
#define WM_RBUTTONUP 0x0205
#define WM_MBUTTONDOWN 0x0207
#define WM_MBUTTONUP 0x0208
#define WM_MOUSEWHEEL 0x020a
#define WM_XBUTTONDOWN 0x020b
#define WM_XBUTTONUP 0x020c
#define WM_ENTERMENULOOP 0x0211
#define WM_EXITMENULOOP 0x0212
#define WM_ENTERSIZEMOVE 0x0231
#define WM_EXITSIZEMOVE 0x0232
#define WM_HOTKEY 0x0312
#define SIZE_RESTORED 0
#define SIZE_MINIMIZED 1
#define SIZE_MAXIMIZED 2
#define SW_SHOWMINNOACTIVE 7
#define SC_SIZE 0xf000
#define SC_MOVE 0xf010
#define SC_MAXIMIZE 0xf030
#define SC_NEXTWINDOW 0xf040
#define SC_PREVWINDOW 0xf050
#define SC_CLOSE 0xf060
#define SC_KEYMENU 0xf100
#define SC_TASKLIST 0xf130
#define SC_SCREENSAVE 0xf140
#define SC_HOTKEY 0xf150
#define SC_MONITORPOWER 0xf170
#define MAKELONG(Low, High) ((LONG)((_WORD)(Low) | (DWORD)(_WORD)(High) << 16))
#define SWP_FRAMECHANGED 0x0020
#define MOD_ALT 1
#define MOD_CONTROL 2
#define VK_TAB 0x09
#define VK_ESCAPE 0x1b
#define SWP_NOACTIVATE 0x0010
#define SW_SHOW 5
#define SW_HIDE 0
#define GWL_STYLE (-16)
#define WM_CHAR 0x0102
#define PM_REMOVE 1
#define WM_KEYFIRST 0x0100
#define WM_KEYLAST 0x0108
#define WM_MOUSEFIRST 0x0200
#define WM_MOUSEMOVE 0x0200
#define WM_MOUSELAST 0x0209

// How the keyboard helps people who can press only one key at a time.
struct FAccessibilityKeys {                     // STICKYKEYS and TOGGLEKEYS of Windows
    UINT  Size;
    DWORD Flags;
};
struct FAccessibilityFilter {                   // FILTERKEYS of Windows
    UINT  Size;
    DWORD Flags;
    DWORD WaitTime;
    DWORD DelayTime;
    DWORD RepeatTime;
    DWORD BounceTime;
};

extern "C" {
__declspec(dllimport) BOOL __stdcall AdjustWindowRect(RECT *, DWORD, BOOL);
__declspec(dllimport) BOOL __stdcall AttachThreadInput(DWORD, DWORD, BOOL);
__declspec(dllimport) BOOL __stdcall EnableWindow(HWND, BOOL);
__declspec(dllimport) SHORT __stdcall GetAsyncKeyState(int);
__declspec(dllimport) DWORD __stdcall GetCurrentThreadId();
__declspec(dllimport) BOOL __stdcall ValidateRect(HWND, const RECT *);
__declspec(dllimport) HWND __stdcall SetParent(HWND, HWND);
__declspec(dllimport) LONG __stdcall GetMessageTime();
__declspec(dllimport) BOOL __stdcall TranslateMessage(const MSG *);
__declspec(dllimport) LRESULT __stdcall DispatchMessageA(const MSG *);
__declspec(dllimport) LRESULT __stdcall DispatchMessageW(const MSG *);
struct HIMC__;
HIMC__ *__stdcall ImmAssociateContext(HWND, HIMC__ *);
__declspec(dllimport) BOOL __stdcall SetKeyboardState(BYTE *);
__declspec(dllimport) HWND __stdcall GetDesktopWindow();
__declspec(dllimport) int __stdcall GetDeviceCaps(HDC, int);
__declspec(dllimport) HWND __stdcall GetFocus();
__declspec(dllimport) ATOM __stdcall GlobalAddAtomW(LPCWSTR);
__declspec(dllimport) int __stdcall MapWindowPoints(HWND, HWND, POINT *, UINT);
__declspec(dllimport) BOOL __stdcall PeekMessageA(MSG *, HWND, UINT, UINT, UINT);
__declspec(dllimport) BOOL __stdcall PeekMessageW(MSG *, HWND, UINT, UINT, UINT);
__declspec(dllimport) BOOL __stdcall RegisterHotKey(HWND, int, UINT, UINT);
__declspec(dllimport) HWND __stdcall SetActiveWindow(HWND);
__declspec(dllimport) BOOL __stdcall SetCursorPos(int, int);
__declspec(dllimport) BOOL __stdcall SetMenu(HWND, HMENU);
__declspec(dllimport) int __stdcall ShowCursor(BOOL);
__declspec(dllimport) BOOL __stdcall SystemParametersInfoW(UINT, UINT, LPVOID, UINT);
__declspec(dllimport) BOOL __stdcall UnregisterHotKey(HWND, int);
}

#define DispatchMessageX(Message) WINDOW_CALL(DispatchMessageW(Message), DispatchMessageA(Message))
#define PeekMessageX(Message, Window, First, Last, Remove) \
    WINDOW_CALL(PeekMessageW(Message, Window, First, Last, Remove), PeekMessageA(Message, Window, First, Last, Remove))

#endif // CAMPAIGN_WINDRV_DRIVER_API_H
