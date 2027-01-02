// profile_reading.h -- the bodies of the functions that read and check a profile
//
// VIEW: copies of functions of profile_manager.cpp and profile_maps.cpp. The compiler knows in
// CProfileManager::AddValidProfiles that none of them keeps a pointer to the name, so that their bodies
// stood in the same file. The names are invented where the other headers do not say otherwise.
#ifndef CAMPAIGN_ENGINE_PROFILE_READING_H
#define CAMPAIGN_ENGINE_PROFILE_READING_H

#include "player_profile_views.h"
#include "../core/app_text.h"
#include "../core/array_iterator.h"
#include "../core/compiled_out_check.h"
#include "../core/config_cache.h"
#include "../core/file_manager.h"
#include "../core/fstring_inline.h"
#include "../menus/map_list.h"
#include "../object/system_object.h"

// The version of the profiles that this program writes and reads.
enum { PROFILE_VERSION = 14 };

extern const TCHAR *SavedGameExtension;     // 0x111c2228: ".sav"

// GetProfileFolder -- the folder of a profile
inline FString GetProfileFolder(const FString &Name)
{
    FString Path = GSys->ProfilePath;
    if (Name != L"") {
        Path += L"\\";
        Path += *Name;
    }
    return Path;
}

// GetProfileFile -- the file of a profile
inline FString GetProfileFile(const FString &Name)
{
    return FString::Printf(L"%s\\%s.dat", *GetProfileFolder(Name), *Name);
}

// GetProfileIniFile -- the file of a player's key bindings and other settings
inline FString GetProfileIniFile(const FString &Name)
{
    return FString::Printf(L"%s\\%s.ini", *GetProfileFolder(Name), *Name);
}

// GetSaveFolder -- the folder of the saved games of a profile
inline FString GetSaveFolder(const FString &Name)
{
    FString Path = GSys->ProfilePath;
    if (Name != L"") {
        Path += L"\\";
        Path += *Name;
        Path += L"\\";
        Path += *GSys->SavePath;
    }
    return Path;
}

// GetSavedGameFile -- the file of a saved game
inline FString GetSavedGameFile(const FString &ProfileName, const FString &GameName)
{
    FString Path = GetSaveFolder(ProfileName);
    if (GameName != L"") {
        Path += L"\\";
        Path += *GameName;
        Path += SavedGameExtension;
    }
    return Path;
}

// CProfileManager::FileExists -- whether a file is there and holds something
inline UBOOL CProfileManager::FileExists(const FString &Path)
{
    TArray<FString> Files = GFileManager->FindFiles(*Path, 1, 0);
    if (Files.Num() <= 0) {
        return 0;
    }
    return GFileManager->FileSize(*Path) > 0;
}

// CProfileManager::HasProfile -- whether both files of a profile are there
inline UBOOL CProfileManager::HasProfile(const FString &Name)
{
    if (!GFileManager) {
        return 0;
    }
    FString File = GetProfileFile(Name);
    FString IniFile = GetProfileIniFile(Name);
    return FileExists(File) && FileExists(IniFile);
}

// CProfileManager::IsSavedGameValid -- whether a saved game has its file, a known map and a difficulty
inline UBOOL CProfileManager::IsSavedGameValid(const FString &ProfileName, const FSavedGame &Game)
{
    INT Error = 0;
    FString Path = GetSavedGameFile(ProfileName, Game.Name);
    if (!GFileManager->FileExists(*Path, (INT)&Error)) {
        return 0;
    }
    if (Error) {
        return 0;
    }
    if (!GMapList.Find(Game.MapId)) {
        return 0;
    }
    if (Game.Difficulty <= 0 || Game.Difficulty >= 4) {
        return 0;
    }
    return 1;
}

// CProfileManager::CheckProfile -- takes the saved games away that cannot be loaded
inline bool CProfileManager::CheckProfile(const FString &Name, CPlayerProfile *Profile)
{
    if (Profile->Version != PROFILE_VERSION) {
        return false;
    }
    for (TArrayIterator<FSavedGame> It(Profile->SavedGames); It; ++It) {
        if (!IsSavedGameValid(Name, *It)) {
            It.RemoveCurrent();
        }
    }
    return true;
}

// CPlayerProfile::GetMap -- the description of a map by its place in the list, or nothing
inline CMapInfo *CPlayerProfile::GetMap(INT Index, bool bCoop)
{
    if (Index < 0) {
        return 0;
    }
    if (bCoop) {
        if (Index >= CoopMaps.Num()) {
            return 0;
        }
        return GMapList.Find(CoopMaps(Index).MapId);
    }
    if (Index >= Maps.Num()) {
        return 0;
    }
    return GMapList.Find(Maps(Index).MapId);
}

// CProfileManager::CompleteProfile -- adds the maps that are new in the ini file to a profile
inline bool CProfileManager::CompleteProfile(const FString &Name, CPlayerProfile *Profile)
{
    if (Profile->Version != PROFILE_VERSION) {
        return false;
    }
    check(Profile->Version == PROFILE_VERSION);
    FString Key;
    FString MapName;
    bool bFound = true;
    INT i;
    for (i = 0; bFound; i++) {
        Key = FString::Printf(L"MissionSP[%i]", i);
        bFound = GConfig->GetString(L"MAPS", *Key, MapName, L"MapRotation") != 0;
        if (bFound) {
            CMapInfo *Map = GMapList.Find(*MapName);
            CMapInfo *OldMap = Profile->GetMap(i, false);
            if (Map) {
                if (!OldMap) {
                    Profile->Maps.AddItem(FMapProgress(Map->Id, 0));
                    FMapResult Result;
                    appMemzero(&Result, sizeof(Result));
                    Profile->Results.AddItem(Result);
                }
            } else {
                bFound = false;
            }
        }
    }
    bFound = true;
    for (i = 0; bFound; i++) {
        Key = FString::Printf(L"MissionCoop[%i]", i);
        bFound = GConfig->GetString(L"MAPS", *Key, MapName, L"MapRotation") != 0;
        if (bFound) {
            CMapInfo *Map = GMapList.Find(*MapName);
            CMapInfo *OldMap = Profile->GetMap(i, true);
            if (Map) {
                if (!OldMap) {
                    Profile->CoopMaps.AddItem(FMapProgress(Map->Id, 1));
                    FMapResult Result;
                    appMemzero(&Result, sizeof(Result));
                    Profile->CoopResults.AddItem(Result);
                }
            } else {
                bFound = false;
            }
        }
    }
    return CheckProfile(Name, Profile);
}

// CProfileManager::ReadProfile -- reads a profile from its file
inline UBOOL CProfileManager::ReadProfile(const FString &Name, CPlayerProfile *Profile)
{
    if (!GFileManager) {
        return 0;
    }
    if (!HasProfile(Name)) {
        return 0;
    }
    FString Path = GetProfileFile(Name);
    FArchive *Reader = GFileManager->CreateFileReader(*Path);
    if (!Reader) {
        return 0;
    }
    Profile->Clear();
    *Reader << *Profile;
    Reader->Close();
    delete Reader;
    if (!CompleteProfile(Name, Profile)) {
        Profile->Clear();
        return 0;
    }
    return 1;
}

// CProfileManager::IsProfileValid -- whether a profile can be read
inline UBOOL CProfileManager::IsProfileValid(const FString &Name)
{
    if (!GFileManager) {
        return 0;
    }
    if (!HasProfile(Name)) {
        return 0;
    }
    CPlayerProfile Profile;
    return ReadProfile(Name, &Profile);
}

#endif // CAMPAIGN_ENGINE_PROFILE_READING_H
