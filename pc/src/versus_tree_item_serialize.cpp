// versus_tree_item_serialize.cpp -- the object references the tree items keep
#include "versus_property_items.h"

// FTreeItem::Serialize: the children keep their own references.
void FTreeItem::Serialize(FArchive &Ar)
{
    for (INT i = 0; i < Children.Num(); i++)
        Children(i)->Serialize(Ar);
}

// FPropertyItem::Serialize
void FPropertyItem::Serialize(FArchive &Ar)
{
    FTreeItem::Serialize(Ar);
    Ar << (UObject *&)Property << Name;
}

// FCategoryItem::Serialize
void FCategoryItem::Serialize(FArchive &Ar)
{
    FTreeItem::Serialize(Ar);
    Ar << Category << (UObject *&)BaseClass;
}

// FPropertyItemBase::Serialize
void FPropertyItemBase::Serialize(FArchive &Ar)
{
    FTreeItem::Serialize(Ar);
    Ar << (UObject *&)BaseClass;
}
