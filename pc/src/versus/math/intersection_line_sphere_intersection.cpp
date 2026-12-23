// intersection_line_sphere_intersection.cpp -- LineSphereIntersection
//
// Segment / line / sphere geometry helpers (UE2 UnMath style).

#include "../build.h"
#include "../../unreal_types.h"
#include "core_math.h"

extern "C" double sqrt(double);
#pragma intrinsic(sqrt)
inline double appSqrt(double Value) { return sqrt(Value); }

// LineSphereIntersection: ray / sphere intersection; writes the hit distance along the ray.
UBOOL LineSphereIntersection(const FVector &Origin, const FVector &Center, const FVector &Direction, FLOAT Radius, FLOAT &OutTime)
{
    FVector Dir = Direction;
    Dir.Normalize();
    FVector Delta = Center - Origin;
    // Written out rather than Delta | Dir: this grouping is what reproduces retail's x87 stack order.
    FLOAT B = Dir.X * Delta.X + (Dir.Y * Delta.Y + Dir.Z * Delta.Z);
    FLOAT DistSquared = Delta | Delta;
    Radius = Radius * Radius;
    if (B < 0.f && DistSquared > Radius)
        return 0;
    FLOAT M = DistSquared - B * B;
    if (M > Radius)
        return 0;
    FLOAT Q = (FLOAT)appSqrt(Radius - M);
    if (DistSquared > Radius)
        OutTime = B - Q;
    else
        OutTime = B + Q;
    return 1;
}

void Driver_52d00(UBOOL *R, const FVector *C, const FVector *O, const FVector *D, FLOAT Rad, FLOAT *T) { *R = LineSphereIntersection(*O, *C, *D, Rad, *T); }
