// versus_object_tag_operators.cpp -- how the archives that mark objects and names treat what they meet

#include "versus_object_archive.h"
#include "versus_core_name_table.h"

void __cdecl appMemcpy(void *Dest, const void *Src, INT Count);

enum { RF_EliminateObject = 0x00000400 };       // guess: references to the object are cleared

extern INT GSerializedCount;            // at 0x10c925fc; objects met so far; name invented

// Clears flags of an object.
inline void ClearObjectFlags(UObject *Object, DWORD Flags)
{
    Object->ObjectFlags &= ~Flags;
}

// The archive that finds the objects still in use.
class FArchiveTagUsed : public FArchive {
public:
    FArchive &operator<<(UObject *&Object);
    FArchive &operator<<(FName &Name);

private:
    UObject *Context;                   // the object being serialized
};

// The linker's table of how often the package refers to each name.
struct FSaveTables {
    BYTE unk_0[0xf4];
    INT *NameIndices;
};

// The archive that finds what a package has to import.
class FArchiveSaveTagImports : public FArchive {
public:
    FArchive &operator<<(FName &Name);

private:
    DWORD ContextFlags;
    FSaveTables *Linker;
};

// FArchiveSaveTagImports::operator<<
FArchive &FArchiveSaveTagImports::operator<<(FName &Name)
{
    FName::Names(Name.GetIndex())->Flags |= RF_TagExp | ContextFlags;
    Linker->NameIndices[Name.GetIndex()]++;
    return *this;
}

// FArchiveTagUsed::operator<<
FArchive &FArchiveTagUsed::operator<<(UObject *&Res)
{
    GSerializedCount++;
    UObject *Object;
    appMemcpy(&Object, &Res, sizeof(Object));
    if (Object) {
        if (Object->GetFlags() & RF_EliminateObject) {
            Object = 0;
        } else if (Object->GetFlags() & RF_Unreachable) {
            ClearObjectFlags(Object, RF_Unreachable | 0x40000000);
            if (Object->GetFlags() & RF_TagGarbage) {
                UObject *OriginalContext = Context;
                Context = Object;
                Object->Serialize(*this);
                Context = OriginalContext;
            }
        }
    }
    appMemcpy(&Res, &Object, sizeof(Object));
    return *this;
}

// FArchiveTagUsed::operator<<
FArchive &FArchiveTagUsed::operator<<(FName &Name)
{
    FName::Names(Name.GetIndex())->Flags &= ~RF_Unreachable;
    return *this;
}
