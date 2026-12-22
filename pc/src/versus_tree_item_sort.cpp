// versus_tree_item_sort.cpp -- opening a tree item: its children in order, then into the list
#include "versus_property_sort.h"

// Compare: orders items by caption.
INT Compare(FTreeItem *A, FTreeItem *B)
{
    return appStricmp(*A->GetCaption(), *B->GetCaption());
}

// FTreeItem::Expand
void FTreeItem::Expand()
{
    if (Sorted)
        Sort(&Children(0), Children.Num());
    if (this == OwnerProperties->GetRoot()) {
        for (INT i = 0; i < Children.Num(); i++)
            OwnerProperties->List.AddItem(Children(i));
    } else {
        for (INT i = Children.Num() - 1; i >= 0; i--)
            OwnerProperties->List.InsertItemAfter(this, Children(i));
    }
    OwnerProperties->SetItemFocus(0);
    OwnerProperties->ResizeList();
    Expanded = 1;
}

// Scaffolding for the link, not part of the unit.
void Driver_17790(FTreeItem **Items)
{
    Items[0]->FTreeItem::Expand();
    Items[1]->FTreeItem::Expand();
}
