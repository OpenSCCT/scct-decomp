// versus_frustums_intersect.cpp -- whether two view volumes of eight corners and six planes overlap
//
// The compiler orders the operands of a sum or product itself. The order follows the shape of the
// whole function, so which of the tests here are helpers of their own is part of the match.
#include "versus_build.h"
#include "unreal_types.h"

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FLOAT SizeSquared() const { return X * X + Y * Y + Z * Z; }
};

struct FPlane : public FVector {
    FLOAT W;

    FLOAT PlaneDot(const FVector &P) const { return X * P.X + Y * P.Y + Z * P.Z - W; }
};

struct FSphere : public FPlane {};

inline FLOAT Square(FLOAT F) { return F * F; }

// Eight corners and six bounding planes, with a sphere round them.
struct FViewFrustum {
    FVector Vertices[8];
    FPlane Planes[6];
    FSphere Bounds;

    UBOOL Intersects(const FViewFrustum &Other) const;
};

// The four corners of each face. The name is invented.
extern const INT FrustumFaces[6][4];

UBOOL QuadsIntersect(const FVector *A, const FVector *B);

// QuadsIntersect_51780: the same test for corners that are passed one by one. It is compared on its
// own elsewhere and is here so that the link gives it the convention of the executable.
__declspec(noinline) UBOOL QuadsIntersect_51780(const FVector &A0, const FVector &A1,
    const FVector &A2, const FVector &A3, const FVector &B0, const FVector &B1, const FVector &B2,
    const FVector &B3)
{
    FVector A[4];
    FVector B[4];
    A[0] = A0;
    A[1] = A1;
    A[2] = A2;
    A[3] = A3;
    B[0] = B0;
    B[1] = B1;
    B[2] = B2;
    B[3] = B3;
    return QuadsIntersect(A, B);
}

inline FLOAT DistSquared(const FVector &A, const FVector &B)
{
    return Square(A.X - B.X) + Square(A.Y - B.Y) + Square(A.Z - B.Z);
}

inline UBOOL SpheresApart(const FSphere &A, const FSphere &B)
{
    return DistSquared(A, B) > Square(A.W + B.W);
}

inline UBOOL IsOutside(const FPlane &Plane, const FVector &Point)
{
    return Plane.PlaneDot(Point) <= 0.0f;
}

// FViewFrustum::Intersects
__declspec(noinline) UBOOL FViewFrustum::Intersects(const FViewFrustum &Other) const
{
    if (SpheresApart(Bounds, Other.Bounds))
        return 0;

    // A volume whose corners all lie outside one plane of the other does not touch it. A corner
    // outside no plane lies within the other volume.
    INT Outside[8] = { 0, 0, 0, 0, 0, 0, 0, 0 };
    INT i, j;
    for (i = 0; i < 6; i++) {
        INT NumOutside = 0;
        for (j = 0; j < 8; j++) {
            INT bOutside = IsOutside(Planes[i], Other.Vertices[j]);
            NumOutside += bOutside;
            Outside[j] += bOutside;
        }
        if (NumOutside == 8)
            return 0;
    }
    for (j = 0; j < 8; j++) {
        if (Outside[j] == 0)
            return 1;
        Outside[j] = 0;
    }

    for (i = 0; i < 6; i++) {
        INT NumOutside = 0;
        for (j = 0; j < 8; j++) {
            INT bOutside = IsOutside(Other.Planes[i], Vertices[j]);
            NumOutside += bOutside;
            Outside[j] += bOutside;
        }
        if (NumOutside == 8)
            return 0;
    }
    for (j = 0; j < 8; j++)
        if (Outside[j] == 0)
            return 1;

    // Otherwise they touch only where their faces cross.
    for (i = 0; i < 6; i++)
        for (j = 0; j < 6; j++)
            if (QuadsIntersect_51780(Vertices[FrustumFaces[i][0]], Vertices[FrustumFaces[i][1]],
                    Vertices[FrustumFaces[i][2]], Vertices[FrustumFaces[i][3]],
                    Other.Vertices[FrustumFaces[j][0]], Other.Vertices[FrustumFaces[j][1]],
                    Other.Vertices[FrustumFaces[j][2]], Other.Vertices[FrustumFaces[j][3]]))
                return 1;
    return 0;
}

// Scaffolding for the link, not part of the unit.
UBOOL Driver_51870(const FViewFrustum *Volumes)
{
    return Volumes[0].Intersects(Volumes[1]) + Volumes[2].Intersects(Volumes[3]);
}
