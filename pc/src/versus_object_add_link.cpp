// versus_object_add_link.cpp -- UObject::AddObject, linked in as context
//
// The body follows the unit object-add-object. Never a unit of its own; its one retail caller is
// StaticAllocateObject.

#include "versus_struct_linking.h"

inline INT GetObjectHash(FName Name)
{
    return Name.Index & 4095;
}

// UObject::AddObject
__declspec(noinline) void UObject::AddObject(INT InIndex)
{
    if (InIndex == -1) {
        if (GObjAvailable.Num()) {
            InIndex = GObjAvailable(GObjAvailable.Num() - 1);
            GObjAvailable.FArray::Remove(GObjAvailable.Num() - 1, 1, sizeof(INT));
        } else
            InIndex = GObjObjects.Add();
    }
    GObjObjects(InIndex) = this;
    Index = InIndex;
    INT Bin = GetObjectHash(Name);
    HashNext = GObjHash[Bin];
    GObjHash[Bin] = this;
}
