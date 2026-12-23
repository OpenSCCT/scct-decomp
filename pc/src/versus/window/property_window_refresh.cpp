// property_window_refresh.cpp -- building the lines of a property window again
#include "property_items.h"

#define LB_RESETCONTENT 0x0184
#define LB_GETSEL 0x0187
#define LB_GETTOPINDEX 0x018e
#define LB_SETTOPINDEX 0x0197

// GetSelected
inline UBOOL GetSelected(WListBox &List, INT Index)
{
    return SendMessageX(List, LB_GETSEL, Index, 0);
}

// WProperties::ForceRefresh: makes the lines again, opens the ones that were open and goes back to
// the line that was first and the line that was chosen.
void WProperties::ForceRefresh()
{
    if (!unk_f8)
        return;
    SetItemFocus(0);
    if (List.GetCount()) {
        Remembered.Empty();
        // FAKEMATCH: the original has no such reference that we know of. Without it the compiler
        // stores the upper half one instruction pair later.
        QWORD &Top = RememberedTop;
        Top = List.GetItem(SendMessageX(List, LB_GETTOPINDEX, 0, 0))->SortIndex();
        RememberedCurrent = GetSelected(List, List.GetCurrent())
            ? List.GetItem(List.GetCurrent())->SortIndex() : 0;
        for (INT i = 0; i < List.GetCount(); i++) {
            FTreeItem *Item = List.GetItem(i);
            if (Item->Expanded)
                Remembered.AddItem(Item->SortIndex());
        }
    }
    SendMessageX(List, LB_RESETCONTENT, 0, 0);
    GetRoot()->EmptyChildren();
    GetRoot()->Expanded = 0;
    GetRoot()->Expand();
    INT Current = -1;
    INT Top = -1;
    for (INT i = 0; i < List.GetCount(); i++) {
        FTreeItem *Item = List.GetItem(i);
        QWORD Id = Item->SortIndex();
        if (Item->Expandable && !Item->Expanded) {
            for (INT j = 0; j < Remembered.Num(); j++) {
                if (Remembered(j) == Id) {
                    Item->Expand();
                    break;
                }
            }
        }
        if (Id == RememberedTop)
            Top = i;
        if (Id == RememberedCurrent)
            Current = i;
    }
    ResizeList();
    if (Top >= 0)
        SendMessageX(List, LB_SETTOPINDEX, Top, 0);
    if (Current >= 0)
        List.SetCurrent(Current, 1);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_PropertyRefresh(WProperties *Window)
{
    Escape(&GMalloc);
    Window->WProperties::ForceRefresh();
}
