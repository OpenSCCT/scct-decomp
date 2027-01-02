// nearness.h -- whether points and angles lie close together
//
// The name FPointsAreNear is that of Versus. The others are invented.
#ifndef CAMPAIGN_MATH_NEARNESS_H
#define CAMPAIGN_MATH_NEARNESS_H

#include "core_math.h"

UBOOL FPointsAreNear(const FVector &Point1, const FVector &Point2, FLOAT Dist);     // 0x71480
UBOOL PointsAreNear2D(const FVector &A, const FVector &B, FLOAT Distance);          // 0x185c20

// Whether two angles differ by less than five units (0x185040).
inline UBOOL AnglesAreNear(INT A, INT B)
{
    return Abs((A & 0xffff) - (B & 0xffff)) < 5;
}

#endif // CAMPAIGN_MATH_NEARNESS_H
