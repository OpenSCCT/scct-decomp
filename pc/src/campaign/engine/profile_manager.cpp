// profile_manager.cpp -- the profiles of the players and their saved games on the disk
//
// The names are invented where the headers do not say otherwise.
#include "engine.h"
#include "map_names.h"
#include "save_names.h"
#include "../actor/level_infos.h"
#include "../core/app_text.h"
#include "../core/array_iterator.h"
#include "../core/config_cache.h"
#include "../core/file_manager.h"
#include "../core/fstring_inline.h"
#include "../core/fstring_split_into.h"
#include "../level/level.h"
#include "../menus/map_list.h"
#include "../menus/player_profile.h"
#include "../object/system_object.h"

// The version of the profiles that this program writes and reads.
enum { PROFILE_VERSION = 14 };

// How much a file for a saved game has room for at first.
enum { SAVED_GAME_SIZE = 2500000 };

// operator<< (0x1e9650)
FArchive &operator<<(FArchive &Ar, FMapResult &Result)
{
    return Ar << Result.unk_0 << Result.unk_8 << Result.unk_c << Result.unk_10 << Result.unk_14 << Result.unk_18
              << Result.unk_1c << Result.unk_20 << Result.unk_24 << Result.unk_28 << Result.unk_2c << Result.unk_30
              << Result.Rating;
}

// operator<< (0x1e9740)
FArchive &operator<<(FArchive &Ar, FSavedGame &Game)
{
    Ar << Game.Name << Game.MapId << Game.Difficulty;
    return Ar;
}

// CPlayerProfile::GetMapId (0x1e9a90)
INT CPlayerProfile::GetMapId(INT Index, bool bCoop)
{
    if (Index < 0)
        return -1;
    if (bCoop) {
        if (Index >= CoopMaps.Num())
            return -1;
        return CoopMaps(Index).MapId;
    }
    if (Index >= Maps.Num())
        return -1;
    return Maps(Index).MapId;
}

// CPlayerProfile::GetMap (0x1e9ad0)
CMapInfo *CPlayerProfile::GetMap(INT Index, bool bCoop)
{
    if (Index < 0)
        return 0;
    if (bCoop) {
        if (Index >= CoopMaps.Num())
            return 0;
        return GMapList.Find(CoopMaps(Index).MapId);
    }
    if (Index >= Maps.Num())
        return 0;
    return GMapList.Find(Maps(Index).MapId);
}

// CProfileManager::FindSavedGame (0x1e9b90)
INT CProfileManager::FindSavedGame(CPlayerProfile *Profile, const FString &Name)
{
    for (INT i = 0; i < Profile->SavedGames.Num(); i++) {
        if (Profile->SavedGames(i).Name == Name)
            return i;
    }
    return -1;
}

// CMapList::Find (0x1ea040)
CMapInfo *CMapList::Find(const TCHAR *FileName)
{
    if (!FileName || appStrcmp(FileName, L"") == 0)
        return 0;
    for (INT i = 0; i < Maps.Num(); i++) {
        if (appStricmp(FileName, *Maps(i)->FileName) == 0)
            return Maps(i);
    }
    return 0;
}

// GetProfileFolder (0x1ea400): the folder of a profile.
FString GetProfileFolder(const FString &Name)
{
    FString Path = GSys->ProfilePath;
    if (Name != L"") {
        Path += L"\\";
        Path += *Name;
    }
    return Path;
}

// GetProfileFile (0x1ea4d0): the file of a profile.
FString GetProfileFile(const FString &Name)
{
    return FString::Printf(L"%s\\%s.dat", *GetProfileFolder(Name), *Name);
}

// GetProfileIniFile (0x1ea580): the file of a player's key bindings and other settings.
FString GetProfileIniFile(const FString &Name)
{
    return FString::Printf(L"%s\\%s.ini", *GetProfileFolder(Name), *Name);
}

// GetSaveFolder (0x1ea630): the folder of the saved games of a profile.
FString GetSaveFolder(const FString &Name)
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

// GetSavedGameFile (0x1ea730): the file of a saved game.
FString GetSavedGameFile(const FString &ProfileName, const FString &GameName)
{
    FString Path = GetSaveFolder(ProfileName);
    if (GameName != L"") {
        Path += L"\\";
        Path += *GameName;
        Path += SavedGameExtension;
    }
    return Path;
}

// CProfileManager::DeleteProfile (0x1eaf40)
UBOOL CProfileManager::DeleteProfile(const FString &Name)
{
    if (!GFileManager)
        return 0;
    FString Folder = GetProfileFolder(Name);
    return GFileManager->DeleteDirectory(*Folder, 1, 1);
}

// CProfileManager::AddSavedGame (0x1eafa0)
UBOOL CProfileManager::AddSavedGame(const FString &ProfileName, CPlayerProfile *Profile, const FSavedGame &Game)
{
    if (Engine->VirtualSlot54())
        return 0;
    INT Unused = 0;
    FString Path = GetSavedGameFile(ProfileName, Game.Name);
    if (!GFileManager->FileExists(*Path, (INT)&Unused))
        return 0;
    new(Profile->SavedGames) FSavedGame(Game);
    Engine->Exec(*FString::Printf(L"SAVEGAME FILENAME=\"%s\"", *Path), *GError);
    return 1;
}

// CProfileManager::IsSavedGameValid (0x1eb0b0)
UBOOL CProfileManager::IsSavedGameValid(const FString &ProfileName, const FSavedGame &Game)
{
    INT Error = 0;
    FString Path = GetSavedGameFile(ProfileName, Game.Name);
    if (!GFileManager->FileExists(*Path, (INT)&Error))
        return 0;
    if (Error)
        return 0;
    if (!GMapList.Find(Game.MapId))
        return 0;
    if (Game.Difficulty <= 0 || Game.Difficulty >= 4)
        return 0;
    return 1;
}

// CProfileManager::DescribeCurrentGame (0x1eb3b0)
void CProfileManager::DescribeCurrentGame(FSavedGame &Game, const FString &Name)
{
    if (Engine->VirtualSlot54())
        return;
    Game.Name = Name;
    FString MapName = RemoveMapExtension(Engine->GLevel->URL.Map);
    CMapInfo *Map = GMapList.Find(*MapName);
    if (Map)
        Game.MapId = Map->Id;
    else
        Game.MapId = 0;
    Game.Difficulty = Engine->GLevel->GetLevelInfo()->m_eMissionDifficulty;
}

// CProfileManager::LoadGame (0x1eb450)
UBOOL CProfileManager::LoadGame(const FString &ProfileName, CPlayerProfile *Profile, INT Index)
{
    if (Index >= Profile->SavedGames.Num() || Index < 0)
        return 0;
    const FSavedGame &Game = Profile->SavedGames(Index);
    if (!IsSavedGameValid(ProfileName, Game))
        return 0;
    CMapInfo *Map = GMapList.Find(Game.MapId);
    if (!Map)
        return 0;
    FString MapName(*Map->FileName);
    if (MapName == L"")
        return 0;
    FString Path = GetSavedGameFile(ProfileName, Game.Name);
    FString CurrentMap = RemoveMapExtension(Engine->GLevel->URL.Map);
    if (CurrentMap == MapName)
        Engine->Exec(*FString::Printf(L"LOADGAME FILENAME=\"%s\"", *Path), *GError);
    else {
        FString Command = FString::Printf(L"TRAVEL MAPNAME=%s SAVEGAME=\"%s\"", *MapName, *Path);
        Engine->Exec(*Command, *GError);
    }
    return 1;
}

// CProfileManager::LoadQuickSave (0x1eb5f0)
UBOOL CProfileManager::LoadQuickSave(const FString &ProfileName, CPlayerProfile *Profile)
{
    INT Index = FindSavedGame(Profile, QuickSaveName);
    if (Index == -1)
        return 0;
    return LoadGame(ProfileName, Profile, Index);
}

// CProfileManager::GetSaveTime (0x1eb690)
UBOOL CProfileManager::GetSaveTime(const FString &ProfileName, FSavedGame &Game, FString &Year, FString &Month,
                                   FString &Day, FString &Hour, FString &Minute)
{
    if (!IsSavedGameValid(ProfileName, Game))
        return 0;
    FString Path = GetSavedGameFile(ProfileName, Game.Name);
    if (!GFileManager)
        return 0;
    return GFileManager->GetFileDate(*Path, Year, Month, Day, Hour, Minute);
}

// CPlayerProfile::Clear (0x1eb930)
void CPlayerProfile::Clear()
{
    Version = 0;
    unk_1 = 0;
    appMemzero(Settings, sizeof(Settings));
    Maps.Empty();
    CoopMaps.Empty();
    Results.Empty();
    CoopResults.Empty();
    SavedGames.Empty();
}

// CProfileManager::CheckProfile (0x1eba00)
bool CProfileManager::CheckProfile(const FString &Name, CPlayerProfile *Profile)
{
    if (Profile->Version != PROFILE_VERSION)
        return false;
    for (TArrayIterator<FSavedGame> It(Profile->SavedGames); It; ++It) {
        if (!IsSavedGameValid(Name, *It))
            It.RemoveCurrent();
    }
    return true;
}

// CProfileManager::FileExists (0x1ebbd0)
UBOOL CProfileManager::FileExists(const FString &Path)
{
    TArray<FString> Files = GFileManager->FindFiles(*Path, 1, 0);
    if (Files.Num() <= 0)
        return 0;
    return GFileManager->FileSize(*Path) > 0;
}

// operator<< (0x1ebe60)
FArchive &operator<<(FArchive &Ar, CPlayerProfile &Profile)
{
    Ar << Profile.Version;
    if (Profile.Version == PROFILE_VERSION) {
        Ar << Profile.unk_1;
        for (INT i = 0; i < ARRAY_COUNT(Profile.Settings); i++)
            Ar << Profile.Settings[i];
        Ar << Profile.Maps << Profile.CoopMaps << Profile.Results << Profile.CoopResults << Profile.SavedGames;
    }
    return Ar;
}

// CProfileManager::WriteProfile (0x1ec520)
UBOOL CProfileManager::WriteProfile(const FString &Name, CPlayerProfile *Profile)
{
    if (!GFileManager)
        return 0;
    FString Folder = GetProfileFolder(Name);
    if (!GFileManager->EnsureDirectory(*Folder))
        return 0;
    FString Path = GetProfileFile(Name);
    FArchive *Writer = GFileManager->CreateFileWriter(*Path);
    if (!Writer)
        return 0;
    *Writer << *Profile;
    Writer->Close();
    return 1;
}

// CProfileManager::HasProfile (0x1ec600)
UBOOL CProfileManager::HasProfile(const FString &Name)
{
    if (!GFileManager)
        return 0;
    FString File = GetProfileFile(Name);
    FString IniFile = GetProfileIniFile(Name);
    return FileExists(File) && FileExists(IniFile);
}

// CProfileManager::SaveGame (0x1ec680)
UBOOL CProfileManager::SaveGame(const FString &ProfileName, CPlayerProfile *Profile, const FString &GameName)
{
    if (Engine->VirtualSlot54())
        return 0;
    if (!GFileManager)
        return 0;
    if (!HasProfile(ProfileName) && !WriteProfile(ProfileName, Profile))
        return 0;
    FString Folder = GetSaveFolder(ProfileName);
    if (!GFileManager->EnsureDirectory(*Folder))
        return 0;
    FArchive *Writer = GFileManager->CreateFileWriter(*GetSavedGameFile(ProfileName, GameName));
    if (!Writer)
        return 0;
    Writer->VirtualSlot16(SAVED_GAME_SIZE);
    Writer->Close();
    delete Writer;
    INT Index = FindSavedGame(Profile, GameName);
    if (Index != -1) {
        if (Index < 0 || Index >= Profile->SavedGames.Num())
            return 0;
        Profile->SavedGames.Remove(Index);
    }
    FSavedGame Game;
    DescribeCurrentGame(Game, GameName);
    if (!AddSavedGame(ProfileName, Profile, Game))
        return 0;
    SortSavedGames(ProfileName, Profile);
    return WriteProfile(ProfileName, Profile);
}

// CProfileManager::DeleteGame (0x1ec8a0)
UBOOL CProfileManager::DeleteGame(const FString &ProfileName, CPlayerProfile *Profile, INT Index)
{
    if (Index >= Profile->SavedGames.Num() || Index < 0)
        return 0;
    FString Path;
    const FSavedGame &Game = Profile->SavedGames(Index);
    if (!IsSavedGameValid(ProfileName, Game))
        return 0;
    Path = GetSavedGameFile(ProfileName, Game.Name);
    if (!GFileManager || !GFileManager->Delete(*Path, 0, 1))
        return 0;
    Profile->SavedGames.Remove(Index);
    SortSavedGames(ProfileName, Profile);
    return WriteProfile(ProfileName, Profile);
}

// CProfileManager::DeleteGame (0x1ec9a0)
UBOOL CProfileManager::DeleteGame(const FString &ProfileName, CPlayerProfile *Profile, const TCHAR *GameName)
{
    FString Path(GameName);
    FString Name;
    FString Folder;
    INT Pos = Path.InStr(SavedGameExtension, 1);
    if (Pos >= 0)
        Path = Path.Left(Pos);
    Pos = Path.InStr(L"\\", 1);
    if (Pos >= Path.Len() - 1) {
        Path = Path.Left(Pos);
        Pos = Path.InStr(L"\\", 1);
    }
    if (Pos >= 0) {
        Folder = Path.Left(Pos);
        Name = Path.Right(Path.Len() - Pos - 1);
    } else {
        Name = Path;
        Folder = L"";
    }
    if (Name == L"")
        return 0;
    INT Index = FindSavedGame(Profile, Name);
    if (Index >= 0)
        Profile->SavedGames.Remove(Index);
    FString File;
    if (Folder != L"") {
        File = Folder;
        File += L"\\";
        File += *Name;
        File += SavedGameExtension;
    } else {
        File = GetSavedGameFile(ProfileName, Name);
    }
    if (GFileManager && !GFileManager->Delete(*File, 0, 1))
        return 0;
    SortSavedGames(ProfileName, Profile);
    return WriteProfile(ProfileName, Profile);
}

// CProfileManager::QuickSave (0x1ecc70)
UBOOL CProfileManager::QuickSave(const FString &ProfileName, CPlayerProfile *Profile)
{
    return SaveGame(ProfileName, Profile, QuickSaveName);
}

// CProfileManager::StartMap (0x1ecee0)
UBOOL CProfileManager::StartMap(const FString &ProfileName, CPlayerProfile *Profile, INT Index, INT Option,
                                INT Difficulty)
{
    CMapInfo *Map = Profile->GetMap(Index, false);
    if (!Map)
        return 0;
    WriteProfile(ProfileName, Profile);
    FString Command = FString::Printf(L"TRAVEL MAPNAME=%s", *Map->FileName);
    Command += *FString::Printf(L"?MISSIONMODE=%i", Option);
    Command += *FString::Printf(L"?MISSIONDIFF=%i", Difficulty);
    return Engine->Exec(*Command, *GLog);
}

// CProfileManager::ReadProfile (0x1ed360)
UBOOL CProfileManager::ReadProfile(const FString &Name, CPlayerProfile *Profile)
{
    if (!GFileManager)
        return 0;
    if (!HasProfile(Name))
        return 0;
    FString Path = GetProfileFile(Name);
    FArchive *Reader = GFileManager->CreateFileReader(*Path);
    if (!Reader)
        return 0;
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

// CProfileManager::IsProfileValid (0x1ed450)
UBOOL CProfileManager::IsProfileValid(const FString &Name)
{
    if (!GFileManager)
        return 0;
    if (!HasProfile(Name))
        return 0;
    CPlayerProfile Profile;
    return ReadProfile(Name, &Profile);
}

// CProfileManager::ListValidProfiles (0x1ed6b0)
UBOOL CProfileManager::ListValidProfiles(TArray<FString> &Names)
{
    Names.Empty();
    if (!GFileManager)
        return 0;
    return AddValidProfiles(Names);
}

// CProfileManager::GetLastProfile (0x1ed6e0)
bool CProfileManager::GetLastProfile(FString &Name)
{
    if (!GFileManager)
        return false;
    TArray<FString> Names;
    if (AddValidProfiles(Names) && Names.Num() > 0) {
        TArray<FString> Files;
        for (INT i = 0; i < Names.Num(); i++)
            new(Files) FString(GetProfileFile(Names(i)));
        Name = Names(GFileManager->VirtualSlot10((INT)&Files, 1));
        return true;
    }
    return false;
}
