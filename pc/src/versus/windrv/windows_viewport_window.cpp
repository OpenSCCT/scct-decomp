// windows_viewport_window.cpp -- the messages of the window that shows a viewport
#include "../build.h"
#include "viewport.h"
#include "viewport_window.h"
#include "../../unreal_types.h"
#include "../input/input_globals.h"
#include "../engine/stats_arrays.h"

struct HIMC__;
typedef HIMC__ *HIMC;

extern "C" {
HIMC __stdcall ImmGetContext(HWND Window);
HIMC __stdcall ImmAssociateContext(HWND Window, HIMC Context);
BOOL __stdcall ImmDestroyContext(HIMC Context);
}

#define HWND_TOPMOST ((HWND)-1)
#define HWND_NOTOPMOST ((HWND)-2)
#define SWP_FLAGS 0x0053
#define SC_TOPMOST_ITEM 0x8031
#define MF_CHECKED 0x0008
const TCHAR *appPackage();
INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

// WWindowsViewportWindow::GetWindowClassName
void WWindowsViewportWindow::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, WindowClassFormat, appPackage(), L"WWindowsViewportWindow");
}

// WWindowsViewportWindow::WndProc: the viewport handles every message.
LONG WWindowsViewportWindow::WndProc(UINT Message, UINT wParam, LONG lParam)
{
    return Viewport->ViewportWndProc(Message, wParam, lParam);
}

// UWindowsViewport::CloseWindow: destroys the window with the input method context it owns.
void UWindowsViewport::CloseWindow()
{
    if (Window->hWnd && Status == 1) {
        HIMC Context = ImmGetContext(Window->hWnd);
        if (Context) {
            ImmAssociateContext(Window->hWnd, 0);
            ImmDestroyContext(Context);
        }
        Status = 2;
        DestroyWindow(Window->hWnd);
    }
}
