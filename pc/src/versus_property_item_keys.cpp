// versus_property_item_keys.cpp -- the keys a property's line reacts to
#include "versus_property_items.h"

#define WM_KEYDOWN 0x0100
#define VK_RETURN 0x0d
#define VK_ESCAPE 0x1b
#define VK_SHIFT 0x10
#define VK_UP 0x26
#define VK_DOWN 0x28

extern "C" {
__declspec(dllimport) short __stdcall GetKeyState(INT Key);
__declspec(dllimport) INT __stdcall PostMessageW(HWND Window, UINT Message, UINT wParam,
    LONG lParam);
}

// FTreeItem::SnoopChar: Enter opens and closes the item.
inline void FTreeItem::SnoopChar(WWindow *Window, INT Char)
{
    if (Char == VK_RETURN && Expandable)
        ToggleExpansion();
}

// FPropertyItem::SnoopChar: Enter steps to the next choice or, in an inline object, moves the
// selection; Escape goes to SendToControl.
void FPropertyItem::SnoopChar(WWindow *Window, INT Char)
{
    if (Char == VK_RETURN) {
        if (EditInline) {
            PostMessageW(OwnerProperties->List, WM_KEYDOWN,
                (GetKeyState(VK_SHIFT) & 0x8000) ? VK_UP : VK_DOWN, 0);
            return;
        }
        Advance();
    } else if (Char == VK_ESCAPE) {
        SendToControl();
    }
    FTreeItem::SnoopChar(Window, Char);
}
