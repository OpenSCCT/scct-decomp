// gameservice_match.h -- the replicated state of a match that UGameServiceSubsystem reads
//
// Member names are the script variables of Engine.GameReplicationInfo and
// Engine.PlayerReplicationInfo.
#ifndef VERSUS_SERVICE_GAMESERVICE_MATCH_H
#define VERSUS_SERVICE_GAMESERVICE_MATCH_H

#include "gameservice.h"
#include "../core/name.h"
#include "../core/name_table.h"
#include "../game/mission/sbase_game_info.h"
#include "../game/player/splayer_controller.h"
#include "../game/objects/objectives.h"

enum { UBI_LADDER_MATCH = 4 };                   // FUbiClient::State

// A time no match reaches.
extern const FLOAT GNever;                       // 0x10bff190: 1e30

// How long the results of a match are kept, in seconds.
extern const FLOAT GResultsDelay;                // 0x10bff194: 30
extern const FLOAT GDisconnectionDelay;          // 0x10bff19c: 1

// The numbers at 0x50 of the object a level holds at 0x10: they identify the map.
struct FMapGuid {
    INT A;
    INT B;
    INT C;
    INT D;
};
struct UMapFile {
    BYTE     unk_0[0x50];
    FMapGuid Guid;                               // 0x50
};

enum { NM_DedicatedServer = 1 };

// Core.Object.EGameMode
enum {
    GM_DiskHunt = 4,
    GM_Multi    = 5
};

// Engine.Level, as far as the game service reads it.
class ULevel {
public:
    BYTE             unk_0[0x10];
    UMapFile        *unk_10;                     // 0x10
    BYTE             unk_14[0x18];
    TArray<AActor *> Actors;                     // 0x2c
    BYTE             unk_38[0x34];
    TArray<AActor *> unk_6c;                     // 0x6c
    BYTE             unk_78[0x54];
    TArray<AActor *> unk_cc;                     // 0xcc: the objectives
    BYTE             unk_d8[0x14];
    UObject         *unk_ec;                     // 0xec

    ALevelInfo *GetLevelInfo() { return (ALevelInfo *)Actors(0); }
};

#endif // VERSUS_GAMESERVICE_MATCH_H
