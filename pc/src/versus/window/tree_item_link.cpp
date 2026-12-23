// tree_item_link.cpp -- the tree item's destructor, linked in as context
//
// The bodies follow the unit versus-ftreeitem-destructor.
#include "property_items.h"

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
