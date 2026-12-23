// versus_object_tag_archive.cpp -- the archive that finds the objects still in use
//
// Its constructor marks every object and name as unreachable; serializing through the archive
// clears the marks of what it meets.

#include "versus_core_objects.h"
#include "versus_core_archive.h"
#include "versus_core_name_table.h"

// Walks every live object; expanded in place by the constructor below.
class FRawObjectIterator {
public:
    FRawObjectIterator() : Objects(&UObject::GObjObjects), Index(-1) { ++*this; }
    void operator++()
    {
        while (++Index < Objects->Num() && !(*Objects)(Index))
            ;
    }
    operator UBOOL() { return Index < Objects->Num(); }
    UObject *operator*() { return (*Objects)(Index); }
    UObject *operator->() { return (*Objects)(Index); }

protected:
    TArray<UObject *> *Objects;
    INT Index;
};

extern UObject *GSerializedObject_10c925fc;     // name invented; at 0x10c925fc

class FArchiveTagUsed : public FArchive {
public:
    FArchiveTagUsed();

private:
    UObject *Context;
};

// FArchiveTagUsed::FArchiveTagUsed
FArchiveTagUsed::FArchiveTagUsed() : Context(0)
{
    GSerializedObject_10c925fc = 0;
    for (FRawObjectIterator It; It; ++It)
        It->SetFlags(RF_Unreachable | RF_TagGarbage);
    for (INT i = 0; i < FName::Names.Num(); i++)
        if (FName::Names(i))
            FName::Names(i)->Flags |= RF_Unreachable;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_ArchiveTagUsed()
{
    FArchiveTagUsed *Archive = new FArchiveTagUsed;
    Escape(Archive);
}
