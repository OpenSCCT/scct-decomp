// versus_new_object_item_destroy.cpp -- the end of the line that offers a new object
//
// FNewObjectItem declares no destructor: the compiler writes FNewObjectItem::~FNewObjectItem.
#include "versus_property_items.h"

// Scaffolding for the link, not part of the unit.
void Driver_1ea60(FNewObjectItem **Items)
{
    Items[0]->FNewObjectItem::~FNewObjectItem();
    Items[1]->FNewObjectItem::~FNewObjectItem();
}
