// versus_property_window_mouse.cpp -- the mouse buttons over the list of a property window
#include "versus_property_items.h"

#define LB_ITEMFROMPOINT 0x01a9
#define MAKELONG(Low, High) ((LONG)(((_WORD)(Low)) | ((DWORD)((_WORD)(High))) << 16))
#define HIWORD(Value) ((_WORD)((DWORD)(Value) >> 16))
#define LOWORD(Value) ((_WORD)(Value))

// WListBox::ItemFromPoint (0x2135e0). The link expands it in both functions below.
inline INT WListBox::ItemFromPoint(FPoint Point)
{
    LONG Result = SendMessageX(*this, LB_ITEMFROMPOINT, 0, MAKELONG(Point.X, Point.Y));
    return HIWORD(Result) ? -1 : LOWORD(Result);
}

// WPropertiesBase::SnoopLeftMouseDown: the press goes to the item under it.
void WPropertiesBase::SnoopLeftMouseDown(WWindow *Window, FPoint Location)
{
    if (Window == &List) {
        INT Index = List.ItemFromPoint(Location);
        if (Index >= 0) {
            List.SetCurrent(Index, 0);
            FTreeItem *Item = List.GetItem(Index);
            Item->OnItemLeftMouseDown(Location - Item->GetRect().Min);
        }
    }
}

// WPropertiesBase::SnoopRightMouseDown: the same for the other button.
void WPropertiesBase::SnoopRightMouseDown(WWindow *Window, FPoint Location)
{
    if (Window == &List) {
        INT Index = List.ItemFromPoint(Location);
        if (Index >= 0) {
            List.SetCurrent(Index, 0);
            FTreeItem *Item = List.GetItem(Index);
            Item->OnItemRightMouseDown(Location - Item->GetRect().Min);
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_PropertyMouse(WPropertiesBase **Windows, WWindow **Presses, FPoint *Points)
{
    Windows[1]->WPropertiesBase::SnoopLeftMouseDown(Presses[0], Points[0]);
    Windows[2]->WPropertiesBase::SnoopRightMouseDown(Presses[1], Points[1]);
}
