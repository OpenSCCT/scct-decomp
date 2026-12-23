// property_item_destroy.cpp -- the end of a property's line
#include "property_items.h"

// Scaffolding for the link, not part of the unit.
void Driver_1f170(FPropertyItem **Items)
{
    Items[0]->FPropertyItem::~FPropertyItem();
    Items[1]->FPropertyItem::~FPropertyItem();
}
