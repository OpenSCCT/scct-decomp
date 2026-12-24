// random_source.h -- where the random numbers of the game come from. The names are invented, apart from the
// tag of the allocation, which is "RandFunc".
#ifndef CAMPAIGN_CORE_RANDOM_SOURCE_H
#define CAMPAIGN_CORE_RANDOM_SOURCE_H

#include "../math/app_math.h"

// Two functions that take the place of rand(), for example to play a recorded game.
struct FRandomSource {
    FLOAT (*Frand)();
    INT (*Rand)();
};

FRandomSource *appGetRandomSource();                    // 0x3ccbe0
void appSetRandomSource(const FRandomSource &Source);   // 0x3ccbf0
void appClearRandomSource();                            // 0x3ccc30

extern FRandomSource *GRandomSource;                    // 0x11254f48

#endif // CAMPAIGN_CORE_RANDOM_SOURCE_H
