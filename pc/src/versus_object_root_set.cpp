// versus_object_root_set.cpp -- hands the garbage collector the objects that nothing may delete

#include "versus_core_objects.h"
#include "versus_core_archive.h"

FArchive &operator<<(FArchive &Ar, TArray<UObject *> &Objects);

// UObject::SerializeRootSet
void UObject::SerializeRootSet(FArchive &Ar, DWORD KeepFlags, DWORD RequiredFlags)
{
    Ar << GObjRoot;
    for (FObjectIterator It; It; ++It) {
        if ((It->GetFlags() & KeepFlags) && (It->GetFlags() & RequiredFlags) == RequiredFlags) {
            UObject *Object = *It;
            Ar << Object;
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_SerializeRootSet(FArchive &Ar, DWORD KeepFlags)
{
    UObject::SerializeRootSet(Ar, 1, 2);
    UObject::SerializeRootSet(Ar, KeepFlags, 8);
}
