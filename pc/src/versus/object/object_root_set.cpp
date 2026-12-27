// object_root_set.cpp -- hands the garbage collector the objects that nothing may delete

#include "objects.h"
#include "../core/archive.h"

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

// The body follows the unit at 0xf85a0. Never a unit of its own.

// The link reads the functions below as context. Other sources record them.

// operator<<
__declspec(noinline) FArchive &operator<<(FArchive &Ar, TArray<UObject *> &Objects)
{
    Ar.CountBytes(Objects.ArrayNum * sizeof(UObject *), Objects.ArrayMax * sizeof(UObject *));
    if (Ar.ArIsLoading) {
        INT NewNum;
        Ar << *(FCompactIndex *)&NewNum;
        Objects.Empty(NewNum);
        for (INT i = 0; i < NewNum; i++)
            Ar << Objects(Objects.Add());
    } else {
        Ar << *(FCompactIndex *)&Objects.ArrayNum;
        for (INT i = 0; i < Objects.ArrayNum; i++)
            Ar << Objects(i);
    }
    return Ar;
}

// Another caller, as retail has.
void Driver_ObjectArrays(FArchive &Ar, TArray<UObject *> *Objects)
{
    Ar << Objects[0] << Objects[1];
}
