// versus_tree_item_link.cpp -- the tree item's destructor, linked in as context
//
// The bodies follow the unit versus-ftreeitem-destructor. Never a unit of its own; noinline stands
// for the callers this link does not have.
#include "versus_property_items.h"

// FTreeItem::EmptyChildren
void FTreeItem::EmptyChildren()
{
    for (INT i = 0; i < Children.Num(); i++)
        delete Children(i);
    Children.Empty();
}

// FTreeItem::~FTreeItem
__declspec(noinline) FTreeItem::~FTreeItem()
{
    EmptyChildren();
}
