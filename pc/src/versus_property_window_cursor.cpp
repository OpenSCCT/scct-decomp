// versus_property_window_cursor.cpp -- the cursor over the list of a property window
#include "versus_property_items.h"

extern "C" __declspec(dllimport) INT __stdcall IsWindow(HWND Window);

// WPropertiesBase::VirtualSlot54, for WM_SETCURSOR: the item under the mouse chooses the cursor.
UBOOL WPropertiesBase::VirtualSlot54()
{
    if (IsWindow(List.hWnd) && List.GetCount()) {
        FPoint Location = GetCursorPos();
        INT Index = List.ItemFromPoint(Location);
        if (Index > 0)
            return List.GetItem(Index)->SetCursor();
    }
    return 0;
}

// Scaffolding for the link, not part of the unit.
void Driver_PropertyCursor(WPropertiesBase *Window, UBOOL *Values)
{
    Values[0] = Window->WPropertiesBase::VirtualSlot54();
}
