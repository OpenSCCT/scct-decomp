// versus_property_window_open.cpp -- opening the window that shows a set of properties
#include "versus_property_items.h"

// WProperties::OpenWindow. noinline stands for the callers this link does not have.
__declspec(noinline) void WProperties::OpenWindow(HWND ParentWindow)
{
    PerformCreateWindowEx(WS_EX_TOOLWINDOW, *GetRoot()->GetCaption(), 0xce0000, CW_USEDEFAULT,
        CW_USEDEFAULT, 352, 512, ParentWindow ? ParentWindow : OwnerWindow ? OwnerWindow->hWnd : 0,
        0, hInstanceWindow);
    List.OpenWindow(0x52a00021);
}

// Scaffolding for the link, not part of the unit.
void Driver_1b660(WProperties **Windows, HWND *Parents)
{
    Windows[0]->OpenWindow(Parents[0]);
    Windows[1]->OpenWindow(Parents[1]);
}
