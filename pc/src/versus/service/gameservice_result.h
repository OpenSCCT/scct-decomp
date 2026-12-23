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
    INT   unk_20;
    INT   unk_24;
    INT   unk_28;
    FLOAT unk_2c;
    INT   unk_30;
    INT   unk_34;
    INT   unk_38;
    INT   unk_3c;
    INT   unk_40;
};

#endif
