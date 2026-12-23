// versus_save_game_profile_list.cpp -- the list of profile files the PC save game device finds
#include "versus_save_game_device.h"
#include "versus_profile_directory.h"

inline const TCHAR *appStrchr(const TCHAR *Text, INT Find)
{
    return wcschr(Text, Find);
}

// UPCSaveGameDevice::GetProfileList
void UPCSaveGameDevice::GetProfileList()
{
    TCHAR Pattern[256];
    appSprintf(Pattern, L"*.ini");
    Profiles.Empty();

    TCHAR Name[400] = L"";
    wcscat(Name, GProfileDirectory);
    wcscat(Name, L"\\");
    wcscat(Name, Pattern);
    TArray<FString> Files = GFileManager->FindFiles(Name, 1, 0);
    for (INT i = 0; i < Files.Num(); i++) {
        wcscpy(Name, *Files(i));
        if (wcsstr(Name, L"_prf.ini")) {
            bool bValid = true;
            *wcsstr(Name, L"_prf.ini") = 0;
            if ((INT)wcslen(Name) > 15)
                bValid = false;
            for (INT j = 0; j < (INT)wcslen(Name) && bValid; j++)
                if (!appStrchr(L"1234567890abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_-",
                    Name[j]))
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
