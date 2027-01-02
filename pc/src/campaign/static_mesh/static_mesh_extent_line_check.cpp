// static_mesh_extent_line_check.cpp -- the way of an upright cylinder against the triangles of a static mesh
#include "../collision/collision_math.h"

// CylinderPushOut: how far an upright cylinder reaches along Normal from its middle. Normal need not have unit length:
// a very short one gives 0, one that points almost straight up or down gives Height. The name is invented.
FLOAT CylinderPushOut(const FVector &Normal, FLOAT Radius, FLOAT Height)
{
    if (Normal.SizeSquared() < 0.001f)
        return 0.f;
    if (Abs(Normal.Z) <= 0.99999f) {
        FLOAT XX = Normal.X * Normal.X;
        FLOAT YY = Normal.Y * Normal.Y;
        FLOAT Scale = Radius / appSqrt(XX + YY);
        return Abs(Scale * XX) + Abs(Scale * YY) + Abs(Height * Normal.Z);
    }
    return Height;
}
