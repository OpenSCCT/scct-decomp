// player_profile_keyboard.cpp -- reads a player's keyboard configuration file
#include "player_profile_keyboard.h"
#include "../../core/memory_allocator.h"
#include "../../core/name_table.h"

// USPlayerProfile::LoadKeyboard: every input object takes its bindings from the player's file, or
// from the default one when the player has none.
void USPlayerProfile::LoadKeyboard(const TCHAR *ProfileName, BYTE ConfigNumber)
{
    bKeyboardConfigHasChanged = 1;

    TCHAR Filename[400];
    TCHAR IniName[256];
    appSprintf(Filename, L"%s\\%s_kbd_%u", GProfileDirectory, ProfileName, ConfigNumber);
    wcscpy(IniName, Filename);
    wcscat(IniName, L".ini");
    if (GFileManager->FileSize(IniName) == -1)
        appSprintf(Filename, L"Default_kbd_%u", ConfigNumber);

    for (TObjectIterator<UInput> It; It; ++It) {
        It->FreeBindings();
        GConfig->SetString(ANSI_TO_TCHAR("Engine.Input"), 0, ANSI_TO_TCHAR("IK_MouseX"),
                           ANSI_TO_TCHAR("Axis aMouseX Speed=6.0"), Filename);
        GConfig->SetString(ANSI_TO_TCHAR("Engine.Input"), 0, ANSI_TO_TCHAR("IK_MouseY"),
                           ANSI_TO_TCHAR("Axis aMouseY Speed=6.0"), Filename);
        GConfig->SetString(ANSI_TO_TCHAR("Engine.Input"), 0, ANSI_TO_TCHAR("IK_MouseWheelDown"),
                           ANSI_TO_TCHAR("WheelDown"), Filename);
        GConfig->SetString(ANSI_TO_TCHAR("Engine.Input"), 0, ANSI_TO_TCHAR("IK_MouseWheelUp"),
                           ANSI_TO_TCHAR("WheelUp"), Filename);
        GConfig->SetString(ANSI_TO_TCHAR("Engine.Input"), 0, ANSI_TO_TCHAR("IK_Escape"),
                           ANSI_TO_TCHAR("ShowMenu"), Filename);
        GConfig->SetString(ANSI_TO_TCHAR("Engine.Input"), 0, ANSI_TO_TCHAR("IK_F5"),
                           ANSI_TO_TCHAR("Talk"), Filename);
        GConfig->SetString(ANSI_TO_TCHAR("Engine.Input"), 0, ANSI_TO_TCHAR("IK_F6"),
                           ANSI_TO_TCHAR("TeamTalk"), Filename);
        It->LoadConfig(0, It->Class, Filename);
        FName ConfigName(Filename, FNAME_Add);
        It->Class->ClassConfigName = ConfigName;
        It->RefreshBindings();
    }
}

// USPlayerProfile::SaveKeyboard
void USPlayerProfile::SaveKeyboard(const TCHAR *ProfileName, BYTE ConfigNumber)
{
    TCHAR Filename[400];
    appSprintf(Filename, L"%s\\%s_kbd_%u", GProfileDirectory, ProfileName, ConfigNumber);
    for (TObjectIterator<UInput> It; It; ++It)
        It->SaveConfig(0x4000, Filename, 1);
}

// Scaffolding for the link, not part of the units.
void Driver_player_profile_keyboard(USPlayerProfile **Profiles, const TCHAR *Name)
{
    Profiles[0]->LoadKeyboard(Name, Profiles[0]->SelectedKeyboard);
    Profiles[1]->LoadKeyboard(Name + 1, Profiles[2]->SelectedKeyboard);
}

// Never a unit of its own: the body follows the unit versus-vd-1ff70, so that the link gives it the
// convention it has in retail.

// The link reads the functions below as context. Other sources record them.
extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);

DWORD appStrihash(const TCHAR *Text);

// The flag that FNAME_Intrinsic gives a name. The name is invented.
enum { NAMEFLAG_4000000 = 0x04000000 };

FNameEntry *AllocateNameEntry(const TCHAR *Name, DWORD Index, DWORD Flags,
                              FNameEntry *HashNext)
{
    FNameEntry *Entry = (FNameEntry *)GMalloc->Malloc(
        sizeof(FNameEntry) - (64 - wcslen(Name) - 1) * sizeof(TCHAR), L"FNameEntry");
    Entry->Index = Index;
    Entry->Flags = Flags;
    Entry->HashNext = HashNext;
    wcscpy(Entry->Name, Name);
    return Entry;
}

// FName::FName: finds the name in the table, or adds it
FName::FName(const TCHAR *Name, EFindName FindType)
{
    if (!Name[0]) {
        Index = 0;
        return;
    }
    INT iHash = appStrihash(Name) & 4095;
    for (FNameEntry *Hash = NameHash[iHash]; Hash; Hash = Hash->HashNext) {
        if (_wcsicmp(Name, Hash->Name) == 0) {
            Index = Hash->Index;
            if (FindType == FNAME_Intrinsic)
                Names(Index)->Flags |= NAMEFLAG_4000000;
            return;
        }
    }
    if (FindType == FNAME_Find) {
        Index = 0;
        return;
    }
    if (Available.Num()) {
        Index = Available(Available.Num() - 1);
        Available.FArray::Remove(Available.Num() - 1, 1, sizeof(INT));
    } else {
        Index = Names.FArray::Add(1, sizeof(FNameEntry *));
    }
    NameHash[iHash] = AllocateNameEntry(Name, Index, 0, NameHash[iHash]);
    Names(Index) = NameHash[iHash];
    if (FindType == FNAME_Intrinsic)
        Names(Index)->Flags |= NAMEFLAG_4000000;
}

void Driver_player_profile_keyboard_save(USPlayerProfile **Profiles, const TCHAR *Name)
{
    Profiles[0]->SaveKeyboard(Name, Profiles[0]->SelectedKeyboard);
    Profiles[1]->SaveKeyboard(Name + 1, Profiles[2]->SelectedKeyboard);
}
