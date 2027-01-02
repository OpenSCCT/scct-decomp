// garbage_collection.cpp -- which objects are still in use, and the end of the others
//
// The names of the functions are those of Versus, unproved, except where the comment says that they are invented.
#include "../core/array_archive.h"
#include "class.h"
#include "garbage_archive.h"
#include "object_flags.h"
#include "object_iterator.h"

// UClass::ClassFlags: garbage collection keeps every object of the class when it is asked to. The name is invented.
enum { CLASS_KeepObjects = 0x40000 };

// VIEW: part of UObject, to be joined with object.h
class UCollectedObject : public UObject {
public:
    static void SerializeRootSet(FArchive &Ar, DWORD KeepFlags, DWORD RequiredFlags, UBOOL KeepsClasses);
    static void CollectGarbage(DWORD KeepFlags, UBOOL KeepsClasses);
    static UBOOL IsReferenced(UObject *&Object, DWORD KeepFlags, UBOOL IgnoreReference);
    static UBOOL AttemptDelete(UObject *&Object, DWORD KeepFlags, UBOOL IgnoreReference);
};

// UObject::SerializeRootSet (0x3dc650): everything that the root objects and the objects with one of the flags use. The
// name of the last parameter is invented.
void UCollectedObject::SerializeRootSet(FArchive &Ar, DWORD KeepFlags, DWORD RequiredFlags, UBOOL KeepsClasses)
{
    Ar << GObjRoot;
    for (TObjectIterator<UObject> It; It; ++It) {
        if (((It->GetFlags() & KeepFlags) || (KeepsClasses && (It->GetClass()->ClassFlags & CLASS_KeepObjects)))
            && (It->GetFlags() & RequiredFlags) == RequiredFlags) {
            UObject *Object = *It;
            Ar << Object;
        }
    }
}

// UObject::CollectGarbage (0x3dc720): destroys the objects that are no longer in use
void UCollectedObject::CollectGarbage(DWORD KeepFlags, UBOOL KeepsClasses)
{
    FArchiveTagUsed TagUsedAr;
    SerializeRootSet(TagUsedAr, KeepFlags, RF_TagGarbage, KeepsClasses);
    PurgeGarbage();
}

// UObject::IsReferenced (0x3dc750): whether an object is in use, if asked without the one reference that is given
UBOOL UCollectedObject::IsReferenced(UObject *&Object, DWORD KeepFlags, UBOOL IgnoreReference)
{
    UObject *OriginalObject = Object;
    if (IgnoreReference)
        Object = 0;
    FArchiveTagUsed TagUsedAr;
    OriginalObject->ClearFlags(RF_TagGarbage);
    SerializeRootSet(TagUsedAr, KeepFlags, RF_TagGarbage, 0);
    Object = OriginalObject;
    return (OriginalObject->GetFlags() & RF_Unreachable) == 0;
}

// UObject::AttemptDelete (0x3dc7b0): destroys one object if nothing uses it and it is not compiled into the program
UBOOL UCollectedObject::AttemptDelete(UObject *&Object, DWORD KeepFlags, UBOOL IgnoreReference)
{
    if (!(Object->GetFlags() & RF_Native) && !IsReferenced(Object, KeepFlags, IgnoreReference)) {
        PurgeGarbage();
        return 1;
    }
    return 0;
}
