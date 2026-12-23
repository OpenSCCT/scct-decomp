// property_window_close.cpp -- the end of the window that shows a set of properties
#include "property_items.h"
#include "window_globals.h"

extern "C" __declspec(dllimport) INT __stdcall IsWindow(HWND Window);

// WWindow::DoDestroy, a unit of window/release.cpp. The compiler expands it here.
inline void WWindow::DoDestroy()
{
    if (NotifyHook)
        NotifyHook->NotifyDestroy(this);
    if (hWnd)
        DestroyWindow(*this);
    GWindows.RemoveItem(this);
}

// WProperties::DoDestroy
void WProperties::DoDestroy()
{
    PropertyWindows.RemoveItem(this);
    WWindow::DoDestroy();
}
