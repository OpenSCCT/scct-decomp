// profile_files.cpp -- the files of the profiles and of their saved games
//
// The strings are the binary's. The names are invented where the headers do not say otherwise.
#include "player_profile_views.h"
#include "game_flow_screens.h"
#include "../core/compiled_out_check.h"
#include "../core/files.h"
#include "../core/fstring_inline.h"
#include "../object/system_object.h"

// How much a file for a saved game has room for at first.
enum { SAVED_GAME_SIZE = 2500000 };

extern const TCHAR *SavedGameExtension;             // 0x111c2228: ".sav"
extern const TCHAR *CoopSaveFormat;                 // 0x111c222c

extern FFileManager *GSecondFileManager;            // 0x111c88a8
extern UBOOL GUsesSecondFileManager;                // 0x1123281c
extern UBOOL GDeviceCanLoad;                        // 0x11232820

UBOOL IsNetServer();                                // 0x5b880
UBOOL appLoadFileToString(FString &Text, const TCHAR *Filename, FFileManager *FileManager);     // 0x3cefd0
UBOOL appSaveStringToFile(const FString &Text, const TCHAR *Filename, FFileManager *FileManager);   // 0x3cf1a0
FString GetProfileFolder(const FString &Name);      // 0x1ea400
FString GetProfileFile(const FString &Name);        // 0x1ea4d0
FString GetSaveFolder(const FString &Name);         // 0x1ea630
FString GetSavedGameFile(const FString &ProfileName, const FString &GameName);  // 0x1ea730

// GetProfileIniFile -- the file of a player's key bindings and other settings.
FString GetProfileIniFile(const FString &Name)
{
    return FString::Printf(L"%s\\%s.ini", *GetProfileFolder(Name), *Name);
}

// CProfileManager::ListProfiles -- the names of the folders in the folder of the profiles
UBOOL CProfileManager::ListProfiles(TArray<FString> &Names)
{
    if (!GFileManager)
        return 0;
    FString Path = GSys->ProfilePath;
    Path += L"\\*.*";
    TArray<FString> Folders = GFileManager->FindFiles(*Path, 0, 1);
    for (INT i = 0; i < Folders.Num(); i++)
    {
        check(i < Folders.Num());
        new(Names) FString(Folders(i));
    }
    Folders.Empty();
    return 1;
}

// CProfileManager::SortSavedGames -- brings the saved games in the order of their files
void CProfileManager::SortSavedGames(const FString &ProfileName, CPlayerProfile *Profile)
{
    TArray<FSavedGame> &Games = Profile->SavedGames;
    if (Games.Num() <= 0) {
        return;
    }
    TArray<FString> Files;
    for (INT i = 0; i < Games.Num(); i++) {
        new(Files) FString(GetSavedGameFile(ProfileName, Games(i).Name));
    }
    TArray<FString> Sorted;
    GFileManager->SortFilesByTime(Files, Sorted);
    if (Files.Num() == Sorted.Num() && Files.Num() == Games.Num()) {
        TArray<FSavedGame> SortedGames;
        for (INT j = 0; j < Sorted.Num(); j++) {
            check(j < Sorted.Num());
            INT Index = 0;
            if (Files.FindItem(Sorted(j), Index)) {
                check(Index < Games.Num());
                new(SortedGames) FSavedGame(Games(Index));
            }
        }
        Games = SortedGames;
        return;
    }
    CheckProfile(ProfileName, Profile);
}

// CProfileManager::SaveCoopGame -- saves the game of two players under a name that both computers use
UBOOL CProfileManager::SaveCoopGame(FString ProfileName, CPlayerProfile *Profile)
{
    if (Engine->VirtualSlot54()) {
        return 0;
    }
    if (!GFileManager) {
        return 0;
    }
    if (!HasProfile(ProfileName) && !WriteProfile(ProfileName, Profile)) {
        return 0;
    }
    FString Name = FString::Printf(CoopSaveFormat, IsNetServer() ? L"Host" : L"Client");
    FString Path = GSys->CachePath;
    if (!GFileManager->EnsureDirectory(*Path)) {
        return 0;
    }
    Path += *Name;
    Path += SavedGameExtension;
    FArchive *Writer = GFileManager->CreateFileWriter(*Path, 0, GNull);
    if (!Writer) {
        return 0;
    }
    Writer->VirtualSlot16(SAVED_GAME_SIZE);
    Writer->Close();
    delete Writer;
    Engine->Exec(*FString::Printf(L"SAVEGAME COOPFRIENDLY=1 FILENAME=\"%s\"", *Path), *GError);
    return 1;
}

// CProfileManager::StartNewGame -- travels to the first map
UBOOL CProfileManager::StartNewGame(const FString &ProfileName, CPlayerProfile *Profile, INT Difficulty)
{
    CMapInfo *Map = 0;
    FMapProgress *Progress;
    if (Profile->Maps.Num() > 0) {
        Progress = &Profile->Maps(0);
        Map = GMapList.Find(Progress->MapId);
    }
    if (!Map) {
        return 0;
    }
    Progress->Completed = 1;
    WriteProfile(ProfileName, Profile);
    FString Command = FString::Printf(L"TRAVEL MAPNAME=%s", *Map->FileName);
    Command += *FString::Printf(L"?MISSIONMODE=%i", 1);
    Command += *FString::Printf(L"?MISSIONDIFF=%i", Difficulty);
    GGameFlow->Tick(6, *Command);
    return 1;
}

// CProfileManager::CreateProfile -- makes the folders and the files of a new player
UBOOL CProfileManager::CreateProfile(const FString &Name)
{
    if (!GFileManager) {
        return 0;
    }
    FString Folder = GetProfileFolder(Name);
    if (!GFileManager->EnsureDirectory(*Folder)) {
        return 0;
    }
    FString SaveFolder = GetSaveFolder(Name);
    if (!GFileManager->EnsureDirectory(*SaveFolder)) {
        return 0;
    }
    UBOOL bResult = 0;
    FString IniFile = GetProfileIniFile(Name);
    const TCHAR *DefaultFile = GetDefaultUserIni();
    if ((GUsesSecondFileManager || GDeviceCanLoad) && GSecondFileManager) {
        FString Text;
        if (appLoadFileToString(Text, DefaultFile, GSecondFileManager)) {
            bResult = appSaveStringToFile(Text, *IniFile, GFileManager);
        }
    }
    if (!bResult) {
        bResult = GFileManager->Copy(*IniFile, DefaultFile, 1, 1);
        if (!bResult) {
            return 0;
        }
    }
    CPlayerProfile Profile;
    Profile.AddFirstMaps();
    FString File = GetProfileFile(Name);
    if (!WriteProfile(*Name, &Profile)) {
        DeleteProfile(Folder);
        bResult = 0;
    }
    return bResult;
}
