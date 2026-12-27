// range_limits.h -- the largest value and the width of ranges, as the emitters use them for their boxes
#ifndef CAMPAIGN_PARTICLES_RANGE_LIMITS_H
#define CAMPAIGN_PARTICLES_RANGE_LIMITS_H

#include "../math/core_math.h"

// Max3: the largest of three values. The name is invented.
template<class T> inline T Max3(const T A, const T B, const T C) { return Max(Max(A, B), C); }

// FRange::GetMax: the larger of its two ends. The name is taken over from Versus.
inline FLOAT FRange::GetMax() const { return ::Max(Min, Max); }
// FRange::GetMin: the smaller of its two ends. The name is taken over from Versus.
inline FLOAT FRange::GetMin() const { return ::Min(Min, Max); }
// FRange::Size: how far its ends lie apart. The name is taken over from Versus.
inline FLOAT FRange::Size() const { return GetMax() - GetMin(); }
inline FLOAT FVector::GetMax() const { return Max3(X, Y, Z); }
__forceinline FLOAT FRangeVector::GetMax() const { return Max3(X.GetMax(), Y.GetMax(), Z.GetMax()); }
__forceinline FLOAT FRangeVector::GetMaxSize() const { return Max3(X.Size(), Y.Size(), Z.Size()); }

#endif // CAMPAIGN_PARTICLES_RANGE_LIMITS_H
