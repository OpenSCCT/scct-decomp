// versus_name_exit.cpp -- the end of the name table, and a report of how its hash is filled

#include "versus_name_registry.h"
#include "versus_core_name_table.h"

class FOutputDevice {
public:
    virtual void Serialize(const TCHAR *Text, EName Event) = 0;
    void __cdecl Logf(const TCHAR *Format, ...);
};

// The run's mode; the names file is written in modes 1 and 6.
extern DWORD GUnknown_96910;

void SaveNamesToFile();

// Frees an array's memory and leaves it empty.
template<class T> inline void EmptyArray(TArray<T> &Array)
{
    Array.ArrayNum = 0;
    if (Array.Data) {
        GMalloc->Free(Array.Data);
        Array.Data = 0;
        Array.ArrayMax = 0;
    }
}

// FName::StaticExit, name invented for the function at 0x3b3b0
void UnnamedExit_3b3b0()
{
    if (GUnknown_96910 == 1 || GUnknown_96910 == 6)
        SaveNamesToFile();
    for (INT i = 0; i < FName::Names.Num(); i++)
        if (FName::Names(i))
            GMalloc->Free(FName::Names(i));
    EmptyArray(FName::Names);
    EmptyArray(FName::Available);
    FName::Initialized = 0;
}

// LogNameHashStatistics, name invented
void LogNameHashStatistics(FOutputDevice &Ar)
{
    INT UsedBins = 0;
    INT NameCount = 0;
    for (INT i = 0; i < sizeof(FName::NameHash) / sizeof(FName::NameHash[0]); i++) {
        if (FName::NameHash[i])
            UsedBins++;
        for (FNameEntry *Entry = FName::NameHash[i]; Entry; Entry = Entry->HashNext)
            NameCount++;
    }
    Ar.Logf(L"Hash: %i names, %i/%i hash bins", NameCount, UsedBins, 4096);
}

// Scaffolding for the link, not part of the unit.
void Driver_NameExit(FOutputDevice &Ar)
{
    UnnamedExit_3b3b0();
    LogNameHashStatistics(Ar);
}
