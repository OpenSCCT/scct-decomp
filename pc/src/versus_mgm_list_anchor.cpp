// versus_mgm_list_anchor.cpp -- where the Magma list points at its selected line

#include "versus_mgm_heap.h"
#include "unreal_types.h"
#include "versus_mgm_contents.h"

// Class and member names are invented.

// MgmList::GetAnchor
MgmPoint MgmList::GetAnchor()
{
    Layout();
    if (Item.Area && Selected != -1) {
        INT Row = Selected - Shown.First;
        MgmImageRegion Bounds;
        Item.Area->GetBounds(Bounds);
        Bounds.MoveTo(ItemBounds.Left, ItemBounds.Top);
        INT Offset = Bounds.GetHeight() * Row;
        Bounds.Bottom += Offset;
        Bounds.Top += Offset;
        return MgmPoint(Bounds.Left + Bounds.GetWidth() / 2,
            Bounds.Bottom - Bounds.GetHeight() / 4);
    }
    return MgmContent::GetAnchor();
}
