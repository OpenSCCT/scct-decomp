// sphere_views.h -- how a sphere moves to another space and grows
//
// VIEW: the bodies of math/bounds.cpp, to be joined with that source. Retail has both functions in the object of the meshes
// (0xc8b40 and 0xd4490), before the code that calls them: the compiler knows there that neither keeps an address.
#ifndef CAMPAIGN_MESH_SPHERE_VIEWS_H
#define CAMPAIGN_MESH_SPHERE_VIEWS_H

#include "../math/core_math.h"

// The larger of two numbers that are not negative, compared by their bits. The name is invented.
inline FLOAT MaxPositive(FLOAT A, FLOAT B)
{
    if (*(DWORD *)&A < *(DWORD *)&B)
        return B;
    return A;
}

// FSphere::TransformBy: a sphere moved by a matrix. It grows with the longest axis of the matrix. The name is the one of the
// Versus source.
inline FSphere FSphere::TransformBy(const FMatrix &M) const
{
    FSphere Result(M.TransformFVector(*this), 0.f);
    FVector XAxis(M.M[0][0], M.M[0][1], M.M[0][2]);
    FVector YAxis(M.M[1][0], M.M[1][1], M.M[1][2]);
    FVector ZAxis(M.M[2][0], M.M[2][1], M.M[2][2]);
    Result.W = appSqrt(MaxPositive(XAxis.SizeSquared(), MaxPositive(YAxis.SizeSquared(), ZAxis.SizeSquared()))) * W;
    return Result;
}

// FSphere::operator+=: the smallest sphere around both, for two spheres of which neither holds the other. The name is invented.
inline FSphere &FSphere::operator+=(const FSphere &Other)
{
    FVector Center = *this;
    FVector OtherCenter = Other;
    FLOAT Radius = W;
    FLOAT OtherRadius = Other.W;
    FVector Direction = OtherCenter - Center;
    FLOAT NewRadius = (Direction.Size() + OtherRadius + Radius) * 0.5f;
    Direction = Direction.SafeNormal();
    FVector End = Center - Direction * Radius;
    FVector OtherEnd = OtherCenter + Direction * OtherRadius;
    FVector Middle = (End + OtherEnd) * 0.5f;
    X = Middle.X;
    Y = Middle.Y;
    Z = Middle.Z;
    W = NewRadius;
    return *this;
}

#endif // CAMPAIGN_MESH_SPHERE_VIEWS_H
