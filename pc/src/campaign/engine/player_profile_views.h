// player_profile_views.h -- the settings and the progress that the game keeps for each player
//
// VIEW: all of menus/player_profile.h and the members that it lacks, to be joined with it. The names
// are invented.
#ifndef CAMPAIGN_MENUS_PLAYER_PROFILE_H
#define CAMPAIGN_MENUS_PLAYER_PROFILE_H

#include "../core/containers.h"

class CMapInfo;
class UGameEngine;

// What the player has reached on a map.
struct FMapProgress {
    FMapProgress() {}
    FMapProgress(INT InMapId, INT InCompleted) : MapId(InMapId), Completed(InCompleted) {}
    friend FArchive &operator<<(FArchive &Ar, FMapProgress &Progress)
    {
        return Ar << Progress.MapId << Progress.Completed;
    }

    INT MapId;
    INT Completed;
};

// How well the player did on a map: 0x38 bytes
struct FMapResult {
    friend FArchive &operator<<(FArchive &Ar, FMapResult &Result);  // 0x1e9650

    unsigned __int64 unk_0;
    INT unk_8;
    INT unk_c;
    INT unk_10;
    INT unk_14;
    INT unk_18;
    INT unk_1c;
    INT unk_20;
    INT unk_24;
    INT unk_28;
    INT unk_2c;
    INT unk_30;
    INT Rating;                                     // a percentage
};

// 0x10 bytes
struct FSavedGame {
    FSavedGame() {}
    FSavedGame(const FSavedGame &Other) : Name(Other.Name), MapId(Other.MapId), Difficulty(Other.Difficulty) {}
    FSavedGame &operator=(const FSavedGame &Other)
    {
        if (this != &Other) {
            Name = Other.Name;
            MapId = Other.MapId;
            Difficulty = Other.Difficulty;
        }
        return *this;
    }
    friend FArchive &operator<<(FArchive &Ar, FSavedGame &Game);    // 0x1e9740

    FString Name;
    BYTE MapId;
    BYTE Difficulty;
};

// 0xb8 bytes
class CPlayerProfile {
public:
    CPlayerProfile();                               // 0x1ebd70
    CPlayerProfile(const CPlayerProfile &Other);    // 0x1ebde0
    CPlayerProfile &operator=(const CPlayerProfile &Other);                 // 0x1eb8a0
    // The names of these three are invented, as all others here.
    void Clear();                                   // 0x1eb930
    void AddFirstMaps();                            // 0x1eab00, the maps that the ini file names
    friend FArchive &operator<<(FArchive &Ar, CPlayerProfile &Profile);     // 0x1ebe60
    // The index of a map in Maps, or -1.
    INT FindMap(INT MapId, BYTE Option);            // 0x1e9990
    // The number and the description of a map of Maps or CoopMaps.
    INT GetMapId(INT Index, bool bCoop);            // 0x1e9a90
    CMapInfo *GetMap(INT Index, bool bCoop);        // 0x1e9ad0
    CMapInfo *GetSavedMap(INT Index);               // 0x1e9b20
    FMapResult *GetResult(INT MapId, BYTE bCoop);   // 0x1e9a00

    BYTE Version;                                   // 0x00
    BYTE unk_1;
    INT Settings[30];                               // 0x04
    TArray<FMapProgress> Maps;                      // 0x7c
    TArray<FMapProgress> CoopMaps;                  // 0x88
    TArray<FMapResult> Results;                     // 0x94
    TArray<FMapResult> CoopResults;                 // 0xa0
    TArray<FSavedGame> SavedGames;                  // 0xac
};

// Keeps the profiles and the saved games on the disk. The engine has one.
class CProfileManager {
public:
    UBOOL DeleteProfile(const FString &Name);                                       // 0x1eaf40
    UBOOL AddSavedGame(const FString &ProfileName, CPlayerProfile *Profile, const FSavedGame &Game);    // 0x1eafa0
    UBOOL IsSavedGameValid(const FString &ProfileName, const FSavedGame &Game);     // 0x1eb0b0
    void DescribeCurrentGame(FSavedGame &Game, const FString &Name);                // 0x1eb3b0
    UBOOL LoadGame(const FString &ProfileName, CPlayerProfile *Profile, INT Index); // 0x1eb450
    UBOOL LoadQuickSave(const FString &ProfileName, CPlayerProfile *Profile);       // 0x1eb5f0
    UBOOL GetSaveTime(const FString &ProfileName, FSavedGame &Game, FString &Year, FString &Month, FString &Day,
                      FString &Hour, FString &Minute);                              // 0x1eb690
    // Takes the saved games away that cannot be loaded. False for a profile of another version.
    bool CheckProfile(const FString &Name, CPlayerProfile *Profile);                // 0x1eba00
    UBOOL ListProfiles(TArray<FString> &Names);                                     // 0x1eba60
    void SortSavedGames(const FString &ProfileName, CPlayerProfile *Profile);       // 0x1ec300
    // Checks a profile that has just been read and adds the maps that are new in the ini file.
    bool CompleteProfile(const FString &Name, CPlayerProfile *Profile);             // 0x1ebf00
    UBOOL WriteProfile(const FString &Name, CPlayerProfile *Profile);               // 0x1ec520
    UBOOL FileExists(const FString &Path);                                          // 0x1ebbd0
    // The index of a saved game in its profile, or -1.
    INT FindSavedGame(CPlayerProfile *Profile, const FString &Name);                // 0x1e9b90
    UBOOL HasProfile(const FString &Name);                                          // 0x1ec600
    UBOOL SaveGame(const FString &ProfileName, CPlayerProfile *Profile, const FString &GameName);   // 0x1ec680
    UBOOL DeleteGame(const FString &ProfileName, CPlayerProfile *Profile, INT Index);               // 0x1ec8a0
    UBOOL DeleteGame(const FString &ProfileName, CPlayerProfile *Profile, const TCHAR *GameName);   // 0x1ec9a0
    UBOOL StartMap(const FString &ProfileName, CPlayerProfile *Profile, INT Index, INT Option,
                   INT Difficulty);                                                 // 0x1ecee0
    UBOOL StartNewGame(const FString &ProfileName, CPlayerProfile *Profile, INT Difficulty);        // 0x1ed000
    UBOOL QuickSave(const FString &ProfileName, CPlayerProfile *Profile);           // 0x1ecc70
    UBOOL CreateProfile(const FString &Name);                                       // 0x1ed120
    UBOOL ReadProfile(const FString &Name, CPlayerProfile *Profile);                // 0x1ed360
    UBOOL IsProfileValid(const FString &Name);                                      // 0x1ed450
    UBOOL AddValidProfiles(TArray<FString> &Names);                                 // 0x1ed4c0
    UBOOL ListValidProfiles(TArray<FString> &Names);                                // 0x1ed6b0
    bool GetLastProfile(FString &Name);                                             // 0x1ed6e0
    // Whether the disk has room for a profile or for so many saved games.
    UBOOL HasRoomForProfile();                                                      // 0x1e9b60
    UBOOL HasRoomForGames(INT Count);                                               // 0x1e9c10
    UBOOL SaveCoopGame(FString ProfileName, CPlayerProfile *Profile);               // 0x1ecd00

    UGameEngine *Engine;
};

#endif // CAMPAIGN_MENUS_PLAYER_PROFILE_H
