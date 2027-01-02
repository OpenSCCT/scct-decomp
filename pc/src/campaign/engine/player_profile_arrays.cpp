// player_profile_arrays.cpp -- small functions of the profiles and the copies of their arrays
//
// The names are invented where the headers do not say otherwise.
#include "player_profile_views.h"
#include "../core/compiled_out_check.h"
#include "../core/file_manager.h"
#include "../menus/map_list.h"

// How much room a saved game takes.
enum { SAVED_GAME_SIZE = 2500000 };

// VIEW: the two copies of TArray in core/containers.h. The compiler calls the constructor of FString
// here, which shows that the original had assertions in the loops.
template<> TArray<FSavedGame>::TArray(const TArray<FSavedGame> &Other)
    : TArrayStorage<FSavedGame>(Other.ArrayNum, sizeof(FSavedGame))
{
    ArrayNum = 0;
    for (INT i = 0; i < Other.ArrayNum; i++) {
        check(i >= 0);
        check(i < Other.ArrayNum);
        new(*this) FSavedGame(Other(i));
    }
}

template<> TArray<FSavedGame> &TArray<FSavedGame>::operator=(const TArray<FSavedGame> &Other)
{
    if (this != &Other) {
        Empty(Other.ArrayNum);
        for (INT i = 0; i < Other.ArrayNum; i++) {
            check(i < Other.ArrayNum);
            new(*this) FSavedGame(Other(i));
        }
    }
    return *this;
}

// CPlayerProfile::CPlayerProfile -- a copy of another profile
CPlayerProfile::CPlayerProfile(const CPlayerProfile &Other)
    : Version(Other.Version), unk_1(Other.unk_1), Maps(Other.Maps), CoopMaps(Other.CoopMaps), Results(Other.Results),
      CoopResults(Other.CoopResults), SavedGames(Other.SavedGames)
{
    appMemcpy(Settings, Other.Settings, sizeof(Settings));
}

// CPlayerProfile::operator= -- takes everything over from another profile
CPlayerProfile &CPlayerProfile::operator=(const CPlayerProfile &Other)
{
    if (this != &Other) {
        Version = Other.Version;
        unk_1 = Other.unk_1;
        appMemcpy(Settings, Other.Settings, sizeof(Settings));
        Maps = Other.Maps;
        CoopMaps = Other.CoopMaps;
        Results = Other.Results;
        CoopResults = Other.CoopResults;
        SavedGames = Other.SavedGames;
    }
    return *this;
}

// Has the compiler write the assignment of a saved game.
template<class T> struct TAssignment {
    static void Copy(T &To, const T &From) { To = From; }
};
template struct TAssignment<FSavedGame>;

// CPlayerProfile::GetResult -- how well the player did on a map, or nothing for an unknown map
FMapResult *CPlayerProfile::GetResult(INT MapId, BYTE bCoop)
{
    INT Index = FindMap(MapId, bCoop);
    if (Index == -1) {
        return 0;
    }
    return bCoop ? &CoopResults(Index) : &Results(Index);
}

// CPlayerProfile::GetSavedMap -- the map of a saved game, or nothing for a wrong number
CMapInfo *CPlayerProfile::GetSavedMap(INT Index)
{
    if (Index < 0) {
        return 0;
    }
    if (Index >= SavedGames.Num()) {
        return 0;
    }
    return GMapList.Find(SavedGames(Index).MapId);
}

// CProfileManager::HasRoomForProfile -- asks the disk for the size of a profile
UBOOL CProfileManager::HasRoomForProfile()
{
    if (!GFileManager) {
        return 0;
    }
    unsigned __int64 Free;
    return GFileManager->VirtualSlot27(sizeof(CPlayerProfile), 0, (INT)&Free);
}

// CProfileManager::HasRoomForGames -- asks the disk for the size of some saved games
UBOOL CProfileManager::HasRoomForGames(INT Count)
{
    if (!GFileManager) {
        return 0;
    }
    unsigned __int64 Free;
    return GFileManager->VirtualSlot27(Count * SAVED_GAME_SIZE, 0, (INT)&Free);
}
