// objects_item_base.cpp -- the lines above a set of objects: which properties they take and what they keep alive
//
// The names are those of tree_item.h.
#include "tree_item.h"
#include "../core/archive.h"

// FPropertyItemBase::AcceptFlags: whether a property has all the flags that the line asks for.
UBOOL FPropertyItemBase::AcceptFlags(DWORD Flags)
{
    return (Flags & FlagMask) == FlagMask;
}

// FPropertyItemBase::Serialize: the lines below and the class.
void FPropertyItemBase::Serialize(FArchive &Ar)
{
    FHeaderItem::Serialize(Ar);
    Ar << *(UObject **)&BaseClass;
}
