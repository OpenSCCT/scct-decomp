// circle.h -- FCircle, a circle on the ground or where two spheres meet
#ifndef CAMPAIGN_MATH_CIRCLE_H
#define CAMPAIGN_MATH_CIRCLE_H

#include "core_math.h"

// What the intersections of this header answer: the number of points, or why there are none. The names are invented.
enum ECircleIntersection {
    CIRCLE_Apart = -3,
    CIRCLE_Inside = -2,
    CIRCLE_Same = -1,
    CIRCLE_Touch = 1,
    CIRCLE_Cross = 2
};

// A center and a radius. The type and its names are invented; the size is that of the caller's array at 0xd5b40.
struct FCircle {
    FVector Center;
    FLOAT Radius;

    FCircle();                                          // 0x3fdeb0
    FCircle(const FVector &InCenter, FLOAT InRadius);   // 0x3fdee0

    // Where two circles of the ground plane cross. The heights take no part.
    INT Intersect(const FCircle &Other, FVector &PointA, FVector &PointB) const;                // 0x3fdf10
    // The circle in which two spheres of these centers and radii cross, and the direction through it.
    INT IntersectAsSphere(const FCircle &Other, FCircle &Circle, FVector &Normal) const;        // 0x3fe1a0
};

#endif // CAMPAIGN_MATH_CIRCLE_H
