// versus_extent_line_triangle_check.cpp -- swept cylinder against one triangle of a static mesh
// (Versus 0x148be0).

#include "versus_static_mesh_collision_checks.h"

// FAKEMATCH: the original is FPlane::FPlane (0xc9d30), whose W is InBase | InNormal. Written out in
// this order the inlined sums come out as in retail.
inline FPlane::FPlane(const FVector &InBase, const FVector &InNormal)
    : FVector(InNormal),
      W((InBase.X * InNormal.X + (InBase.Y * InNormal.Y + InBase.Z * InNormal.Z)))
{
    PlaneCheck(1);
}

// FAKEMATCH: the original is FVector::UnsafeNormal at every call. Retail's inliner leaves these call
// sites out of line and expands the others; this twin marks which.
__declspec(noinline) inline FVector FVector::UnsafeNormalCall() const
{
    FLOAT Scale = 1.f / appSqrt(X * X + Y * Y + Z * Z);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

// FAKEMATCH: the original is FPlane::FPlane(const FVector &, const FVector &) (0xc9d30), which retail
// calls out of line here.
struct FPlaneCall : public FPlane
{
    __declspec(noinline) FPlaneCall(const FVector &InBase, const FVector &InNormal)
        : FPlane(InBase, InNormal)
    {
    }
};

// ExtentLineTriangleCheck -- separating-axis test of a moving cylinder against the triangle V0 V1 V2;
// narrows T0..T1 and keeps the normal of the last plane entered. Name invented.
UBOOL ExtentLineTriangleCheck(
    const FVector &Start,
    const FVector &Extent,
    const FVector &Delta,
    FLOAT &T0,
    FLOAT &T1,
    FVector &HitNormal,
    const FVector &V0,
    const FVector &V1,
    const FVector &V2)
{
    FBox TriangleBox;
    FindMinMax(V0.X, V1.X, V2.X, TriangleBox.Min.X, TriangleBox.Max.X);
    FindMinMax(V0.Y, V1.Y, V2.Y, TriangleBox.Min.Y, TriangleBox.Max.Y);
    FindMinMax(V0.Z, V1.Z, V2.Z, TriangleBox.Min.Z, TriangleBox.Max.Z);

    UBOOL bHit = 0;
    FVector StartToCenter = Start - TriangleBox.GetCenter();
    FPlane TrianglePlane(HitNormal, V0 | HitNormal);
    if (!TestBoxAxes(TriangleBox, Start, Delta, Extent, StartToCenter,
            T0, T1, HitNormal, bHit))
        return 0;
    if (!TestSeparatingPlane(TrianglePlane, Start, Delta, Extent, T0, T1, HitNormal, bHit))
        return 0;
    if (!TestSeparatingPlane(TrianglePlane.Flip(), Start, Delta, Extent, T0, T1, HitNormal, bHit))
        return 0;

    const FVector *P = &V0;
    const FVector *Q = &V1;
    const FVector *R = &V2;
    for (INT i = 0; i < 3; i++)
    {
        FVector Edge = (*Q - *P).UnsafeNormal();
        FVector Side = (*R - *P).UnsafeNormal();
        FVector Normal;

        if (Edge.SizeSquared2D() > 0.001f)
        {
            Normal = (GMath_UnitZ ^ Edge).UnsafeNormal();
            if ((Normal | Side) > 0.f)
                Normal = -Normal;
            if (!TestSeparatingPlane(
                    FPlane(*P, Normal), Start, Delta, Extent, T0, T1, HitNormal, bHit))
                return 0;

            Normal = (GMath_UnitX ^ Edge).UnsafeNormalCall();
            if ((Normal | Side) > 0.f)
                Normal = -Normal;
            if (!TestSeparatingPlane(
                    FPlane(*P, Normal), Start, Delta, Extent, T0, T1, HitNormal, bHit))
                return 0;

            Normal = (GMath_UnitY ^ Edge).UnsafeNormalCall();
            if ((Normal | Side) > 0.f)
                Normal = -Normal;
            if (!TestSeparatingPlane(
                    FPlane(*P, Normal), Start, Delta, Extent, T0, T1, HitNormal, bHit))
                return 0;
        }

        Normal = Start - *P;
        Normal.Z = 0.f;
        if (Normal.SizeSquared2D() > 0.001f)
        {
            Normal = Normal.UnsafeNormalCall();
            if ((Normal | Edge) < 0.001f && (Normal | Side) < 0.001f)
            {
                if (!TestSeparatingPlane(
                        FPlaneCall(*P, Normal), Start, Delta, Extent, T0, T1, HitNormal, bHit))
                    return 0;
            }
        }

        const FVector *First0 = P;
        P = Q;
        Q = R;
        R = First0;
    }
    return bHit;
}

// Scaffolding for the link, not part of the units.
void Escape(const void *);

UBOOL Driver_148be0(FStaticMeshExtentLineCheck *Check, FVector *V)
{
    FLOAT T0 = 0.f;
    FLOAT T1 = Check->Result->Time;
    UBOOL Hit = ExtentLineTriangleCheck(
        Check->Start, Check->Extent, Check->Delta, T0, T1, V[3], V[0], V[1], V[2]);
    Check->Result->Time = T0 + T1;
    return Hit;
}
