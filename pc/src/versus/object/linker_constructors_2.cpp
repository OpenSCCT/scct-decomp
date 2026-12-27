// linker_constructors_2.cpp -- constructing the part that both package linkers share

#include "linker_tables.h"

// ULinker::ULinker: Success holds a marker until the linker is ready, and the context flags say
// which objects this program loads.
ULinker::ULinker(UObject *InRoot, const TCHAR *InFilename)
    : LinkerRoot(InRoot), Success(123456), Filename(InFilename), ContextFlags(0)
{
    if (GIsClient)
        ContextFlags |= RF_LoadForClient;
    if (GIsServer)
        ContextFlags |= RF_LoadForServer;
}

// Scaffolding for the link, not part of the unit.
enum EInternal { EC_Internal };
inline void *operator new(unsigned int, EInternal *Mem) { return Mem; }

void Driver_LinkerConstructors(void *Memory, UObject *Root, const TCHAR *Filename)
{
    new((EInternal *)Memory) ULinker(Root, Filename);
    new((EInternal *)Memory) ULinker(Root, 0);
}

// The link reads the functions below as context. Other sources record them.

INT FArray::Add(INT Count, INT ElementSize)
{
    INT Index = ArrayNum;
    if ((ArrayNum += Count) > ArrayMax) {
        ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
        if (!Data)
            Data = GMalloc->Malloc(ArrayMax * ElementSize, L"FArray::Add");
        else
            Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
    }
    return Index;
}

void Escape(void *);
void Driver_LinkerArrays()
{
    INT (FArray::*Function)(INT, INT) = &FArray::Add;
    Escape(&Function);
}

// The table serializers have other callers in the original.
void Driver_LinkerTables(FArchive &Ar, FObjectImport *Import, FObjectExport *Export,
                         FPackageFileSummary *Summary, FNameEntry *Entry)
{
    Escape(&(Ar << *Summary));
    Escape(&(Ar << *Import));
    Escape(&(Ar << *Export));
    Escape(&(Ar << *Entry));
    Escape(&(Ar << Import[1]));
    Escape(&(Ar << Export[1]));
}
