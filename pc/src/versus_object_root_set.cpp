// versus_object_root_set.cpp -- hands the garbage collector the objects that nothing may delete

#include "versus_core_objects.h"

// The archive, as far as this function uses it.
class FArchive {
public:
    virtual ~FArchive();
    virtual void Serialize(void *Data, INT Num);
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void CountBytes(DWORD Num, DWORD Max);
    virtual FArchive &operator<<(UObject *&Object) = 0;
};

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
