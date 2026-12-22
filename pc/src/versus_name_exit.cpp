// versus_name_exit.cpp -- the end of the name table, and a report of how its hash is filled

#include "versus_name_registry.h"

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
    for (INT i = 0; i < FName_Names.Num(); i++)
        if (FName_Names(i))
            GMalloc->Free(FName_Names(i));
    EmptyArray(FName_Names);
    EmptyArray(FName_Available);
    FName::Initialized = 0;
}

// LogNameHashStatistics, name invented
void LogNameHashStatistics(FOutputDevice &Ar)
{
    INT UsedBins = 0;
    INT NameCount = 0;
    for (INT i = 0; i < sizeof(FName_NameHash) / sizeof(FName_NameHash[0]); i++) {
        if (FName_NameHash[i])
            UsedBins++;
        for (FNameEntry *Entry = FName_NameHash[i]; Entry; Entry = Entry->HashNext)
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
