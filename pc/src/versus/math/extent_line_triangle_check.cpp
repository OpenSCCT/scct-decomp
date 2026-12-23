// extent_line_triangle_check.cpp -- swept cylinder against one triangle of a static mesh
// (Versus 0x148be0).

#define VERSUS_MATRIX_TRANSFORM_NORMAL_CALLED   // retail calls the copy out of line
#define VERSUS_PLANE_POINT_NORMAL_CALLED   // defined below, with PlaneCheck
#include "core_math.h"

#include "../static_mesh/collision_checks.h"

// FAKEMATCH: something the original FPlane(Base, Normal) constructor expands inline reaches a function
// this link cannot see, in a call that folds away. Callers therefore assume that the constructor may
// write any memory. Which expression it was is not known.
void FailCheck();
inline void PlaneCheck(UBOOL bValid)
{
    if (!bValid)
        FailCheck();
}

// FAKEMATCH: the original is FPlane::FPlane (0xc9d30), whose W is InBase | InNormal. Written out in
// this order the inlined sums come out as in retail.
inline FPlane::FPlane(const FVector &InBase, const FVector &InNormal)
    : FVector(InNormal),
      W((InBase.X * InNormal.X + (InBase.Y * InNormal.Y + InBase.Z * InNormal.Z)))
{
    PlaneCheck(1);
}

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

            Normal = (GMath_UnitX ^ Edge).UnsafeNormal();
            if ((Normal | Side) > 0.f)
                Normal = -Normal;
            if (!TestSeparatingPlane(
                    FPlane(*P, Normal), Start, Delta, Extent, T0, T1, HitNormal, bHit))
                return 0;

            Normal = (GMath_UnitY ^ Edge).UnsafeNormal();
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
            Normal = Normal.UnsafeNormal();
            if ((Normal | Edge) < 0.001f && (Normal | Side) < 0.001f)
            {
                if (!TestSeparatingPlane(
                        FPlane(*P, Normal), Start, Delta, Extent, T0, T1, HitNormal, bHit))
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
