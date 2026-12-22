// versus_windows_viewport_window.cpp -- the viewport's window: closing, order and input focus
#include "versus_windows_viewport.h"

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
