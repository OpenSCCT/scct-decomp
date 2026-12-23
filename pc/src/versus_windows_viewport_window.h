// versus_windows_viewport_window.h -- the window that shows a viewport
#ifndef VERSUS_WINDOWS_VIEWPORT_WINDOW_H
#define VERSUS_WINDOWS_VIEWPORT_WINDOW_H

#include "versus_window_types.h"

class UWindowsViewport;

class WWindowsViewportWindow : public WWindow {
public:
    WWindowsViewportWindow(UWindowsViewport *InViewport) : Viewport(InViewport) {}
    ~WWindowsViewportWindow();
    virtual void GetWindowClassName(TCHAR *Result);
    virtual LONG WndProc(UINT Message, UINT wParam, LONG lParam);

    UWindowsViewport *Viewport;
};

#endif
