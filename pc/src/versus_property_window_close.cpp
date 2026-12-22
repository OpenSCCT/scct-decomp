// versus_property_window_close.cpp -- the end of the window that shows a set of properties
#include "versus_property_items.h"

extern "C" __declspec(dllimport) INT __stdcall IsWindow(HWND Window);

// Every property window, and every window.
extern TArray<WProperties *> PropertyWindows;
extern TArray<WWindow *> GWindows;

// WWindow::DoDestroy, a unit of versus_window_release.cpp. The compiler expands it here.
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
