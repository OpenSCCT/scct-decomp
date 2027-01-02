// circle_crossing.cpp -- where two circles of the ground plane meet
#include "circle.h"

// FCircle::Intersect: where two circles of the ground plane cross. Returns the number of points or a negative
// reason. The name is invented.
INT FCircle::Intersect(const FCircle &Other, FVector &PointA, FVector &PointB) const
{
    FLOAT R0 = Radius;
    FLOAT R1 = Other.Radius;
    FLOAT DistSquared, Sum, SumSquared, Difference, DifferenceSquared, InvDistSquared, Along, Aside, Ratio;
    FVector Delta = Other.Center - Center;
    INT Result;
    DistSquared = Square(Delta.X) + Square(Delta.Y);
    if (DistSquared == 0.f && R0 == R1)
        return CIRCLE_Same;

    Sum = R0 + R1;
    SumSquared = Sum * Sum;
    if (DistSquared > SumSquared)
        return CIRCLE_Apart;

    Difference = R0 - R1;
    DifferenceSquared = Difference * Difference;
    if (DistSquared < DifferenceSquared)
        return CIRCLE_Inside;

    if (DistSquared < SumSquared) {
        if (DifferenceSquared < DistSquared) {
            InvDistSquared = 1.f / DistSquared;
            Along = ((R0 * R0 - R1 * R1) * InvDistSquared + 1.f) * 0.5f;
            FVector Middle = Center + Delta * Along;
            Aside = appSqrt(R0 * R0 * InvDistSquared - Along * Along);
            FVector Side(Delta.Y, -Delta.X, 0.f);
            Result = CIRCLE_Cross;
            PointA = Middle - Side * Aside;
            PointB = Middle + Side * Aside;
        } else {
            Result = CIRCLE_Touch;
            PointA = Center + Delta * (R0 / Difference);
        }
    } else {
        Result = CIRCLE_Touch;
        PointA = Center + Delta * (R0 / Sum);
    }
    return Result;
}
