// valid_profiles.cpp -- the profiles that can be loaded
//
// The names are invented where the headers do not say otherwise.
#include "profile_reading.h"

// CProfileManager::AddValidProfiles -- the names of the folders that hold a readable profile
UBOOL CProfileManager::AddValidProfiles(TArray<FString> &Names)
{
    if (!GFileManager) {
        return 0;
    }
    FString Path = GSys->ProfilePath;
    Path += L"\\*.*";
    TArray<FString> Folders = GFileManager->FindFiles(*Path, 0, 1);
    for (INT i = 0; i < Folders.Num(); i++) {
        check(i < Folders.Num());
        FString Name = Folders(i);
        if (IsProfileValid(Name)) {
            new(Names) FString(Name);
        }
    }
    Folders.Empty();
    return 1;
}

// CProfileManager::GetLastProfile -- the name of the profile that was written last
bool CProfileManager::GetLastProfile(FString &Name)
{
    if (!GFileManager) {
        return false;
    }
    TArray<FString> Names;
    if (AddValidProfiles(Names) && Names.Num() > 0) {
        TArray<FString> Files;
        for (INT i = 0; i < Names.Num(); i++) {
            new(Files) FString(GetProfileFile(Names(i)));
        }
        Name = Names(GFileManager->VirtualSlot10((INT)&Files, 1));
        return true;
    }
    return false;
}
