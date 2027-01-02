// name_table_exit.cpp -- the end of the name table and of single names
#include "name.h"
#include "../core/containers.h"

DWORD appStrihash(const ANSICHAR *Data);        // 0x3d4230

// VIEW: part of FName, to be joined with name.h
struct FNameTable : public FName {
    static void StaticExit();
    static void DeleteEntry(INT Index);
};

// FName::StaticExit (0x3d6920): frees all entries and the table. The name is that of Versus.
void FNameTable::StaticExit()
{
    for (INT i = 0; i < Names.Num(); i++)
        if (Names(i))
            GMalloc->Free(Names(i));
    Names.Empty();
    Available.Empty();
    Initialized = 0;
}

// FName::DeleteEntry (0x3d69b0): takes an entry out of its hash bucket and frees it. The index can be used again. The
// name is that of Versus.
void FNameTable::DeleteEntry(INT Index)
{
    FNameEntry *NameEntry = Names(Index);
    INT Hash = appStrihash(NameEntry->Name) & (ARRAY_COUNT(NameHash) - 1);
    FNameEntry **HashLink;
    for (HashLink = &NameHash[Hash]; *HashLink && *HashLink != NameEntry; HashLink = &(*HashLink)->HashNext)
        ;
    *HashLink = (*HashLink)->HashNext;
    GMalloc->Free(NameEntry);
    Names(Index) = 0;
    Available.AddItem(Index);
}
