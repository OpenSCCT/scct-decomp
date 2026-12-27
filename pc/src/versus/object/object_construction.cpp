// object_construction.cpp -- the constructors of the two base classes of every object
//
// Both are written in the class definitions. An array needs them as functions.

#include "object.h"
#include "struct_linking.h"

void Escape(void *);

// Scaffolding for the link, not part of the units.
void Driver_BaseConstructors()
{
    FUnknown Unknowns[2];
    UObject Objects[2];
    Escape(Unknowns);
    Escape(Objects);
}

// The body follows the unit object-add-object. Never a unit of its own; its one retail caller is
// StaticAllocateObject.

// The link reads the functions below as context. Other sources record them.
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
