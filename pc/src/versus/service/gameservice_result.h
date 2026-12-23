// gameservice_result.h -- one line of the last match's results
//
// The struct name and the member names are ours.
#ifndef VERSUS_SERVICE_GAMESERVICE_RESULT_H
#define VERSUS_SERVICE_GAMESERVICE_RESULT_H

#include "../build.h"
#include "../../unreal_types.h"

// One player's line of the last match's results.
struct FGameServiceResult {
    TCHAR Name[0x10];
    INT   Team;
    INT   GlobalScore;
    INT   GlobalLevel;
    FLOAT LeaveTime;                 // later than any time for a player who stayed
    INT   TimePlayed;                // seconds
    INT   Kills;
    INT   Deaths;
    INT   NumObjectives;
    INT   Gadgets;
};

#endif
