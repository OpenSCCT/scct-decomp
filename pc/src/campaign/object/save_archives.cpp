// save_archives.cpp -- marking what goes into a package, and the order of its tables
#include "class.h"
#include "save_archives.h"

// UObject::IsIn: whether an object lies in another one, however deep. Every object lies in no object.
// VIEW: part of UObject, to be joined with object.h
inline UBOOL UObject::IsIn(UObject *SomeOuter) const
{
    for (UObject *It = GetOuter(); It; It = It->GetOuter())
        if (It == SomeOuter)
            return 1;
    return SomeOuter == 0;
}

// An object is loaded for every kind of program that it does not forbid. The name is invented.
#define SET_LOAD_CONTEXT_FLAGS(Object)                      \
    if (!((Object)->GetFlags() & RF_NotForEdit))            \
        (Object)->SetFlags(RF_LoadForEdit);                 \
    if (!((Object)->GetFlags() & RF_NotForClient))          \
        (Object)->SetFlags(RF_LoadForClient);               \
    if (!((Object)->GetFlags() & RF_NotForServer))          \
        (Object)->SetFlags(RF_LoadForServer);

// FArchiveSaveTagExports::FArchiveSaveTagExports (0x3d6d40): a saving archive that outlives the session
FArchiveSaveTagExports::FArchiveSaveTagExports(UObject *InOuter) : Outer(InOuter)
{
    ArIsSaving = ArIsPersistent = 1;
}

// FArchiveSaveTagExports::operator<< (0x3d7d90): an object inside the outer one becomes an export, with all that it uses
FArchive &FArchiveSaveTagExports::operator<<(UObject *&Object)
{
    if (Object && Object->IsIn(Outer) && !(Object->GetFlags() & (RF_Transient | RF_TagExp))) {
        Object->SetFlags(RF_TagExp);
        SET_LOAD_CONTEXT_FLAGS(Object)
        UObject *ObjectClass = Object->GetClass();
        UObject *ObjectOuter = Object->GetOuter();
        *this << ObjectClass << ObjectOuter;
        Object->Serialize(*this);
    }
    return *this;
}

// FArchiveSaveTagImports::FArchiveSaveTagImports (0x3d6e70): a saving archive that counts into a linker
FArchiveSaveTagImports::FArchiveSaveTagImports(ULinkerSave *InLinker, DWORD InContextFlags)
    : ContextFlags(InContextFlags), Linker(InLinker)
{
    ArIsSaving = ArIsPersistent = 1;
}

// FArchiveSaveTagImports::operator<< (0x3d7e90): counts an object. One that is no export becomes an import, and so do
// the objects that it lies in.
FArchive &FArchiveSaveTagImports::operator<<(UObject *&Object)
{
    if (Object && !Object->IsPendingKill()) {
        if (!(Object->GetFlags() & RF_Transient) || (Object->GetFlags() & RF_Public)) {
            Linker->ObjectIndices(Object->GetIndex())++;
            if (!(Object->GetFlags() & RF_TagExp)) {
                Object->SetFlags(RF_TagImp);
                SET_LOAD_CONTEXT_FLAGS(Object)
                UObject *ObjectOuter = Object->GetOuter();
                if (ObjectOuter)
                    *this << ObjectOuter;
            }
        }
    }
    return *this;
}

// FArchiveSaveTagImports::operator<< (0x3d7f50): counts a name and marks its entry
FArchive &FArchiveSaveTagImports::operator<<(FName &Name)
{
    FName::Names(Name.GetIndex())->Flags |= RF_TagExp | ContextFlags;
    Linker->NameIndices(Name.GetIndex())++;
    return *this;
}
