// window_lifetime.cpp -- WWindow: what happens when a window goes, and the procedure for messages nobody handles
//
// The names of the functions are those of Versus, most of them invented there.
#include "window.h"
#include "window_resources.h"
#include "../core/config_cache.h"

// WWindow::CallDefaultProc: hands a message to the procedure of the system, a child of an MDI frame to its own one.
LONG WWindow::CallDefaultProc(UINT Message, UINT wParam, LONG lParam)
{
    if (MdiChild)
        return WINDOW_CALL(DefMDIChildProcW(hWnd, Message, wParam, lParam),
                           DefMDIChildProcA(hWnd, Message, wParam, lParam));
    return DefWindowProcX(hWnd, Message, wParam, lParam);
}

// WWindow::~WWindow: destroys the window unless that has been done, and takes it from the list of closed windows.
WWindow::~WWindow()
{
    MaybeDestroy();
    GClosedWindows.RemoveItem(this);
}

// WWindow::OnDestroy: saves the place of a window that has a name and takes it from the list of windows.
void WWindow::OnDestroy()
{
    if (PersistentName != NAME_None) {
        FRect Rect = GetWindowRect();
        if (!IsZoomed(hWnd))
            GConfig->SetString(L"WindowPositions", *PersistentName,
                               *FString::Printf(L"(X=%i,Y=%i,XL=%i,YL=%i)", Rect.Min.X, Rect.Min.Y, Rect.Width(),
                                                Rect.Height()));
    }
    GWindows.RemoveItem(this);
    hWnd = 0;
}
