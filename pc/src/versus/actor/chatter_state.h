// chatter_state.h -- FChatterState, whether one voice channel is open
// The script packages do not know it. Its size, 0xc, is that of an element of the arrays that hold
// it; the member names are invented.
#ifndef VERSUS_ACTOR_CHATTER_STATE_H
#define VERSUS_ACTOR_CHATTER_STATE_H

#include "../../unreal_types.h"

struct FChatterState {
    BYTE ChatterId;
    INT bOpen : 1;
    INT bWanted : 1;
    INT unk_8;
};

#endif
