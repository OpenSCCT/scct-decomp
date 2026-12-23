// versus_mgm_list_parts.cpp -- the parts of the Magma list under a point, and moves through it

#include "versus_mgm_heap.h"
#include "versus_mgm_contents.h"

// MgmList::AdvancePosition
void MgmList::AdvancePosition(MgmPoint &Position, const MgmImageRegion &Bounds)
{
    switch (Orientation) {
    case 0:
        Position.Y += Bounds.GetHeight();
        break;
    case 1:
        Position.X += Bounds.GetWidth();
        break;
    }
}

// MgmList::FindLine
INT MgmList::FindLine(const MgmPoint &Position) const
{
    if (Item.Area && ItemBounds.Contains(Position)) {
        MgmImageRegion Line;
        Item.Area->GetBounds(Line);
        Line.MoveTo(ItemBounds.Left, ItemBounds.Top);
        for (INT i = 0; i < Shown.Count; i++) {
            if (Line.Contains(Position))
                return Shown.First + i;
            INT Height = Line.GetHeight();
            Line.Top += Height;
            Line.Bottom += Height;
        }
    }
    return MGMLIST_None;
}

// MgmList::PreviousColumn
bool MgmList::PreviousColumn()
{
    if (Lines.empty() || Columns.empty() || Column == 0)
        return false;
    Column--;
    return true;
}

// MgmList::FindPart
INT MgmList::FindPart(const MgmPoint &Position) const
{
    if (Up.Area && UpBounds.Contains(Position) && Selected != 0)
        return MGMLIST_Up;
    if (Down.Area && DownBounds.Contains(Position) && Selected != Lines.size() - 1)
        return MGMLIST_Down;
    return FindLine(Position);
}

// MgmList::RefreshPart
void MgmList::RefreshPart(INT Part)
{
    if (Part >= 0)
        RefreshLine(Part, MGMLINE_Given);
    else if (Part == MGMLIST_Up)
        RefreshUp();
    else if (Part == MGMLIST_Down)
        RefreshDown();
}

// MgmList::SelectPrevious
bool MgmList::SelectPrevious()
{
    if (Lines.empty() || Selected == 0)
        return false;
    Select(Selected - 1, false);
    return true;
}

// MgmList::SelectFirst
bool MgmList::SelectFirst()
{
    if (Lines.empty() || Selected == 0)
        return false;
    Select(0, false);
    return true;
}
