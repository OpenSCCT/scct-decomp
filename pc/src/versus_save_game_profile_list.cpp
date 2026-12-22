// versus_save_game_profile_list.cpp -- the list of profile files the PC save game device finds
#include "versus_save_game_device.h"

inline const TCHAR *appStrchr(const TCHAR *Text, INT Find)
{
    return wcschr(Text, Find);
}

// Texts this file refers to by address: retail keeps a copy for each use.
extern TCHAR GIniPattern[];             // L"*.ini"
extern TCHAR GPathSeparator[];          // L"\\"
extern TCHAR GProfileSuffix[];          // L"_prf.ini"
extern TCHAR GProfileSuffixCut[];       // L"_prf.ini"
extern TCHAR GProfileNameCharacters[];  // digits, lower and upper case letters, L"_-"

extern TCHAR GProfileDirectory[];       // RVA 0x391d40, invented name

// UPCSaveGameDevice::GetProfileList
void UPCSaveGameDevice::GetProfileList()
{
    TCHAR Pattern[256];
    appSprintf(Pattern, GIniPattern);
    Profiles.Empty();

    TCHAR Name[400] = L"";
    wcscat(Name, GProfileDirectory);
    wcscat(Name, GPathSeparator);
    wcscat(Name, Pattern);
    TArray<FString> Files = GFileManager->FindFiles(Name, 1, 0);
    for (INT i = 0; i < Files.Num(); i++) {
        wcscpy(Name, *Files(i));
        if (wcsstr(Name, GProfileSuffix)) {
            bool bValid = true;
            *wcsstr(Name, GProfileSuffixCut) = 0;
            if ((INT)wcslen(Name) > 15)
                bValid = false;
            for (INT j = 0; j < (INT)wcslen(Name) && bValid; j++)
                if (!appStrchr(GProfileNameCharacters, Name[j]))
                    bValid = false;
            if (bValid)
                new (Profiles) FString(Name);
        }
    }
    FinishOperation(CurrentOperation());
}

// Scaffolding for the link, not part of the unit.
void Escape(void *Place);
void Driver_Empty(TArray<FString> &A, TArray<FString> &B)
{
    Escape(&GMalloc);
    A.Empty();
    B.Empty(4);
}

void Driver_List(UPCSaveGameDevice *A, UPCSaveGameDevice *B)
{
    A->GetProfileList();
    B->GetProfileList();
}
