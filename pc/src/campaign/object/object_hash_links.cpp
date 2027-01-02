// object_hash_links.cpp -- the chains of objects with the same hash of their names
#include "class.h"
#include "object_flags.h"

#define OBJECT_HASH(Name) ((Name).GetIndex() & 4095)

// UObject::HashObject (0x3d6fc0): puts the object at the head of its chain
void UObject::HashObject()
{
    INT Hash = OBJECT_HASH(Name);
    HashNext = GObjHash[Hash];
    GObjHash[Hash] = this;
}

// UObject::UnhashObject (0x3d6fe0): takes the object out of its chain. The parameter is not used.
void UObject::UnhashObject(INT OuterIndex)
{
    UObject **Hash = &GObjHash[OBJECT_HASH(Name)];
    while (*Hash) {
        if (*Hash != this)
            Hash = &(*Hash)->HashNext;
        else
            *Hash = (*Hash)->HashNext;
    }
}

// UObject::GetIndexedObject (0x3d7c50): the object with an index, or 0
UObject *UObject::GetIndexedObject(INT Index)
{
    if (Index >= 0 && Index < GObjObjects.Num())
        return GObjObjects(Index);
    return 0;
}

// UObject::IsValid (0x3d79c0): whether this is an entry of the list of all objects
UBOOL UObject::IsValid()
{
    UObject *Found = 0;
    if (this && Index >= 0 && Index < GObjObjects.Num())
        Found = GObjObjects(Index);
    if (!Found)
        return 0;
    return Found == this;
}

// FindObjectFast (0x3d7c70): an object of a class with a name and the name of its outer object. Without a class any
// object will do. The name is invented.
UObject *FindObjectFast(UClass *ObjectClass, FName OuterName, FName ObjectName, UBOOL ExactClass)
{
    for (UObject *Object = UObject::GObjHash[OBJECT_HASH(ObjectName)]; Object; Object = Object->HashNext)
        if (Object->GetFName() == ObjectName && Object->GetOuter() && Object->GetOuter()->GetFName() == OuterName
            && (!ObjectClass || (ExactClass ? Object->GetClass() == ObjectClass : Object->IsA(ObjectClass))))
            return Object;
    return 0;
}
