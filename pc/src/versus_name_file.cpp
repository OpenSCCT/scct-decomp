// versus_name_file.cpp -- the name table's text file: extra names read at startup, written at exit
//
// Each line of FNames.txt holds a name, its index and its flags, set apart by the character 0xa7.

#include "versus_name_registry.h"
#include "versus_app_memzero.h"

class FOutputDevice;
extern FOutputDevice *GNull;

// The file archive, as far as these functions use it.
class FArchive {
public:
    virtual ~FArchive() = 0;
    virtual void Serialize(void *Data, INT Num) = 0;
    virtual void VirtualSlot2() = 0;
    virtual void VirtualSlot3() = 0;
    virtual void VirtualSlot4() = 0;
    virtual void VirtualSlot5() = 0;
    virtual void VirtualSlot6() = 0;
    virtual void VirtualSlot7() = 0;
    virtual void VirtualSlot8() = 0;
    virtual void VirtualSlot9() = 0;
    virtual INT Tell() = 0;
    virtual INT TotalSize() = 0;
    virtual UBOOL AtEnd() = 0;
};

class FFileManager {
public:
    virtual void VirtualSlot0() = 0;
    virtual void VirtualSlot1() = 0;
    virtual FArchive *CreateFileReader(const TCHAR *Filename, DWORD Flags, FOutputDevice *Error,
                                       DWORD unk_4) = 0;
    virtual FArchive *CreateFileWriter(const TCHAR *Filename, DWORD Flags, FOutputDevice *Error,
                                       DWORD unk_4) = 0;
};
extern FFileManager *GFileManager;

typedef char ANSICHAR;
extern "C" __declspec(dllimport) char *__cdecl strchr(const char *Text, int Find);
extern "C" __declspec(dllimport) int __cdecl atoi(const char *Text);
extern "C" __declspec(dllimport) int __cdecl sprintf(char *Dest, const char *Format, ...);

TCHAR *appFromAnsi(const ANSICHAR *Str, TCHAR *UCh);
ANSICHAR *appToAnsi(const TCHAR *Str, ANSICHAR *ACh);

inline INT appStrlen(const TCHAR *Text) { return wcslen(Text); }
inline TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Src) { return wcscpy(Dest, Src); }

extern const TCHAR Tag_NameEntry[];     // L"NameEntry"
extern const ANSICHAR NameLineFormat[]; // "%s \xa7 %i \xa7 %i\r\n", at 0x10c6f800

enum { NAME_SIZE = 64, NAME_SEPARATOR = 0xa7 };

// AllocateNameEntry, inline here in retail
inline FNameEntry *NewNameEntry(const TCHAR *Name, DWORD Index, DWORD Flags, FNameEntry *HashNext)
{
    FNameEntry *NameEntry = (FNameEntry *)GMalloc->Malloc(
        sizeof(FNameEntry) - (NAME_SIZE - appStrlen(Name) - 1) * sizeof(TCHAR), Tag_NameEntry);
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
    for (INT i = 0; i < FName_Names.Num(); i++) {
        FNameEntry *Entry = FName_Names(i);
        if (!Entry)
            continue;
        DWORD Flags = Entry->Flags;
        if (Flags & NAMEFILE_Listed) {
            ANSICHAR Line[128];
            ANSICHAR AnsiName[128];
            const ANSICHAR *Text = appToAnsi(Entry->Name, AnsiName);
            sprintf(Line, NameLineFormat, Text, i, Flags & ~NAMEFILE_Omitted);
            for (ANSICHAR *Char = Line; *Char; Char++)
                Ar->Serialize(Char, 1);
        }
    }
    delete Ar;
}

// Scaffolding for the link, not part of the unit.
void Driver_NameFile()
{
    LoadNamesFromFile();
    SaveNamesToFile();
}
