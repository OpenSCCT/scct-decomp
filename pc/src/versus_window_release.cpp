// versus_window_release.cpp -- destroying a window's handle and its object
#include "versus_window_objects.h"
#include "versus_memory_operators.h"

// WWindow::DoDestroy: tells the watcher, destroys the handle and forgets the window.
void WWindow::DoDestroy()
{
    if (NotifyHook)
        NotifyHook->NotifyDestroy(this);
    if (hWnd)
        DestroyWindow(hWnd);
    GWindows.RemoveItem(this);
}

// WWindow::~WWindow
WWindow::~WWindow()
{
    MaybeDestroy();
    GWindowsToDelete.RemoveItem(this);
}

// Scaffolding for the link, not part of the unit.
void Driver_WindowRelease(WWindow *Window)
{
    Window->WWindow::DoDestroy();
    Window->WWindow::~WWindow();
}
