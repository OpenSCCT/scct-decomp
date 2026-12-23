// timing.h -- the engine's clocks and frame counter
#ifndef VERSUS_CORE_TIMING_H
#define VERSUS_CORE_TIMING_H

#include "../../unreal_types.h"

extern DOUBLE GSecondsPerCycle;
extern __int64 GFrameCounter;    // name inferred
extern INT unk_10ccb43c;
extern UBOOL GTimestamp;    // non-zero when the performance counter stands in for rdtsc

#endif
