// object_saving.cpp -- the orders in which a package's names, imports and exports are saved
//
// The executable does not name these functions or the global. LinkerNameSort, LinkerImportSort,
// LinkerExportSort and GTempSave follow common usage for this engine and are not confirmed by
// evidence. SavePackage passes the functions to qsort.

#include "object_saving.h"
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/archive.h"
#include "object.h"
#include "../core/containers.h"

struct UnnamedOwner_1b9a0
{
    char unk_0[0xe8];
    INT *Counts;        // +0xe8, indexed by UObject::Index
};

// FArchiveTagUsed_1b9a0
class FArchiveTagUsed_1b9a0 : public FArchive
{
public:
    INT unk_40;
    UnnamedOwner_1b9a0 *Owner; // +0x44
    FArchive &operator<<(UObject *&Obj);
};

FArchive &FArchiveTagUsed_1b9a0::operator<<(UObject *&Obj)
{
    if (Obj && !Obj->IsPendingKill())
    {
        if (!(Obj->ObjectFlags & 0x4000) || (Obj->ObjectFlags & 4))
        {
            Owner->Counts[Obj->Index]++;
            if (!(Obj->ObjectFlags & 0x10))
            {
                Obj->ObjectFlags |= 8;
                if (!(Obj->ObjectFlags & 0x400000))
                    Obj->ObjectFlags |= 0x40000;
                if (!(Obj->ObjectFlags & 0x100000))
                    Obj->ObjectFlags |= 0x10000;
                if (!(Obj->ObjectFlags & 0x200000))
                    Obj->ObjectFlags |= 0x20000;
                UObject *Outer = Obj->Outer;
                if (Outer)
                    *this << Outer;
            }
        }
    }
    return *this;
}

// LinkerNameSort: the names the saved objects use most come first.
INT __cdecl LinkerNameSort(const void *A, const void *B)
{
    return GTempSave->MapName((FName *)B) - GTempSave->MapName((FName *)A);
}

// LinkerImportSort: the same order for the imports.
INT __cdecl LinkerImportSort(const void *A, const void *B)
{
    return GTempSave->MapObject(((FObjectImport *)B)->XObject)
        - GTempSave->MapObject(((FObjectImport *)A)->XObject);
}

// LinkerExportSort: the same order for the exports.
INT __cdecl LinkerExportSort(const void *A, const void *B)
{
    return GTempSave->MapObject(((FObjectExport *)B)->Object)
        - GTempSave->MapObject(((FObjectExport *)A)->Object);
}

// Context for the link, never a unit of its own.

// The link reads the functions below as context. Other sources record them.
INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

// UseCallees: name and body are ours
void UseCallees(FArray &Array, TArray<TCHAR> &Text, TArray<BYTE> &Bytes, TCHAR *Buffer)
{
    Array.Remove(1, 2, 3);
    Array.Empty(1, 2);
    Array.~FArray();
    Text.Remove(1, 2);
    Text.~TArray();
    Bytes.~TArray();
    appSprintf(Buffer, Buffer, 1);
}
