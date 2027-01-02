// profile_maps.cpp -- the maps that a player can choose, from the ini file
//
// The strings are the binary's. The names are invented where the headers do not say otherwise.
#include "player_profile_views.h"
#include "../core/compiled_out_check.h"
#include "../core/config_cache.h"
#include "../core/fstring_inline.h"
#include "../menus/map_list.h"

// The version of the profiles that this program writes and reads.
enum { PROFILE_VERSION = 14 };

// CPlayerProfile::AddFirstMaps -- starts with the maps that the ini file names
void CPlayerProfile::AddFirstMaps()
{
    unk_1 = 0;
    FString Key;
    FString MapName;
    UBOOL bFound = 1;
    INT i;
    for (i = 0; bFound; i++) {
        Key = FString::Printf(L"MissionSP[%i]", i);
        bFound = GConfig->GetString(L"MAPS", *Key, MapName, L"MapRotation");
        if (bFound) {
            CMapInfo *Map = GMapList.Find(*MapName);
            if (Map) {
                Maps.AddItem(FMapProgress(Map->Id, 0));
                FMapResult Result;
                appMemzero(&Result, sizeof(Result));
                Results.AddItem(Result);
            } else {
                bFound = 0;
            }
        }
    }
    bFound = 1;
    for (i = 0; bFound; i++) {
        Key = FString::Printf(L"MissionCoop[%i]", i);
        bFound = GConfig->GetString(L"MAPS", *Key, MapName, L"MapRotation");
        if (bFound) {
            CMapInfo *Map = GMapList.Find(*MapName);
            if (Map) {
                CoopMaps.AddItem(FMapProgress(Map->Id, 1));
                FMapResult Result;
                appMemzero(&Result, sizeof(Result));
                CoopResults.AddItem(Result);
            } else {
                bFound = 0;
            }
        }
    }
    Version = PROFILE_VERSION;
}

// CPlayerProfile::GetMap -- the description of a map by its place in the list, or nothing for a wrong one
// VIEW: a copy of the function in profile_manager.cpp, which the compiler expands below.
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
bool CProfileManager::CompleteProfile(const FString &Name, CPlayerProfile *Profile)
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
