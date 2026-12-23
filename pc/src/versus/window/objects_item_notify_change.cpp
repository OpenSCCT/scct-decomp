// objects_item_notify_change.cpp -- the item that heads the properties of a set of objects
#include "property_items.h"

// FObjectsItem::NotifyChange
void FObjectsItem::NotifyChange()
{
    for (INT i = 0; i < Objects.Num(); i++)
        Objects(i)->PostEditChange();
    if (NotifyParent)
        Parent->NotifyChange();
}
