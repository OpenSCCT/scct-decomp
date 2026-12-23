// versus_window_static_procedure.cpp -- the Win32 procedure of every window class of the package
#include "versus_window_message_dispatch.h"
#include "versus_core_globals.h"

#define WM_NCCREATE 0x0081
#define DWL_MSGRESULT 0
#define GWL_EXSTYLE (-20)
#define WS_EX_MDICHILD 0x0040
#define BROADCAST_QUERY_DENY 1

struct tagCREATESTRUCTW {
    void *lpCreateParams;
};
typedef tagCREATESTRUCTW CREATESTRUCTW;
// What a multiple document client passes on when it makes a child window.
struct tagMDICREATESTRUCTW {
    BYTE unk_0[0x20];
    LONG lParam;
};
typedef tagMDICREATESTRUCTW MDICREATESTRUCTW;

extern "C" {
__declspec(dllimport) UINT __stdcall RegisterWindowMessageW(const TCHAR *Name);
__declspec(dllimport) LONG __stdcall GetWindowLongW(HWND Window, INT Index);
__declspec(dllimport) LONG __stdcall SetWindowLongW(HWND Window, INT Index, LONG Value);
__declspec(dllimport) LONG __stdcall DefWindowProcW(HWND Window, UINT Message, UINT wParam,
    LONG lParam);
}

// WWindow::StaticProc: finds the window object of a handle and gives it the message. A new window
// is known by the object its creation names.
LRESULT __stdcall WWindow::StaticProc(HWND Window, UINT Message, WPARAM wParam, LPARAM lParam)
{
    INT i;
    for (i = 0; i < GWindows.Num(); i++)
        if (GWindows(i)->hWnd == Window)
            break;

    static UINT AutoPlayMessage = RegisterWindowMessageW(L"QueryCancelAutoPlay");
    if (Message == AutoPlayMessage) {
        SetWindowLongW(Window, DWL_MSGRESULT, 1);
        return 1;
    }

    if (i == GWindows.Num()
        && (Message == WM_NCCREATE || Message == WM_INITDIALOG)) {
        WWindow *Created;
        if (Message == WM_INITDIALOG)
            Created = (WWindow *)lParam;
        else if (GetWindowLongW(Window, GWL_EXSTYLE) & WS_EX_MDICHILD)
            Created = (WWindow *)((MDICREATESTRUCTW *)((CREATESTRUCTW *)lParam)->lpCreateParams)
                          ->lParam;
        else
            Created = (WWindow *)((CREATESTRUCTW *)lParam)->lpCreateParams;
        Created->hWnd = Window;
        for (i = 0; i < GWindows.Num(); i++)
            if (GWindows(i) == Created)
                break;
    }

    if (i == GWindows.Num() || GIsCriticalError)
        return DefWindowProcW(Window, Message, wParam, lParam);
    else
        return GWindows(i)->WndProc(Message, wParam, lParam);
}
