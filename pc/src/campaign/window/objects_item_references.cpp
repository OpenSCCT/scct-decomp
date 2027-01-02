// objects_item_references.cpp -- what the line of a set of objects keeps alive
//
// The names are those of tree_item.h. The functions of the two base classes stand in files of their own. Here the
// compiler expands them.
#include "tree_item.h"
#include "../core/archive.h"
#include "../core/array_archive.h"

// FTreeItem::Serialize: the lines below keep their own references.
inline void FTreeItem::Serialize(FArchive &Ar)
{
    for (INT i = 0; i < Children.Num(); i++)
        Children(i)->Serialize(Ar);
}

// FPropertyItemBase::Serialize: the lines below and the class.
// FAKEMATCH: an inline function without force. The original expands it by itself.
__forceinline void FPropertyItemBase::Serialize(FArchive &Ar)
{
    FHeaderItem::Serialize(Ar);
    Ar << *(UObject **)&BaseClass;
}

// FObjectsItem::Serialize: the lines below, the class and the objects themselves.
void FObjectsItem::Serialize(FArchive &Ar)
{
    FPropertyItemBase::Serialize(Ar);
    Ar << Objects;
}
