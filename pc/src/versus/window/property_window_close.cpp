// property_window_close.cpp -- the end of the window that shows a set of properties

#include "property_items.h"
#include "window_globals.h"

extern "C" __declspec(dllimport) INT __stdcall IsWindow(HWND Window);

// WWindow::DoDestroy, as in window/release.cpp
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

// The link reads the functions below as context. Other sources record them.

// TArray<WWindow *>::RemoveItem
template <> __declspec(noinline) INT TArray<WWindow *>::RemoveItem(WWindow *const &Item)
{
    INT OriginalNum = ArrayNum;
    for (INT Index = 0; Index < ArrayNum; Index++)
        if ((*this)(Index) == Item)
            FArray::Remove(Index--, 1, sizeof(WWindow *));
    return OriginalNum - ArrayNum;
}

// TArray<WProperties *>::RemoveItem
template <> __declspec(noinline) INT TArray<WProperties *>::RemoveItem(WProperties *const &Item)
{
    INT OriginalNum = ArrayNum;
    for (INT Index = 0; Index < ArrayNum; Index++)
        if ((*this)(Index) == Item)
            FArray::Remove(Index--, 1, sizeof(WProperties *));
    return OriginalNum - ArrayNum;
}
