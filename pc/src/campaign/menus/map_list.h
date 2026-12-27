// map_list.h -- the maps of the game
//
// The names are invented.
#ifndef CAMPAIGN_MENUS_MAP_LIST_H
#define CAMPAIGN_MENUS_MAP_LIST_H

#include "../core/compiled_out_check.h"
#include "../core/containers.h"

class CMapInfo {
public:
    FString GetName();                              // 0x1e85c0
    INT GetId() const { return Id; }

    BYTE unk_0[4];
    FString FileName;                               // 0x04
    BYTE unk_10[0x34 - 0x10];
    INT Id;                                         // 0x34
    INT bCoop;                                      // 0x38
    INT bAdded;                                     // 0x3c, not one of the first maps
    BYTE unk_40[0x58 - 0x40];
    FString ImageName;                              // 0x58
    BYTE unk_64[0x7c - 0x64];
    DWORD unk_7c : 4;
    DWORD bHidden : 1;
};

class CMapList {
public:
    CMapInfo *Find(INT Id);                         // 0x1759d0
    CMapInfo *Find(const TCHAR *FileName);          // 0x1ea040
    CMapInfo *GetCurrent() { return Current < Maps.Num() ? Maps(Current) : 0; }
    void GetCoopMaps(TArray<CMapInfo *> &Result)    // 0x258300
    {
        for (INT i = 0; i < Maps.Num(); i++) {
            check(i < Maps.Num());
            if (Maps(i) && Maps(i)->bCoop)
                Result.AddItem(Maps(i));
        }
    }
    void GetAddedMaps(TArray<CMapInfo *> &Result)   // 0x2741f0
    {
        for (INT i = 0; i < Maps.Num(); i++) {
            check(i < Maps.Num());
            if (Maps(i) && Maps(i)->bAdded)
                Result.AddItem(Maps(i));
        }
    }

    BYTE unk_0[0x70];
    TArray<CMapInfo *> Maps;                        // 0x70
    BYTE unk_7c[0x94 - 0x7c];
    INT Current;                                    // 0x94, an index into Maps
};

extern CMapList GMapList;                           // 0x111fa2e0

// The names that the menus show.
FString GetMapTitle(INT MapId, UBOOL bAll);         // 0x2736c0
FString GetDifficultyName(INT Difficulty, UBOOL bAll);      // 0x2737c0

#endif // CAMPAIGN_MENUS_MAP_LIST_H
