// versus_property_item_collapse.cpp -- closing the line of a property
#include "versus_property_item_order.h"

// FPropertyItem::Collapse: a closed line keeps no lines below it.
void FPropertyItem::Collapse()
{
    FTreeItem::Collapse();
    EmptyChildren();
}

// Scaffolding for the link, not part of the unit: the function is reached through the vtable only.
void Escape(void *);
void Driver_PropertyItemCollapse()
{
    FPropertyItem Item;
    Escape(&Item);
}
