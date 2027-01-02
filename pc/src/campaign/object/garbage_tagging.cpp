// garbage_tagging.cpp -- the archive with which garbage collection finds the objects that are still in use
#include "class.h"
#include "garbage_archive.h"
#include "name.h"
#include "object_flags.h"
#include "object_iterator.h"

// FArchiveTagUsed::FArchiveTagUsed (0x3d93b0): takes all objects and names as unused
FArchiveTagUsed::FArchiveTagUsed() : Context(0)
{
    GGarbageRefCount = 0;
    for (TObjectIterator<UObject> It; It; ++It)
        It->SetFlags(RF_Unreachable | RF_TagGarbage);
    for (INT i = 0; i < FName::Names.Num(); i++)
        if (FName::Names(i))
            FName::Names(i)->Flags |= RF_Unreachable;
}

// FArchiveTagUsed::operator<< (0x3d94f0): a name is in use
FArchive &FArchiveTagUsed::operator<<(FName &Name)
{
    FName::Names(Name.GetIndex())->Flags &= ~RF_Unreachable;
    return *this;
}
