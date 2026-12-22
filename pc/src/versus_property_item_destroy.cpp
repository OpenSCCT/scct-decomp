// versus_property_item_destroy.cpp -- the end of a property's line
//
// FPropertyItem declares no destructor: the compiler writes FPropertyItem::~FPropertyItem.
#include "versus_property_items.h"

// Scaffolding for the link, not part of the unit.
void Driver_1f170(FPropertyItem **Items)
{
    Items[0]->FPropertyItem::~FPropertyItem();
    Items[1]->FPropertyItem::~FPropertyItem();
}
