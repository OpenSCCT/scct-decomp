// windows_viewport_window.cpp -- the messages of the window that shows a viewport
#include "viewport.h"
#include "viewport_window.h"

// WWindowsViewportWindow::WndProc: the viewport handles every message.
LONG WWindowsViewportWindow::WndProc(UINT Message, UINT wParam, LONG lParam)
{
    return Viewport->ViewportWndProc(Message, wParam, lParam);
}
