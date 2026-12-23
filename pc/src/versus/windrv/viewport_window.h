// viewport_window.h -- the window that shows a viewport
#ifndef VERSUS_WINDRV_VIEWPORT_WINDOW_H
#define VERSUS_WINDRV_VIEWPORT_WINDOW_H

#include "../window/window.h"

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
