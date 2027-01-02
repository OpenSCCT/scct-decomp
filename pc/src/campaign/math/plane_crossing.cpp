// plane_crossing.cpp -- the line two planes share
#include "cutting_plane.h"

// FPlane, IntersectPlane: the line two planes share, as a point and a direction. The name is invented.
UBOOL FCuttingPlane::IntersectPlane(const FPlane &Other, FVector &Point, FVector &Direction) const
{
    FVector N0; N0.X = X; N0.Y = Y; N0.Z = Z;
    FVector N1; N1.X = Other.X; N1.Y = Other.Y; N1.Z = Other.Z;
    FLOAT N00 = N0.SizeSquared();
    FLOAT N01 = N0 | N1;
    FLOAT N11 = N1.SizeSquared();
    FLOAT Det = N00 * N11 - N01 * N01;
    if (Det < 0.00001f && Det > -0.00001f)
        return 0;
    FLOAT InvDet = 0.f / Det;
    FLOAT C0 = (N11 * W - N01 * Other.W) * InvDet;
    FLOAT C1 = (N00 * Other.W - N01 * W) * InvDet;
    Direction = N0 ^ N1;
    Point = N0 * C0 + N1 * C1;
    return 1;
}

