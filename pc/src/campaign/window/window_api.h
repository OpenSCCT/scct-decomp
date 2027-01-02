// window_api.h -- the types, constants and functions of Windows that the windows and their drawing need,
// named by the import table
#ifndef CAMPAIGN_WINDOW_WINDOW_API_H
#define CAMPAIGN_WINDOW_WINDOW_API_H

#include "../core/platform_windows.h"
#include "../lib/win32/user32.h"
#include "../lib/win32/gdi32.h"

typedef UINT WPARAM;
typedef LONG LPARAM;
typedef LONG LRESULT;
typedef WORD ATOM;
typedef short SHORT;
typedef DWORD COLORREF;
typedef struct HDC__ *HDC;
typedef struct HICON__ *HICON;
typedef HICON HCURSOR;
typedef struct HBRUSH__ *HBRUSH;
typedef struct HBITMAP__ *HBITMAP;
typedef struct HPEN__ *HPEN;
typedef struct HRSRC__ *HRSRC;
typedef HANDLE HGLOBAL;
typedef HANDLE HGDIOBJ;
typedef HANDLE HFONT;
typedef HANDLE HDWP;
typedef int (__stdcall *FARPROC)();
typedef int (__stdcall *DLGPROC)(HWND, UINT, WPARAM, LPARAM);
typedef DWORD (__stdcall *THREADPROC)(LPVOID);

struct tagPOINT {
    LONG x, y;
};
typedef struct tagPOINT POINT;

struct tagSIZE {
    LONG cx, cy;
};
typedef tagSIZE SIZE;

struct tagMSG {
    HWND hwnd;
    UINT message;
    WPARAM wParam;
    LPARAM lParam;
    DWORD time;
    POINT pt;
};
typedef tagMSG MSG;

struct tagNMHDR {
    HWND hwndFrom;
    UINT idFrom;
    INT code;
};
typedef tagNMHDR NMHDR;

struct tagDRAWITEMSTRUCT {
    UINT CtlType, CtlID, itemID, itemAction, itemState;
    HWND hwndItem;
    HDC hDC;
    RECT rcItem;
    DWORD itemData;
};
typedef tagDRAWITEMSTRUCT DRAWITEMSTRUCT;

struct tagMEASUREITEMSTRUCT {
    UINT CtlType, CtlID, itemID, itemWidth, itemHeight;
    DWORD itemData;
};
typedef tagMEASUREITEMSTRUCT MEASUREITEMSTRUCT;

struct tagCOPYDATASTRUCT {
    DWORD dwData;
    DWORD cbData;
    LPVOID lpData;
};
typedef tagCOPYDATASTRUCT COPYDATASTRUCT;

struct tagPAINTSTRUCT {
    HDC hdc;
    BOOL fErase;
    RECT rcPaint;
    BOOL fRestore;
    BOOL fIncUpdate;
    BYTE rgbReserved[32];
};
typedef tagPAINTSTRUCT PAINTSTRUCT;

struct tagBITMAP {
    LONG bmType;
    LONG bmWidth;
    LONG bmHeight;
    LONG bmWidthBytes;
    WORD bmPlanes;
    WORD bmBitsPixel;
    LPVOID bmBits;
};
typedef tagBITMAP BITMAP;

struct tagWNDCLASSEXA {
    UINT cbSize;
    UINT style;
    WNDPROC lpfnWndProc;
    int cbClsExtra;
    int cbWndExtra;
    HINSTANCE hInstance;
    HICON hIcon;
    HCURSOR hCursor;
    HBRUSH hbrBackground;
    LPCSTR lpszMenuName;
    LPCSTR lpszClassName;
    HICON hIconSm;
};
typedef tagWNDCLASSEXA WNDCLASSEXA;

struct tagWNDCLASSEXW {
    UINT cbSize;
    UINT style;
    WNDPROC lpfnWndProc;
    int cbClsExtra;
    int cbWndExtra;
    HINSTANCE hInstance;
    HICON hIcon;
    HCURSOR hCursor;
    HBRUSH hbrBackground;
    LPCWSTR lpszMenuName;
    LPCWSTR lpszClassName;
    HICON hIconSm;
};
typedef tagWNDCLASSEXW WNDCLASSEXW;

struct tagMENUITEMINFOA {
    UINT cbSize, fMask, fType, fState, wID;
    HMENU hSubMenu;
    HBITMAP hbmpChecked, hbmpUnchecked;
    DWORD dwItemData;
    LPSTR dwTypeData;
    UINT cch;
    HBITMAP hbmpItem;
};
typedef tagMENUITEMINFOA MENUITEMINFOA;

struct tagMENUITEMINFOW {
    UINT cbSize, fMask, fType, fState, wID;
    HMENU hSubMenu;
    HBITMAP hbmpChecked, hbmpUnchecked;
    DWORD dwItemData;
    WCHAR *dwTypeData;
    UINT cch;
    HBITMAP hbmpItem;
};
typedef tagMENUITEMINFOW MENUITEMINFOW;

// An icon in the notification area. Windows of the time also knew shorter forms.
struct _NOTIFYICONDATAA {
    DWORD cbSize;
    HWND hWnd;
    UINT uID, uFlags, uCallbackMessage;
    HICON hIcon;
    ANSICHAR szTip[128];
    DWORD dwState, dwStateMask;
    ANSICHAR szInfo[256];
    UINT uTimeout;
    ANSICHAR szInfoTitle[64];
    DWORD dwInfoFlags;
};
typedef _NOTIFYICONDATAA NOTIFYICONDATAA;

struct _NOTIFYICONDATAW {
    DWORD cbSize;
    HWND hWnd;
    UINT uID, uFlags, uCallbackMessage;
    HICON hIcon;
    WCHAR szTip[128];
    DWORD dwState, dwStateMask;
    WCHAR szInfo[256];
    UINT uTimeout;
    WCHAR szInfoTitle[64];
    DWORD dwInfoFlags;
};
typedef _NOTIFYICONDATAW NOTIFYICONDATAW;

struct tagDRAWTEXTPARAMS;
struct tagBITMAPINFOHEADER;
struct tagBITMAPINFO;

#define SW_SHOWNOACTIVATE 4
#define BS_AUTOCHECKBOX 0x0003
#define BS_GROUPBOX 0x0007
#define BS_OWNERDRAW 0x000b
#define BS_BITMAP 0x0080
#define WM_COMMAND 0x0111
#define WM_KEYDOWN 0x0100
#define WM_SETREDRAW 0x000b
#define WM_SETTEXT 0x000c
#define WM_SETFONT 0x0030
#define WM_GETFONT 0x0031
#define WM_USER 0x0400
#define EM_GETSEL 0x00b0
#define EM_SETSEL 0x00b1
#define EM_SCROLLCARET 0x00b7
#define EM_GETMODIFY 0x00b8
#define EM_SETMODIFY 0x00b9
#define EM_REPLACESEL 0x00c2
#define EM_LIMITTEXT 0x00c5
#define CB_ADDSTRING 0x0143
#define CB_DELETESTRING 0x0144
#define CB_GETCOUNT 0x0146
#define CB_GETCURSEL 0x0147
#define CB_GETLBTEXT 0x0148
#define CB_GETLBTEXTLEN 0x0149
#define CB_RESETCONTENT 0x014b
#define CB_FINDSTRING 0x014c
#define CB_SELECTSTRING 0x014d
#define CB_SETCURSEL 0x014e
#define CB_FINDSTRINGEXACT 0x0158
#define LB_ADDSTRING 0x0180
#define LB_INSERTSTRING 0x0181
#define LB_DELETESTRING 0x0182
#define LB_SELITEMRANGEEX 0x0183
#define LB_RESETCONTENT 0x0184
#define LB_SETSEL 0x0185
#define LB_SETCURSEL 0x0186
#define LB_GETSEL 0x0187
#define LB_GETCURSEL 0x0188
#define LB_GETTEXT 0x0189
#define LB_GETTEXTLEN 0x018a
#define LB_GETCOUNT 0x018b
#define LB_SELECTSTRING 0x018c
#define LB_GETTOPINDEX 0x018e
#define LB_FINDSTRING 0x018f
#define LB_GETSELCOUNT 0x0190
#define LB_GETSELITEMS 0x0191
#define LB_SETTOPINDEX 0x0197
#define LB_GETITEMRECT 0x0198
#define LB_GETITEMDATA 0x0199
#define LB_SETITEMDATA 0x019a
#define LB_SETCARETINDEX 0x019e
#define LB_GETCARETINDEX 0x019f
#define LB_SETITEMHEIGHT 0x01a0
#define LB_GETITEMHEIGHT 0x01a1
#define LB_FINDSTRINGEXACT 0x01a2
#define LB_ITEMFROMPOINT 0x01a9
#define TBM_GETPOS 0x0400
#define TBM_SETPOS 0x0405
#define TBM_SETRANGE 0x0406
#define TBM_SETTICFREQ 0x0414
#define DEFAULT_GUI_FONT 17
#define ANSI_FIXED_FONT 11
#define TRANSPARENT 1
#define OPAQUE 2
#define SRCCOPY 0x00cc0020
#define PS_SOLID 0
#define COLOR_BTNFACE 15
#define EDGE_RAISED 5
#define EDGE_SUNKEN 10
#define BF_RECT 15
#define ODS_SELECTED 1
#define WS_CHILD 0x40000000
#define WS_VISIBLE 0x10000000
#define WS_VSCROLL 0x00200000
#define WS_BORDER 0x00800000
#define WS_CLIPSIBLINGS 0x04000000
#define WS_CLIPCHILDREN 0x02000000
#define WS_EX_CLIENTEDGE 0x00000200
#define WS_EX_TOOLWINDOW 0x00000080
#define CBS_DROPDOWNLIST 0x0003
#define CBS_SORT 0x0100
#define CS_DBLCLKS 0x0008
#define IMAGE_ICON 1

extern "C" {
__declspec(dllimport) HDC __stdcall BeginPaint(HWND, PAINTSTRUCT *);
__declspec(dllimport) BOOL __stdcall EndPaint(HWND, const PAINTSTRUCT *);
__declspec(dllimport) BOOL __stdcall GetClientRect(HWND, RECT *);
__declspec(dllimport) BOOL __stdcall GetWindowRect(HWND, RECT *);
__declspec(dllimport) BOOL __stdcall GetUpdateRect(HWND, RECT *, BOOL);
__declspec(dllimport) int __stdcall FillRect(HDC, const RECT *, HBRUSH);
__declspec(dllimport) BOOL __stdcall DrawEdge(HDC, RECT *, UINT, UINT);
__declspec(dllimport) BOOL __stdcall DrawFocusRect(HDC, const RECT *);
__declspec(dllimport) HBRUSH __stdcall GetSysColorBrush(int);
__declspec(dllimport) DWORD __stdcall GetSysColor(int);
__declspec(dllimport) BOOL __stdcall GetCursorPos(POINT *);
__declspec(dllimport) BOOL __stdcall ScreenToClient(HWND, POINT *);
__declspec(dllimport) BOOL __stdcall ClientToScreen(HWND, POINT *);
__declspec(dllimport) BOOL __stdcall ClipCursor(const RECT *);
__declspec(dllimport) BOOL __stdcall AdjustWindowRect(RECT *, DWORD, BOOL);
__declspec(dllimport) BOOL __stdcall MoveWindow(HWND, int, int, int, int, BOOL);
__declspec(dllimport) BOOL __stdcall ShowWindow(HWND, int);
__declspec(dllimport) BOOL __stdcall UpdateWindow(HWND);
__declspec(dllimport) BOOL __stdcall DestroyWindow(HWND);
__declspec(dllimport) BOOL __stdcall IsIconic(HWND);
__declspec(dllimport) BOOL __stdcall IsZoomed(HWND);
__declspec(dllimport) BOOL __stdcall IsWindowEnabled(HWND);
__declspec(dllimport) HWND __stdcall SetFocus(HWND);
__declspec(dllimport) HWND __stdcall SetCapture(HWND);
__declspec(dllimport) HWND __stdcall GetCapture();
__declspec(dllimport) BOOL __stdcall ReleaseCapture();
__declspec(dllimport) HWND __stdcall GetParent(HWND);
__declspec(dllimport) HWND __stdcall GetWindow(HWND, UINT);
__declspec(dllimport) HWND __stdcall GetDlgItem(HWND, int);
__declspec(dllimport) int __stdcall GetDlgCtrlID(HWND);
__declspec(dllimport) HWND __stdcall GetForegroundWindow();
__declspec(dllimport) BOOL __stdcall SetForegroundWindow(HWND);
__declspec(dllimport) DWORD __stdcall GetWindowThreadProcessId(HWND, LPDWORD);
__declspec(dllimport) HDC __stdcall GetDC(HWND);
__declspec(dllimport) int __stdcall ReleaseDC(HWND, HDC);
__declspec(dllimport) HDWP __stdcall BeginDeferWindowPos(int);
__declspec(dllimport) BOOL __stdcall EndDeferWindowPos(HDWP);
__declspec(dllimport) HCURSOR __stdcall SetCursor(HCURSOR);
__declspec(dllimport) HCURSOR __stdcall LoadCursorA(HINSTANCE, LPCSTR);
__declspec(dllimport) HCURSOR __stdcall LoadCursorW(HINSTANCE, LPCWSTR);
__declspec(dllimport) HICON __stdcall LoadIconA(HINSTANCE, LPCSTR);
__declspec(dllimport) HICON __stdcall LoadIconW(HINSTANCE, LPCWSTR);
__declspec(dllimport) int __stdcall GetSystemMetrics(int);
__declspec(dllimport) SHORT __stdcall GetKeyState(int);
__declspec(dllimport) BOOL __stdcall EndDialog(HWND, int);
__declspec(dllimport) int __stdcall GetWindowTextA(HWND, LPSTR, int);
__declspec(dllimport) int __stdcall GetWindowTextW(HWND, WCHAR *, int);
__declspec(dllimport) int __stdcall DrawTextA(HDC, LPCSTR, int, RECT *, UINT);
__declspec(dllimport) int __stdcall DrawTextW(HDC, LPCWSTR, int, RECT *, UINT);
__declspec(dllimport) int __stdcall DrawTextExA(HDC, LPSTR, int, RECT *, UINT, tagDRAWTEXTPARAMS *);
__declspec(dllimport) int __stdcall DrawTextExW(HDC, WCHAR *, int, RECT *, UINT, tagDRAWTEXTPARAMS *);
__declspec(dllimport) LONG __stdcall GetWindowLongA(HWND, int);
__declspec(dllimport) LONG __stdcall GetWindowLongW(HWND, int);
__declspec(dllimport) LONG __stdcall SetWindowLongA(HWND, int, LONG);
__declspec(dllimport) LONG __stdcall SetWindowLongW(HWND, int, LONG);
__declspec(dllimport) BOOL __stdcall PostMessageA(HWND, UINT, WPARAM, LPARAM);
__declspec(dllimport) BOOL __stdcall PostMessageW(HWND, UINT, WPARAM, LPARAM);
__declspec(dllimport) LRESULT __stdcall DefWindowProcA(HWND, UINT, WPARAM, LPARAM);
__declspec(dllimport) LRESULT __stdcall DefWindowProcW(HWND, UINT, WPARAM, LPARAM);
__declspec(dllimport) LRESULT __stdcall DefMDIChildProcA(HWND, UINT, WPARAM, LPARAM);
__declspec(dllimport) LRESULT __stdcall DefMDIChildProcW(HWND, UINT, WPARAM, LPARAM);
__declspec(dllimport) UINT __stdcall RegisterWindowMessageA(LPCSTR);
__declspec(dllimport) UINT __stdcall RegisterWindowMessageW(LPCWSTR);
__declspec(dllimport) ATOM __stdcall RegisterClassExA(const WNDCLASSEXA *);
__declspec(dllimport) ATOM __stdcall RegisterClassExW(const WNDCLASSEXW *);
__declspec(dllimport) BOOL __stdcall GetClassInfoExA(HINSTANCE, LPCSTR, WNDCLASSEXA *);
__declspec(dllimport) BOOL __stdcall GetClassInfoExW(HINSTANCE, LPCWSTR, WNDCLASSEXW *);
__declspec(dllimport) HWND __stdcall CreateWindowExA(DWORD, LPCSTR, LPCSTR, DWORD, int, int, int, int, HWND,
    HMENU, HINSTANCE, LPVOID);
__declspec(dllimport) HWND __stdcall CreateWindowExW(DWORD, LPCWSTR, LPCWSTR, DWORD, int, int, int, int,
    HWND, HMENU, HINSTANCE, LPVOID);
__declspec(dllimport) HWND __stdcall CreateDialogParamA(HINSTANCE, LPCSTR, HWND, DLGPROC, LPARAM);
__declspec(dllimport) HWND __stdcall CreateDialogParamW(HINSTANCE, LPCWSTR, HWND, DLGPROC, LPARAM);
__declspec(dllimport) HWND __stdcall CreateDialogIndirectParamA(HINSTANCE, LPCVOID, HWND, DLGPROC, LPARAM);
__declspec(dllimport) int __stdcall DialogBoxParamA(HINSTANCE, LPCSTR, HWND, DLGPROC, LPARAM);
__declspec(dllimport) int __stdcall DialogBoxParamW(HINSTANCE, LPCWSTR, HWND, DLGPROC, LPARAM);
__declspec(dllimport) HMENU __stdcall LoadMenuA(HINSTANCE, LPCSTR);
__declspec(dllimport) HMENU __stdcall LoadMenuW(HINSTANCE, LPCWSTR);
__declspec(dllimport) HMENU __stdcall GetSubMenu(HMENU, int);
__declspec(dllimport) BOOL __stdcall TrackPopupMenu(HMENU, UINT, int, int, int, HWND, const RECT *);
__declspec(dllimport) int __stdcall GetMenuItemCount(HMENU);
__declspec(dllimport) BOOL __stdcall GetMenuItemInfoA(HMENU, UINT, BOOL, tagMENUITEMINFOA *);
__declspec(dllimport) BOOL __stdcall GetMenuItemInfoW(HMENU, UINT, BOOL, tagMENUITEMINFOW *);
__declspec(dllimport) BOOL __stdcall SetMenuItemInfoA(HMENU, UINT, BOOL, const tagMENUITEMINFOA *);
__declspec(dllimport) BOOL __stdcall SetMenuItemInfoW(HMENU, UINT, BOOL, const tagMENUITEMINFOW *);
__declspec(dllimport) BOOL __stdcall EnumChildWindows(HWND, int (__stdcall *)(HWND, LPARAM), LPARAM);
__declspec(dllimport) BOOL __stdcall Shell_NotifyIconA(DWORD, _NOTIFYICONDATAA *);
__declspec(dllimport) HGDIOBJ __stdcall GetStockObject(int);
__declspec(dllimport) HGDIOBJ __stdcall SelectObject(HDC, HGDIOBJ);
__declspec(dllimport) int __stdcall GetObjectA(HANDLE, int, LPVOID);
__declspec(dllimport) HDC __stdcall CreateCompatibleDC(HDC);
__declspec(dllimport) BOOL __stdcall DeleteDC(HDC);
__declspec(dllimport) BOOL __stdcall BitBlt(HDC, int, int, int, int, HDC, int, int, DWORD);
__declspec(dllimport) BOOL __stdcall PatBlt(HDC, int, int, int, int, DWORD);
__declspec(dllimport) BOOL __stdcall Rectangle(HDC, int, int, int, int);
__declspec(dllimport) BOOL __stdcall MoveToEx(HDC, int, int, POINT *);
__declspec(dllimport) BOOL __stdcall LineTo(HDC, int, int);
__declspec(dllimport) HPEN __stdcall CreatePen(int, int, COLORREF);
__declspec(dllimport) HBRUSH __stdcall CreateSolidBrush(COLORREF);
__declspec(dllimport) HBRUSH __stdcall CreatePatternBrush(HBITMAP);
__declspec(dllimport) HBITMAP __stdcall CreateBitmap(int, int, UINT, UINT, LPCVOID);
__declspec(dllimport) HBITMAP __stdcall CreateDIBitmap(HDC, const tagBITMAPINFOHEADER *, DWORD, LPCVOID,
    const tagBITMAPINFO *, UINT);
__declspec(dllimport) int __stdcall SetBkMode(HDC, int);
__declspec(dllimport) COLORREF __stdcall SetBkColor(HDC, COLORREF);
__declspec(dllimport) COLORREF __stdcall SetTextColor(HDC, COLORREF);
__declspec(dllimport) BOOL __stdcall ExtTextOutA(HDC, int, int, UINT, const RECT *, LPCSTR, UINT, const int *);
__declspec(dllimport) BOOL __stdcall TextOutA(HDC, int, int, LPCSTR, int);
__declspec(dllimport) BOOL __stdcall TextOutW(HDC, int, int, LPCWSTR, int);
__declspec(dllimport) BOOL __stdcall GetTextExtentPoint32A(HDC, LPCSTR, int, tagSIZE *);
__declspec(dllimport) BOOL __stdcall GetTextExtentPoint32W(HDC, LPCWSTR, int, tagSIZE *);
__declspec(dllimport) HMODULE __stdcall LoadLibraryA(LPCSTR);
__declspec(dllimport) HMODULE __stdcall LoadLibraryW(LPCWSTR);
__declspec(dllimport) HMODULE __stdcall GetModuleHandleW(LPCWSTR);
__declspec(dllimport) FARPROC __stdcall GetProcAddress(HMODULE, LPCSTR);
__declspec(dllimport) HRSRC __stdcall FindResourceA(HMODULE, LPCSTR, LPCSTR);
__declspec(dllimport) HGLOBAL __stdcall LoadResource(HMODULE, HRSRC);
__declspec(dllimport) LPVOID __stdcall LockResource(HGLOBAL);
__declspec(dllimport) HANDLE __stdcall CreateThread(SECURITY_ATTRIBUTES *, DWORD, THREADPROC, LPVOID, DWORD, LPDWORD);
__declspec(dllimport) DWORD __stdcall GetCurrentProcessId();
__declspec(dllimport) HINSTANCE __stdcall ShellExecuteA(HWND, LPCSTR, LPCSTR, LPCSTR, LPCSTR, int);
__declspec(dllimport) HINSTANCE __stdcall ShellExecuteW(HWND, LPCWSTR, LPCWSTR, LPCWSTR, LPCWSTR, int);
}

// A function of Windows in its wide form, or in the other where Windows has only that.
#define WINDOW_CALL(FuncW, FuncA) (GUnicodeOS ? (FuncW) : (FuncA))
#define SendMessageX(Window, Message, wParam, lParam) \
    WINDOW_CALL(SendMessageW(Window, Message, wParam, lParam), SendMessageA(Window, Message, wParam, lParam))
// The same for a message whose last argument is a text.
#define SendMessageTextX(Window, Message, wParam, Text) \
    WINDOW_CALL(SendMessageW(Window, Message, wParam, (LPARAM)(Text)), \
        SendMessageA(Window, Message, wParam, (LPARAM)TCHAR_TO_ANSI(Text)))

#define SetWindowLongX(Window, Index, Value) \
    WINDOW_CALL(SetWindowLongW(Window, Index, Value), SetWindowLongA(Window, Index, Value))
#define DefWindowProcX(Window, Message, WParam, LParam)     WINDOW_CALL(DefWindowProcW(Window, Message, WParam, LParam), DefWindowProcA(Window, Message, WParam, LParam))
#define CallWindowProcX(Procedure, Window, Message, WParam, LParam)     WINDOW_CALL(CallWindowProcW(Procedure, Window, Message, WParam, LParam),         CallWindowProcA(Procedure, Window, Message, WParam, LParam))
#define GetWindowLongX(Window, Index) WINDOW_CALL(GetWindowLongW(Window, Index), GetWindowLongA(Window, Index))
#define PostMessageX(Window, Message, WParam, LParam) \
    WINDOW_CALL(PostMessageW(Window, Message, WParam, LParam), PostMessageA(Window, Message, WParam, LParam))
#define DrawTextExX(DC, Text, Count, Rect, Format, Params) \
    WINDOW_CALL(DrawTextExW(DC, Text, Count, Rect, Format, Params), \
        DrawTextExA(DC, TCHAR_TO_ANSI(Text), Count, Rect, Format, Params))
#define GetTextExtentPoint32X(DC, Text, Count, Size) \
    WINDOW_CALL(GetTextExtentPoint32W(DC, Text, Count, Size), \
        GetTextExtentPoint32A(DC, TCHAR_TO_ANSI(Text), Count, Size))
#define LoadIconX(Instance, Name) WINDOW_CALL(LoadIconW(Instance, Name), LoadIconA(Instance, (LPCSTR)(Name)))
#define LoadCursorX(Instance, Name) WINDOW_CALL(LoadCursorW(Instance, Name), LoadCursorA(Instance, (LPCSTR)(Name)))
#define LoadMenuX(Instance, Name) WINDOW_CALL(LoadMenuW(Instance, Name), LoadMenuA(Instance, (LPCSTR)(Name)))
#define RegisterWindowMessageX(Name) \
    WINDOW_CALL(RegisterWindowMessageW(Name), RegisterWindowMessageA(TCHAR_TO_ANSI(Name)))
#define HIWORD(Value) ((_WORD)((DWORD)(Value) >> 16))
#define LOWORD(Value) ((_WORD)(Value))
#define MAKEINTRESOURCE(Id) ((const TCHAR *)(DWORD)(WORD)(Id))

extern HINSTANCE hInstanceWindow;   // 0x11316df8

// DrawTextEx: one line of text, cut off with dots, without the meaning of &. The name is invented.
#define DT_WINDOW_TEXT 0x8024

#endif // CAMPAIGN_WINDOW_WINDOW_API_H
