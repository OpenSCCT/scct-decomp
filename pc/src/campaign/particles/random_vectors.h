// random_vectors.h -- a random vector within a range. The name GetSynchedRand is invented.
#ifndef CAMPAIGN_PARTICLES_RANDOM_VECTORS_H
#define CAMPAIGN_PARTICLES_RANDOM_VECTORS_H

#include "../math/core_math.h"

inline FVector FRangeVector::GetSynchedRand() const
{
    return FVector(X.GetSynchedRand(), Y.GetSynchedRand(), Z.GetSynchedRand());
}

inline FVector FRangeVector::GetRand() const { return FVector(X.GetRand(), Y.GetRand(), Z.GetRand()); }

#endif // CAMPAIGN_PARTICLES_RANDOM_VECTORS_H
