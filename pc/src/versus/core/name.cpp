// name.cpp -- the name table's text file: extra names read at startup, written at exit
//
// Each line of FNames.txt holds a name, its index and its flags, set apart by the character 0xa7.

#include "../object/name_registry.h"
#include "app_memzero.h"
#include "archive.h"
#include "name_table.h"
#include "file_manager.h"
#include "output_device.h"
#include "core_globals.h"
#include "array_add.h"

extern "C" __declspec(dllimport) char *__cdecl strchr(const char *Text, int Find);
extern "C" __declspec(dllimport) int __cdecl atoi(const char *Text);
extern "C" __declspec(dllimport) int __cdecl sprintf(char *Dest, const char *Format, ...);

TCHAR *appFromAnsi(const ANSICHAR *Str, TCHAR *UCh);
ANSICHAR *appToAnsi(const TCHAR *Str, ANSICHAR *ACh);

inline INT appStrlen(const TCHAR *Text) { return wcslen(Text); }
inline TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Src) { return wcscpy(Dest, Src); }

enum { NAME_SIZE = 64, NAME_SEPARATOR = 0xa7 };

// AllocateNameEntry, inline here in retail
inline FNameEntry *NewNameEntry(const TCHAR *Name, DWORD Index, DWORD Flags, FNameEntry *HashNext)
{
    FNameEntry *NameEntry = (FNameEntry *)GMalloc->Malloc(
        sizeof(FNameEntry) - (NAME_SIZE - appStrlen(Name) - 1) * sizeof(TCHAR), L"NameEntry");
    NameEntry->Index = Index;
    NameEntry->Flags = Flags;
    NameEntry->HashNext = HashNext;
    appStrcpy(NameEntry->Name, Name);
    return NameEntry;
}

// LoadNamesFromFile
void LoadNamesFromFile()
{
    FArchive *Ar = GFileManager->CreateFileReader(L"FNames.txt", 0, 0, 0);
    if (!Ar)
        return;
    while (!Ar->AtEnd()) {
        ANSICHAR Line[128];
        ANSICHAR *Char = Line;
        appMemzero(Char, sizeof(Line));
        do {
            Ar->Serialize(Char, 1);
            Char++;
        } while (Char[-1] != '\n' && Char[-2] != '\r');
        Char[-2] = 0;

        if (Line[0]) {
            TCHAR WideName[128];
            ANSICHAR *IndexText = strchr(Line, (ANSICHAR)NAME_SEPARATOR);
            IndexText[-1] = 0;
            TCHAR *Name = appFromAnsi(Line, WideName);
            IndexText++;
            ANSICHAR *FlagsText = strchr(IndexText, (ANSICHAR)NAME_SEPARATOR);
            FlagsText[-1] = 0;
            INT Index = atoi(IndexText);
            FlagsText++;
            DWORD Flags = atoi(FlagsText);
            FName Existing(Name, FNAME_Find);
            if (Existing == NAME_None)
                FName::Hardcode(NewNameEntry(Name, Index, Flags, 0));
        }
    }
    delete Ar;
}

// The flags of a name that FNames.txt lists, and those its line leaves out.
enum { NAMEFILE_Listed = 0x24000000, NAMEFILE_Omitted = 0x412 };

// SaveNamesToFile, name invented
void SaveNamesToFile()
{
    FArchive *Ar = GFileManager->CreateFileWriter(L"FNames.txt", 4, GNull, 0);
    if (!Ar)
        return;
    for (INT i = 0; i < FName::Names.Num(); i++) {
        FNameEntry *Entry = FName::Names(i);
        if (!Entry)
            continue;
        DWORD Flags = Entry->Flags;
        if (Flags & NAMEFILE_Listed) {
            ANSICHAR Line[128];
            ANSICHAR AnsiName[128];
            const ANSICHAR *Text = appToAnsi(Entry->Name, AnsiName);
            sprintf(Line, "%s \xa7 %i \xa7 %i\r\n", Text, i, Flags & ~NAMEFILE_Omitted);
            for (ANSICHAR *Char = Line; *Char; Char++)
                Ar->Serialize(Char, 1);
        }
    }
    delete Ar;
}

// The run's mode; the names file is written in modes 1 and 6.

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

// ExitNames: FName::StaticExit, name invented for the function
void ExitNames()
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

// Scaffolding for the link, not part of the units.
void Driver_NameFile()
{
    LoadNamesFromFile();
    SaveNamesToFile();
}

void Driver_NameExit(FOutputDevice &Ar)
{
    ExitNames();
    LogNameHashStatistics(Ar);
}

// Never a unit of its own.

// The link reads the functions below as context. Other sources record them.

DWORD appStrihash(const TCHAR *Data);

inline INT appStrcmp(const TCHAR *A, const TCHAR *B)
{
    return wcscmp(A, B);
}

// FName::Hardcode
__declspec(noinline) void FName::Hardcode(FNameEntry *AutoName)
{
    for (INT i = FName::Names.Num(); i <= AutoName->Index; i++)
        FName::Names(FName::Names.Add(1)) = 0;

    if (FName::Names(AutoName->Index)
        && appStrcmp(FName::Names(AutoName->Index)->Name, AutoName->Name) == 0) {
        GMalloc->Free(AutoName);
        return;
    }
    FName::Names(AutoName->Index) = AutoName;

    INT Hash = appStrihash(AutoName->Name) & 4095;
    AutoName->HashNext = FName::NameHash[Hash];
    FName::NameHash[Hash] = AutoName;
}
