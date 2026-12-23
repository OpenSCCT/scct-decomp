// ubi_ladder.h -- a row of a ladder of the ubi.com service
//
// Names are ours; they follow the columns the service calls GEN, SPY and SEN.
#ifndef VERSUS_SERVICE_UBI_LADDER_H
#define VERSUS_SERVICE_UBI_LADDER_H

#include "../ubi/ubi_arrays.h"
#include "ubi_client.h"

// What a player did in one role, or in both.
struct FLadderScore {
    INT NumGames;                  // 0x0
    INT NumWon;                    // 0x4
    INT Time;                      // 0x8
    BYTE unk_c[0x10 - 0xc];
    INT Score;                     // 0x10
    INT Rank;                      // 0x14
    INT WinRatio;                  // 0x18
    INT Level;                     // 0x1c
};

struct FLadderRow {
    FString Name;                  // 0x0
    FLadderScore Total;            // 0xc
    FLadderScore Spy;              // 0x2c
    FLadderScore Mercenary;        // 0x4c
};

// The rows own their names.
class FLadderRows : public TArray<FLadderRow> {
public:
    void Empty(INT Slack = 0);
};

#endif
