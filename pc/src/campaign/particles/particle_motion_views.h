// particle_motion_views.h -- declarations that moving the particles needs in another form
#ifndef CAMPAIGN_PARTICLES_PARTICLE_MOTION_VIEWS_H
#define CAMPAIGN_PARTICLES_PARTICLE_MOTION_VIEWS_H

#include "../level/check_result.h"
#include "../math/app_math.h"

// VIEW: part of FRange, to be joined with random_ranges.h. That header also brings the bodies of
// the FRangeVector functions. Retail calls those at 0xa4770 and 0xa47d0, it does not expand them.
// The name GetSynchedRand is invented.
inline FLOAT FRange::GetSynchedRand() const
{
    FLOAT Alpha = appFrand();
    return (Min - Max) * Alpha + Max;
}

// FRange::GetRand: the same from the C runtime's generator. Both take the first bound as the upper
// one.
inline FLOAT FRange::GetRand() const { return Max + (Min - Max) * appFrandRaw(); }

// VIEW: part of FCheckResult, to be joined with ../level/check_result.h. Retail has two
// constructors, this one at 0x44740 and one with a time and a next result at 0x2ec80.
// FAKEMATCH: FCheckResult itself with the constructor that takes nothing. The name is invented.
struct FEmptyCheckResult : public FCheckResult {
    FEmptyCheckResult();                                    // 0x44740
};

#endif // CAMPAIGN_PARTICLES_PARTICLE_MOTION_VIEWS_H
