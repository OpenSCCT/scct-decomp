// circle_intersections.cpp -- where two circles or two spheres meet
#include "circle.h"

// FCircle::IntersectAsSphere: the circle in which two spheres cross. Returns 1 or a negative reason. The name is
// invented.
INT FCircle::IntersectAsSphere(const FCircle &Other, FCircle &Circle, FVector &Normal) const
{
    FLOAT DistSquared, RadiusSquared, Along, CircleSquared;
    FVector Delta;
    Delta.X = Other.Center.X - Center.X;
    Delta.Y = Other.Center.Y - Center.Y;
    Delta.Z = Other.Center.Z - Center.Z;
    DistSquared = Delta.SizeSquared();
    FLOAT R0 = Radius;
    FLOAT R1 = Other.Radius;
    if (DistSquared > Square(R0 + R1))
        return CIRCLE_Apart;

    RadiusSquared = Square(Radius);
    Along = ((RadiusSquared - Square(Other.Radius)) * (1.f / DistSquared) + 1.f) * 0.5f;
    if (Along < 0.f || Along > 1.f)
        return CIRCLE_Inside;
    CircleSquared = RadiusSquared - Along * Along * DistSquared;
    if (CircleSquared < 0.f)
        return CIRCLE_Inside;
    Circle.Center = Center + Delta * Along;
    Circle.Radius = appSqrt(CircleSquared);
    Normal = Delta;
    Normal.Normalize();
    return 1;
}
