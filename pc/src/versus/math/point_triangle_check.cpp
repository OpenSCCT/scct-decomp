// point_triangle_check.cpp -- does a cylinder touch a triangle of a static mesh
// (Versus 0x146aa0)
//
// The same source gives this function exactly in the game, where it is built with link-time code
// generation, and in the shipped editor's plain build of it. The brackets around whole sums and
// around the quotient in the vector helpers count: this compiler keeps a bracketed float expression
// as a node of its own, and the numbering of the nodes decides the order of every x87 sum.

#define VERSUS_PLANE_POINT_NORMAL_CALLED   // defined below, with PlaneCheck
#include "../build.h"
#include "../../unreal_types.h"
#include "core_math.h"

// FAKEMATCH: the original is the constructor in versus/math/core_math.h, with the plain product. The brackets
// round it are an extra step, which gives retail's order of the x87 loads in this function.
inline FLOAT Dot(const FVector &A, const FVector &B)
{
    return (A.X * B.X + A.Y * B.Y + A.Z * B.Z);
}

inline FPlane::FPlane(const FVector &InBase, const FVector &InNormal)
    : FVector(InNormal), W((Dot(InBase, InNormal)))
{
}

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

template<class T> inline T Abs(const T A) { return (A >= (T)0) ? A : -A; }
template<class T> inline T Square(const T &A) { return A * A; }

inline FVector FVector::UnsafeNormal() const
{
    FLOAT Scale = (1.f / appSqrt((X * X + Y * Y + Z * Z)));
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

// operator^ (0x40540) -- the cross product.

// FCylinderPushOut (0x14a0b0) -- half size of an upright cylinder along Normal.
inline FLOAT FCylinderPushOut(const FVector &Normal, FLOAT Radius, FLOAT HalfHeight)
{
    FLOAT Z = Normal.Z;
    FLOAT Y2 = Square(Normal.Y);
    FLOAT X2 = Square(Normal.X);
    if (Square(Z) + X2 + Y2 < 0.001f)
        return 0.f;

    if (Abs(Normal.Z) <= 0.99999f)
    {
        DOUBLE RadialX2 = X2;
        DOUBLE RadialY2 = Y2;
        FLOAT Scale = (1.f / (FLOAT)sqrt(RadialX2 + RadialY2)) * Radius;
        return (FLOAT)((Scale * RadialY2) + (Scale * RadialX2) + Abs(Normal.Z) * HalfHeight);
    }
    return HalfHeight;
}

// ExpandPlaneByCylinder (0x146a50) -- Plane moved out by the size of the cylinder.
inline FPlane ExpandPlaneByCylinder(const FPlane &Plane, const FVector &Extent)
{
    FPlane Result = Plane;
    Result.W += FCylinderPushOut(Plane, Extent.X, Extent.Z);
    return Result;
}

// Leaves the function when Center lies outside the plane through Vertex that contains Edge and the
// axis. Side points into the triangle from Edge.
#define TEST_AXIS(Vertex, Edge, Side, Axis)                                              \
    {                                                                                    \
        Normal = (Axis ^ Edge).UnsafeNormal();                                           \
        if (((Normal | Side)) > 0.f)                                                       \
        {                                                                                \
            FVector Flipped = -Normal;                                                   \
            Normal = Flipped;                                                            \
        }                                                                                \
        if (ExpandPlaneByCylinder(FPlane(Vertex, Normal), Extent).PlaneDot(Center) > 0.f) \
            return 0;                                                                    \
    }

// One edge with its three planes, then the corner at Vertex seen from above.
#define TEST_EDGE(Vertex, Edge, Side)                                                    \
    if (Edge.SizeSquared2D() > 0.001f)                                                   \
    {                                                                                    \
        TEST_AXIS(Vertex, Edge, Side, GMath_UnitZ)                                       \
        TEST_AXIS(Vertex, Edge, Side, GMath_UnitX)                                       \
        TEST_AXIS(Vertex, Edge, Side, GMath_UnitY)                                       \
    }                                                                                    \
    Normal = Center - Vertex;                                                            \
    Normal.Z = 0.f;                                                                      \
    if (Normal.SizeSquared2D() > Square(Extent.X)                                        \
        && (Normal | Edge) < 0.001f                                                      \
        && (Normal | Side) < 0.001f)                                                     \
        return 0;

// PointTriangleCheck -- 0 when a plane or a corner separates the cylinder from the triangle.
UBOOL PointTriangleCheck(
    const FVector &V0,
    const FVector &V1,
    const FVector &V2,
    const FVector &Center,
    const FVector &Extent)
{
    FVector Normal;
    FVector Edge = (V1 - V0).UnsafeNormal();
    FVector Side = (V2 - V0).UnsafeNormal();
    TEST_EDGE(V0, Edge, Side)

    FVector Back = -Edge;
    FVector Edge2 = (V2 - V1).UnsafeNormal();
    TEST_EDGE(V1, Edge2, Back)

    FVector Back2 = -Side;
    FVector Side2 = -Edge2;
    TEST_EDGE(V2, Back2, Side2)
    return 1;
}

// Scaffolding for the link, not part of the unit.
UBOOL Driver_146aa0(const FVector *V, const FVector *Center, const FVector *Extent)
{
    return PointTriangleCheck(V[0], V[1], V[2], *Center, *Extent)
        && PointTriangleCheck(V[2], V[1], V[0], *Extent, *Center);
}
