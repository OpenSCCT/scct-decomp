// versus_mgm_list_shown_lines.cpp -- lays out the Magma list and advances its elements

#include "versus_mgm_heap.h"
#include "versus_mgm_contents.h"

// MgmList::Layout
void MgmList::Layout()
{
    MgmPoint Position;
    Keyframe->GetPosition(Position);
    if (Up.Area) {
        Up.Area->GetBounds(UpBounds);
        UpBounds.SetPosition(Position);
        AdvancePosition(Position, UpBounds);
    } else {
        UpBounds = MgmImageRegion(Position);
    }
    if (Item.Area) {
        INT Count = VisibleCount;
        if (Count >= Lines.size())
            Count = Lines.size();
        Shown.Count = Count;
        if (bCentered) {
            Shown.First = Selected - Count / 2;
            if (Shown.First < 0)
                Shown.First = 0;
            else if (Shown.First + Count >= Lines.size())
                Shown.First = Lines.size() - Count;
        } else {
            if (Selected == -1)
                Shown.First = 0;
            else if (Selected < Shown.First)
                Shown.First = Selected;
            else if (Selected > Shown.First + Count - 1)
                Shown.First = Selected - Count + 1;
            if (Shown.First + Count > Lines.size())
                Shown.First--;
        }
        Item.Area->GetBounds(ItemBounds);
        ItemBounds.SetPosition(Position);
        ItemBounds.SetHeight(ItemBounds.GetHeight() * VisibleCount);
        AdvancePosition(Position, ItemBounds);
    } else {
        Shown.Count = 0;
        Shown.First = 0;
        ItemBounds = MgmImageRegion(Position);
    }
    if (Down.Area) {
        Down.Area->GetBounds(DownBounds);
        DownBounds.SetPosition(Position);
        Center(DownBounds);
    } else {
        DownBounds = MgmImageRegion(Position);
    }
    if (Up.Area)
        Center(UpBounds);
}

// MgmList::TickElement
void MgmList::TickElement(INT Line, INT InColumn, INT Element)
{
    if (Item.Area->GetType() == MGMAREA_Button || Item.Area->GetType() == MGMAREA_CheckBox) {
        MgmStateArea *Area = (MgmStateArea *)Item.Area;
        if (Area) {
            INT State;
            if (Line == Selected && InColumn == Column && bShowSelection
                && (bKeepSelection || bSelecting))
                State = 3;
            else
                State = 0;
            MgmChild *Child = Area->Children[Element];
            if (Child)
                Child->Tick(Area->GetStateTime(State), 0.0f, Area->MillisecondsPerFrame, false);
        }
    }
}
