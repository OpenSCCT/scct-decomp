// versus_windows_viewport_window_procedure.cpp -- the messages of the window that shows a viewport
#include "versus_windows_viewport.h"
#include "versus_windows_viewport_window.h"

// WWindowsViewportWindow::WndProc: the viewport handles every message.
LONG WWindowsViewportWindow::WndProc(UINT Message, UINT wParam, LONG lParam)
{
    return Viewport->ViewportWndProc(Message, wParam, lParam);
}
