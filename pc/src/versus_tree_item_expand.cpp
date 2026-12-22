// versus_tree_item_expand.cpp -- opening and closing a tree item
#include "versus_property_items.h"

// FTreeItem::OnItemKillFocus: takes the buttons away and gives the focus back to the parent.
void FTreeItem::OnItemKillFocus(UBOOL bAbort)
{
    for (INT i = 0; i < Buttons.Num(); i++)
        delete Buttons(i);
    Buttons.Empty();
    ButtonWidth = 0;
    Redraw();
    if (Parent && Parent != OwnerProperties->GetRoot())
        Parent->OnItemKillFocus(bAbort);
}

// FTreeItem::GetExpanderRect: the box that shows whether the item is open.
FRect FTreeItem::GetExpanderRect()
{
    return FRect(GetIndentPixels(0) + 4, 4, GetIndentPixels(0) + 13, 13);
}

// FTreeItem::Collapse: removes the items below this one from the list.
void FTreeItem::Collapse()
{
    OwnerProperties->SetItemFocus(0);
    INT Index = OwnerProperties->List.FindItem(this);
    INT Count = OwnerProperties->List.GetCount();
    while (++Index < Count) {
        FTreeItem *Item = OwnerProperties->List.GetItem(Index);
        FTreeItem *Above;
        for (Above = Item->Parent; Above && Above != this; Above = Above->Parent)
            ;
        if (!Above)
            break;
        Item->Expanded = 0;
        OwnerProperties->List.DeleteItem(Index--);
        Count--;
    }
    Expanded = 0;
    OwnerProperties->ResizeList();
}

// FTreeItem::ToggleExpansion
void FTreeItem::ToggleExpansion()
{
    if (Expandable) {
        SendMessageX(OwnerProperties->List, WM_SETREDRAW, 0, 0);
        if (Expanded)
            Collapse();
        else
            Expand();
        SendMessageX(OwnerProperties->List, WM_SETREDRAW, 1, 0);
        UpdateWindow(OwnerProperties->List);
    }
    OwnerProperties->SetItemFocus(1);
}
