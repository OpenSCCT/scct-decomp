// bounds.cpp -- boxes and spheres moved to another space
#include "core_math.h"

// The larger of two numbers that are not negative, compared by their bits. The name is invented.
inline FLOAT MaxPositive(FLOAT A, FLOAT B)
{
    if (*(DWORD *)&A < *(DWORD *)&B)
        return B;
    return A;
}

// FBox::TransformBy: the box around the eight corners after each was moved into Coords. The name is the one of the Versus source.
FBox FBox::TransformBy(const FCoords &Coords) const
{
    FBox NewBox(0);
    for (INT i = 0; i < 2; i++)
        for (INT j = 0; j < 2; j++)
            for (INT k = 0; k < 2; k++)
                NewBox += FVector(GetExtrema(i).X, GetExtrema(j).Y, GetExtrema(k).Z).TransformPointBy(Coords);
    return NewBox;
}

// FSphere::TransformBy: a sphere moved by a matrix. It grows with the longest axis of the matrix. The name is the one of the
// Versus source.
FSphere FSphere::TransformBy(const FMatrix &M) const
{
    FSphere Result(M.TransformFVector(*this), 0.f);
    FVector XAxis(M.M[0][0], M.M[0][1], M.M[0][2]);
    FVector YAxis(M.M[1][0], M.M[1][1], M.M[1][2]);
    FVector ZAxis(M.M[2][0], M.M[2][1], M.M[2][2]);
    Result.W = appSqrt(MaxPositive(XAxis.SizeSquared(), MaxPositive(YAxis.SizeSquared(), ZAxis.SizeSquared()))) * W;
    return Result;
}

// FSphere::operator+=: the smallest sphere around both, for two spheres of which neither holds the other. The name is invented.
FSphere &FSphere::operator+=(const FSphere &Other)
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
