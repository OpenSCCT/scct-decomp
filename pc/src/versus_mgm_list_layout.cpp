// versus_mgm_list_layout.cpp -- places the parts of the Magma list

#include "versus_mgm_heap.h"
#include "versus_mgm_contents.h"

// MgmList::Center
void MgmList::Center(MgmImageRegion &Bounds)
{
    switch (Orientation) {
    case 0:
        if (Bounds.GetWidth() < ItemBounds.GetWidth()) {
            INT Offset = (ItemBounds.GetWidth() - Bounds.GetWidth()) / 2;
            Bounds.Left += Offset;
            Bounds.Right += Offset;
        } else {
            INT Offset = (Bounds.GetWidth() - ItemBounds.GetWidth()) / 2;
            ItemBounds.Left += Offset;
            ItemBounds.Right += Offset;
        }
        break;
    case 1:
        if (Bounds.GetHeight() < ItemBounds.GetHeight()) {
            INT Offset = (ItemBounds.GetHeight() - Bounds.GetHeight()) / 2;
            Bounds.Top += Offset;
            Bounds.Bottom += Offset;
        } else {
            INT Offset = (Bounds.GetHeight() - ItemBounds.GetHeight()) / 2;
            ItemBounds.Top += Offset;
            ItemBounds.Bottom += Offset;
        }
        break;
    }
}

// MgmList::GetBounds
MgmImageRegion &MgmList::GetBounds(MgmImageRegion &Bounds)
{
    Layout();
    Bounds = UpBounds;
    Bounds.SetUnion(Bounds, ItemBounds);
    Bounds.SetUnion(Bounds, DownBounds);
    return Bounds;
}
