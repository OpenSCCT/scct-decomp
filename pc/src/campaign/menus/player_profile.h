// player_profile.h -- the settings and the progress that the game keeps for each player
//
// The names are invented.
#ifndef CAMPAIGN_MENUS_PLAYER_PROFILE_H
#define CAMPAIGN_MENUS_PLAYER_PROFILE_H

#include "../core/containers.h"

class CMapInfo;

// What the player has reached on a map.
struct FMapProgress {
    INT MapId;
    INT Completed;
};

// How well the player did on a map: 0x38 bytes
struct FMapResult {
    BYTE unk_0[0x34];
    INT Rating;                                     // a percentage
};

// 0x10 bytes
struct FSavedGame {
    FString Name;
    BYTE MapId;
    BYTE Difficulty;
};

// 0xb8 bytes
class CPlayerProfile {
public:
    CPlayerProfile();                               // 0x1ebd70
    // The index of a map in Maps, or -1.
    INT FindMap(INT MapId, BYTE Option);            // 0x1e9990
    // The number and the description of a map of Maps or CoopMaps.
    INT GetMapId(INT Index, bool bCoop);            // 0x1e9a90
    CMapInfo *GetMap(INT Index, bool bCoop);        // 0x1e9ad0
    CMapInfo *GetSavedMap(INT Index);               // 0x1e9b20

    BYTE unk_0;
    BYTE unk_1;
    BYTE unk_2[0x7c - 2];
    TArray<FMapProgress> Maps;                      // 0x7c
    TArray<FMapProgress> CoopMaps;                  // 0x88
    TArray<FMapResult> Results;                     // 0x94
    BYTE unk_a0[0xac - 0xa0];
    TArray<FSavedGame> SavedGames;                  // 0xac
};

// Keeps the profiles and the saved games on the disk. The engine has one.
class CProfileManager {
public:
    void DeleteProfile(const FString &Name);                                        // 0x1eaf40
    UBOOL LoadGame(const FString &ProfileName, CPlayerProfile *Profile, INT Index); // 0x1eb450
    UBOOL GetSaveTime(const FString &ProfileName, FSavedGame &Game, FString &Year, FString &Month, FString &Day,
                      FString &Hour, FString &Minute);                              // 0x1eb690
    UBOOL HasProfile(const FString &Name);                                          // 0x1ec600
    UBOOL SaveGame(const FString &ProfileName, CPlayerProfile *Profile, const FString &GameName);   // 0x1ec680
    void DeleteGame(const FString &ProfileName, CPlayerProfile *Profile, INT Index);                // 0x1ec8a0
    void DeleteGame(const FString &ProfileName, CPlayerProfile *Profile, const TCHAR *GameName);    // 0x1ec9a0
    UBOOL StartMap(const FString &ProfileName, CPlayerProfile *Profile, INT Index, INT Option,
                   INT Difficulty);                                                 // 0x1ecee0
    UBOOL StartNewGame(const FString &ProfileName, CPlayerProfile *Profile, INT Difficulty);        // 0x1ed000
    UBOOL CreateProfile(const FString &Name);                                       // 0x1ed120
    UBOOL IsProfileValid(const FString &Name);                                      // 0x1ed450
    bool GetLastProfile(FString &Name);                                             // 0x1ed6e0
};

#endif // CAMPAIGN_MENUS_PLAYER_PROFILE_H
