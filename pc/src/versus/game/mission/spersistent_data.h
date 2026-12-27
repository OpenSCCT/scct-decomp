// game/mission/spersistent_data.h -- SBase.SPersistentData, what a player keeps between two levels
//
// Members, offsets and size are those of the script class. The strings and the array do nothing
// when the object is constructed, as InternalConstructor shows.
#ifndef VERSUS_GAME_MISSION_SPERSISTENT_DATA_H
#define VERSUS_GAME_MISSION_SPERSISTENT_DATA_H

#include "../../core/array_no_init.h"
#include "../../core/containers.h"
#include "../../core/string_no_init.h"
#include "../../object/object.h"
#include "persistent_data_types.h"

class ASLANClientLink;
class ULANErrorHandler;
class USPlayerProfile;

// SBase.SPersistentData: 0x1b8 bytes
class USPersistentData : public UPersistentData {
public:
    USPersistentData() {}
    virtual ~USPersistentData();
    static void InternalConstructor(void *Mem);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UBOOL eventCurLevelIsTutorial(INT &NumTut, INT &NumTeam);

    USPlayerProfile *PlayerProfile;
    ASLANClientLink *LQC;
    ULANErrorHandler *LANService;
    INT SpokenLanguage;
    BYTE GameMode;
    INT TimeLimit;
    INT SpiesLives;
    INT RespawnTime;
    INT SentriesLives;
    INT LevelGap;
    INT friendSlot;
    INT NumDisks;
    INT NumDisksToWin;
    INT NumDisksMax;
    INT iGamesInARow;
    INT iScoresInARow[2];
    INT iGamesPlayed;
    TArrayNoInit<INT> RandomMaps;
    INT LastTutoTeam;
    FStringNoInit TutoMapsA[5];
    FStringNoInit TutoMapsD[4];
    BYTE TutoMapsASize;
    BYTE TutoMapsDSize;
    INT iStatNbPlayers;
    FStringNoInit sStatPlayerName[4];
    INT iStatSpy[4];
    INT iStatNbObjectivesTaken[4];
    INT iStatKills[4];
    BITFIELD bStatSpyTeamWins : 1;
    BITFIELD LoopTuto : 1;
    BITFIELD teamMatch : 1;
    BITFIELD bRankingGame : 1;
    BITFIELD bAutoBalance : 1;
    BITFIELD bAlternateMode : 1;
    BITFIELD bRevenge : 1;
    BITFIELD bRandomMap : 1;
    FStringNoInit sPlayerNameInMenus;
};

#endif // VERSUS_GAME_MISSION_SPERSISTENT_DATA_H
