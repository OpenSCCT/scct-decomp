// hull_check.cpp -- the planes of a finished hull and the test of points against them
#include "hull_check.h"

// hkFindSharedHullEdges: notes which edges of the triangle a are edges of the triangle b as well.
// Returns false when one of them was shared already. The name is invented.
hkBool hkFindSharedHullEdges(const hkHullPlane& a, const hkHullPlane& b, hkBool& isAbShared,
                             hkBool& isBcShared, hkBool& isCaShared)
{
    int a0 = *a.m_a;
    int a1 = *a.m_b;
    int a2 = *a.m_c;
    int b0 = *b.m_a;
    int b1 = *b.m_b;
    int b2 = *b.m_c;
    bool isOk = true;
    if (a0 == b0) {
        if (a1 == b1 || a1 == b2) {
            if (isAbShared) {
                isOk = false;
            }
            isAbShared = true;
        }
        if (a2 == b1 || a2 == b2) {
            if (isBcShared) {
                isOk = false;
            }
            isBcShared = true;
        }
    }
    if (a0 == b1) {
        if (a1 == b2) {
            if (isAbShared) {
                isOk = false;
            }
            isAbShared = true;
        }
        if (a2 == b2) {
            if (isBcShared) {
                isOk = false;
            }
            isBcShared = true;
        }
    }
    if ((a1 == b0 && (a2 == b1 || a2 == b2)) || (a1 == b1 && a2 == b2)) {
        if (isCaShared) {
            isOk = false;
        }
        isCaShared = true;
    }
    return isOk;
}

// hkIsFlatHullOk: does a hull without a volume hold all points, and does each edge of a triangle
// belong to another triangle as well? The name is invented.
hkBool hkIsFlatHullOk(const hkArray<hkVector4>& points, const hkHullTopology& topology,
                      const hkArray<hkVector4>& hullPoints, const hkArray<hkVector4>& planes,
                      const hkArray<hkHullPlane>& triangles, hkReal tolerance)
{
    hkBool isOk = true;
    isOk = isOk && hkArePointsInHull(points, hullPoints, planes, tolerance);
    for (int i = 0; i < triangles.getSize(); ++i) {
        hkBool isAbShared = false;
        hkBool isBcShared = false;
        hkBool isCaShared = false;
        for (int j = 0; j < triangles.getSize(); ++j) {
            if (j != i) {
                hkFindSharedHullEdges(triangles[i], triangles[j], isAbShared, isBcShared,
                                      isCaShared);
            }
        }
        isOk = isOk && isAbShared && isBcShared && isCaShared;
    }
    return isOk;
}

// Do two triangles have the same corners and the same plane?
static __forceinline bool isSameTriangle(const hkHullPlane& a, const hkHullPlane& b)
{
    return *a.m_a == *b.m_a && *a.m_b == *b.m_b && *a.m_c == *b.m_c
           && a.m_plane.equals4(b.m_plane, 0.001f);
}

// hkIsHullOk: does a hull hold all points, is each edge shared by two triangles, and do the numbers
// of corners, edges and faces agree? The name is invented.
hkBool hkIsHullOk(const hkArray<hkVector4>& points, const hkHullTopology& topology,
                  const hkArray<hkVector4>& hullPoints, const hkArray<hkVector4>& planes,
                  const hkArray<hkHullPlane>& triangles, hkReal tolerance)
{
    hkBool isOk = true;
    isOk = isOk && hkArePointsInHull(points, hullPoints, planes, tolerance);
    for (int i = 0; i < triangles.getSize(); ++i) {
        isOk = isOk && *triangles[i].m_a != *triangles[i].m_b
               && *triangles[i].m_b != *triangles[i].m_c;
        hkBool isAbShared = false;
        hkBool isBcShared = false;
        hkBool isCaShared = false;
        for (int j = 0; j < triangles.getSize(); ++j) {
            if (j != i) {
                isOk = isOk && !isSameTriangle(triangles[i], triangles[j])
                       && hkFindSharedHullEdges(triangles[i], triangles[j], isAbShared,
                                                isBcShared, isCaShared);
            }
        }
        isOk = isOk && isAbShared && isBcShared && isCaShared;
    }
    int numPoints = hullPoints.getSize();
    if (numPoints > 2) {
        isOk = isOk && triangles.getSize() - topology.m_edges.getSize() / 2 + numPoints - 2 == 0;
    }
    return isOk;
}

// hkGetHullPlanes: the planes of a hull. Returns whether the hull is flat. The name is invented.
hkBool hkGetHullPlanes(const hkHullTolerances& tolerances, const hkHullTopology& topology,
                       const hkArray<hkVector4>& hullPoints, hkArray<hkVector4>& planes)
{
    hkArray<hkHullPlane> triangles;
    hkBool isFlat;
    hkFindHullPlanes(tolerances, topology, hullPoints, planes, triangles, isFlat);
    return isFlat;
}

// hkCheckHull: finds the planes of a hull and tests all points against them. The name is invented.
hkBool hkCheckHull(const hkHullTolerances& tolerances, const hkVector4* points, int numPoints,
                   const hkHullTopology& topology, hkArray<hkVector4>& hullPoints)
{
    hkBool isFlat = false;
    hkArray<hkHullPlane> triangles;
    hkArray<hkVector4> planes;
    hkReal tolerance = tolerances.unk_14;
    hkArray<hkVector4> scaledPoints;
    for (int i = 0; i < numPoints; ++i) {
        scaledPoints.pushBack(points[i]);
    }
    hkVector4 hullSize;
    hkVector4 hullCenter;
    hkScaleHullPoints(hullPoints, hullSize, hullCenter);
    hkVector4 size;
    hkVector4 center;
    hkScaleHullPoints(scaledPoints, size, center);
    hkFindHullPlanes(tolerances, topology, hullPoints, planes, triangles, isFlat);
    hkBool isOk;
    if (isFlat) {
        isOk = hkIsFlatHullOk(scaledPoints, topology, hullPoints, planes, triangles, tolerance);
    } else {
        isOk = hkIsHullOk(scaledPoints, topology, hullPoints, planes, triangles, tolerance);
    }
    hkUnscaleHullPoints(hullPoints, hullSize, hullCenter);
    hkUnscaleHullPoints(scaledPoints, size, center);
    return isOk;
}

template void hkArray<hkHullPlane>::pushBack(const hkHullPlane& value);
template void hkArray<hkHullPlane>::setSize(int numElements);
template hkArray<hkHullPlane>::~hkArray();
template hkHullPlane* hkArray<hkHullPlane>::expandBy(int numElements);
