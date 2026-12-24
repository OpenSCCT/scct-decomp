// random_ranges.h -- a random value within a range. The names of the GetSynchedRand functions are invented.
#ifndef CAMPAIGN_PARTICLES_RANDOM_RANGES_H
#define CAMPAIGN_PARTICLES_RANDOM_RANGES_H

#include "../math/core_math.h"
#include "../math/app_math.h"
#include "random_vectors.h"

// Both take the first bound as the upper one.
inline FLOAT FRange::GetSynchedRand() const
{
    FLOAT Alpha = appFrand();
    return (Min - Max) * Alpha + Max;
}

inline FLOAT FRange::GetRand() const { return Max + (Min - Max) * appFrandRaw(); }

#endif // CAMPAIGN_PARTICLES_RANDOM_RANGES_H
