// versus_linker_constructors_link.cpp -- FArray::Add (0x44e0), linked in as context for the linker
// constructors. Not a unit. Its address is taken because the original link had users that kept the
// ordinary calling convention.
#include "versus_linker_tables.h"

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
