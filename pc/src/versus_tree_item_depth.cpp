// versus_tree_item_depth.cpp -- how deep an item of a property window lies
#include "versus_property_items.h"

// FTreeItem::GetDepth: how many levels the item is below the root. noinline
// stands for the callers this link does not have.
__declspec(noinline) INT FTreeItem::GetDepth()
{
    INT Depth = 0;
    for (FTreeItem *Item = Parent; Item != OwnerProperties->GetRoot(); Item = Item->Parent)
        Depth++;
    return Depth;
}

// Scaffolding for the link, not part of the unit.
void Driver_17290(FTreeItem **Items, INT *Depths)
{
    for (INT i = 0; i < 8; i++)
        Depths[i] = Items[i]->GetDepth();
    Depths[8] = Items[8]->GetDepth();
    Depths[9] = Items[9]->GetDepth();
}
