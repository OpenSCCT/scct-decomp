// versus_static_mesh_point_triangle.cpp -- cylinder against one triangle of a static mesh
// (Versus 0x146aa0).

#include "versus_static_mesh_collision_checks.h"

// FPlane::FPlane(const FVector &, const FVector &) (0xc9d30).
inline FPlane::FPlane(const FVector &InBase, const FVector &InNormal)
    : FVector(InNormal), W(InBase | InNormal)
{
    PlaneCheck(1);
}

// PointTriangleCheck -- does a cylinder at Center touch the triangle? Separating planes through each
// edge, then a radius test at each corner. Name invented.
UBOOL PointTriangleCheck(
    const FVector &V0,
    const FVector &V1,
    const FVector &V2,
    const FVector &Center,
    const FVector &Extent)
{
    FLOAT RadiusSquared = Square(Extent.X);
    FVector Edge = (V1 - V0).UnsafeNormal();
    FVector Side = (V2 - V0).UnsafeNormal();

#define TEST_AXIS(Vertex, Edge, Side, Axis)                                         \
    {                                                                               \
        FVector Normal = (Axis ^ Edge).UnsafeNormal();                              \
        if ((Normal | Side) > 0.f)                                                  \
            Normal = -Normal;                                                       \
        if (ExpandPlaneByCylinder(FPlane(Vertex, Normal), Extent).PlaneDot(Center) > 0.f) \
            return 0;                                                               \
    }
#define TEST_CORNER(Vertex, Edge, Side)                                             \
    if (Edge.SizeSquared2D() > 0.001f)                                              \
    {                                                                               \
        TEST_AXIS(Vertex, Edge, Side, GMath_UnitZ)                                  \
        TEST_AXIS(Vertex, Edge, Side, GMath_UnitX)                                  \
        TEST_AXIS(Vertex, Edge, Side, GMath_UnitY)                                  \
    }                                                                               \
    {                                                                               \
        FVector Offset(Center.X - Vertex.X, Center.Y - Vertex.Y, 0.f);              \
        if (Offset.SizeSquared2D() > RadiusSquared                                  \
            && (Offset | Edge) < 0.001f                                             \
            && (Offset | Side) < 0.001f)                                            \
            return 0;                                                               \
    }

    TEST_CORNER(V0, Edge, Side)

    FVector Back = -Edge;
    Edge = (V2 - V1).UnsafeNormal();
    TEST_CORNER(V1, Edge, Back)

    Back = -Side;
    Side = -Edge;
    TEST_CORNER(V2, Back, Side)

    return 1;
}
