// versus_window_destroy.cpp -- what a window does when the system destroys it
#include "versus_window_objects.h"

// The two functions below are linked here for the class's virtual functions. Their own units are in
// versus_window_release.cpp.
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

// WWindow::OnDestroy: saves the place of a window that has a persistent name.
void WWindow::OnDestroy()
{
    if (PersistentName != NAME_None) {
        FRect R = GetWindowRect();
        if (!IsZoomed(hWnd))
            GConfig->SetString(L"WindowPositions", 0, *PersistentName,
                *FString::Printf(L"(X=%i,Y=%i,XL=%i,YL=%i)", R.Min.X, R.Min.Y, R.Width(),
                    R.Height()), 0);
    }
    GWindows.RemoveItem(this);
    hWnd = 0;
}

// Scaffolding for the link, not part of the unit.
void Driver_WindowDestroy(WWindow *Window)
{
    Window->WWindow::OnDestroy();
}
