// particle_motion_views.h -- the random ranges in the form that moving the particles needs
#ifndef CAMPAIGN_PARTICLES_PARTICLE_MOTION_VIEWS_H
#define CAMPAIGN_PARTICLES_PARTICLE_MOTION_VIEWS_H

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

#endif // CAMPAIGN_PARTICLES_PARTICLE_MOTION_VIEWS_H
