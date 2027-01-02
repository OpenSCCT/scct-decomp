// cylinder_shape.cpp -- the shape of a cylinder for the rigid body of an actor

#include "../lib/havok/hk_array.h"
#define __PLACEMENT_NEW_INLINE

#include "../lib/havok/hull/convex_hull.h"
#include "../lib/havok/point_shapes.h"
#include "../math/core_math.h"
#include "cylinder_shape.h"

// CreateCylinderShape: a cylinder round the origin along an axis as the smallest shape round the corners of its two
// ends. The name is invented.
hkConvexShape *CreateCylinderShape(INT Axis, INT NumSides, FLOAT Radius, FLOAT HalfHeight)
{
    INT NumPoints = NumSides * 2;
    FLOAT Step = 2.0 * 3.14159265358979323846 / NumSides;
    INT Up = 0;
    INT Side1 = 1;
    INT Side2 = 2;
    switch (Axis) {
    case 1:
        Up = 1;
        Side1 = 0;
        break;
    case 2:
        Up = 2;
        Side2 = 0;
        break;
    }
    hkArray<hkVector4> Points(NumPoints);
    FVector Point;
    for (INT i = 0; i < NumPoints; i++) {
        FLOAT Angle = (i + 1) * Step;
        Point[Side1] = appCos(Angle) * Radius;
        Point[Side2] = appSin(Angle) * Radius;
        Point[Up] = i < NumSides ? HalfHeight : -HalfHeight;
        Points[i].set(Point.X * 0.01f, Point.Y * 0.01f, Point.Z * 0.01f);
    }
    hkArray<hkVector4> Planes;
    hkStridedPoints Strided;
    Strided.m_points = &Points[0].x;
    Strided.m_numPoints = NumPoints;
    Strided.m_stride = sizeof(hkVector4);
    hkHullGeometry Hull;
    hkBuildHull(Strided, Hull, Planes);
    Strided.m_numPoints = Hull.m_points.getSize();
    Strided.m_points = &Hull.m_points[0].x;
    Strided.m_stride = sizeof(hkVector4);
    return new hkConvexVerticesShape(Strided, Planes);
}
