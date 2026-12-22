// versus_windows_viewport_window_procedure.cpp -- the messages of the window that shows a viewport
#include "versus_build.h"
#include "unreal_types.h"
#include "windows_dispatch_types.h"

class UWindowsViewport {
public:
    LONG ViewportWndProc(UINT Message, UINT wParam, LONG lParam);
};

// The two virtual functions this window replaces, in the order of their slots.
class WWindow {
public:
    virtual void GetWindowClassName(TCHAR *Result) = 0;
    virtual LONG WndProc(UINT Message, UINT wParam, LONG lParam) = 0;

    BYTE unk_4[0x38];
};

class WWindowsViewportWindow : public WWindow {
public:
    virtual void GetWindowClassName(TCHAR *Result);
    virtual LONG WndProc(UINT Message, UINT wParam, LONG lParam);

    UWindowsViewport *Viewport;
};

// WWindowsViewportWindow::WndProc: the viewport handles every message.
LONG WWindowsViewportWindow::WndProc(UINT Message, UINT wParam, LONG lParam)
{
    return Viewport->ViewportWndProc(Message, wParam, lParam);
}
