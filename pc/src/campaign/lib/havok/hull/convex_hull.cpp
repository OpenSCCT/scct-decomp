// convex_hull.cpp -- the convex hull of a point set
#include "convex_hull.h"
#include "quick_sort.h"

// hkBuildHull: the hull of points that lie a fixed distance apart. The name is invented.
void hkBuildHull(const hkStridedPoints& points, hkHullTopology& topology,
                 hkArray<hkVector4>& hullPoints)
{
    if (points.m_stride == sizeof(hkVector4) && ((unsigned int)points.m_points & 15) == 0) {
        hkBuildHull((const hkVector4*)points.m_points, points.m_numPoints, topology, hullPoints);
        return;
    }
    hkArray<hkVector4> copies;
    int stride = points.m_stride / (int)sizeof(hkReal);
    for (int i = 0; i < points.m_numPoints; ++i) {
        hkVector4& copy = *copies.expandBy(1);
        copy(0) = points.m_points[i * stride];
        copy(1) = points.m_points[i * stride + 1];
        copy(2) = points.m_points[i * stride + 2];
    }
    hkBuildHull(copies.begin(), points.m_numPoints, topology, hullPoints);
}

// hkBuildHull: the hull and its planes. The name is invented.
void hkBuildHull(const hkStridedPoints& points, hkHullGeometry& geometry,
                 hkArray<hkVector4>& planes)
{
    hkHullTopology topology;
    hkBuildHull(points, topology, geometry.m_points);
    hkGetHullTriangles(topology, geometry);
    hkHullTolerances tolerances;
    hkGetHullPlanes(tolerances, topology, geometry.m_points, planes);
}

// hkBuildHullRange: builds the hulls of both halves and merges them. The name is invented.
void hkBuildHullRange(const hkHullTolerances& tolerances, hkArray<hkVector4>& points, int first,
                      int last, hkHullTopology& topology)
{
    int numPoints = 0;
    int i = first;
    int end = last + 1;
    for (; i < end; ++i) {
        numPoints += points[i](3) == 0.0f;
    }
    if (numPoints > 3) {
        int middle = (first + last) / 2;
        hkHullTopology left;
        left.m_points = points.begin();
        hkHullTopology right;
        right.m_points = points.begin();
        hkBool isChanged = true;
        while (isChanged) {
            while (isChanged) {
                left.m_edges.clear();
                hkBuildHullRange(tolerances, points, first, middle, left);
                hkSimplifyHull(left, first, middle, tolerances, isChanged);
            }
            isChanged = true;
            while (isChanged) {
                right.m_edges.clear();
                hkBuildHullRange(tolerances, points, middle + 1, last, right);
                hkSimplifyHull(right, middle + 1, last, tolerances, isChanged);
            }
            hkBool isLeftChanged = true;
            hkSimplifyHull(left, first, last, tolerances, isLeftChanged);
            hkBool isRightChanged = true;
            hkSimplifyHull(right, first, last, tolerances, isRightChanged);
            isChanged = isLeftChanged || isRightChanged;
        }
        if (left.m_edges.getSize() == 0) {
            for (i = 0; i < right.m_edges.getSize(); ++i) {
                topology.m_edges.pushBack(right.m_edges[i]);
            }
        } else if (right.m_edges.getSize() == 0) {
            for (i = 0; i < left.m_edges.getSize(); ++i) {
                topology.m_edges.pushBack(left.m_edges[i]);
            }
        } else {
            hkMergeHulls(tolerances, left, right, topology);
        }
        if (topology.m_edges.getSize() == 0) {
            topology.m_edges = left.m_edges;
        }
    } else {
        topology.m_points = points.begin();
        hkInlineArray<int, 3> found;
        for (i = first; i < end; ++i) {
            if (points[i](3) == 0.0f) {
                found.pushBack(i);
            }
        }
        switch (numPoints) {
        case 0:
            break;
        case 1:
            topology.initPoint(found[0]);
            break;
        case 2:
            topology.initEdge(found[0], found[1]);
            break;
        default:
            topology.initTriangle(found[0], found[1], found[2]);
            break;
        }
    }
}

// hkBuildHull: sorts the points, builds the hull and simplifies it until nothing changes twice in a
// row. The name is invented.
void hkBuildHull(const hkHullTolerances& tolerances, const hkVector4* points, int numPoints,
                 hkHullTopology& topology,
                 hkArray<hkVector4>& hullPoints)
{
    hullPoints.clear();
    for (int i = 0; i < numPoints; ++i) {
        hullPoints.pushBack(points[i]);
    }
    hkQuickSort(hullPoints.begin(), hullPoints.getSize(), hkIsHullPointBefore);
    hkVector4 size;
    hkVector4 center;
    hkScaleHullPoints(hullPoints, size, center);
    {
        int numLeft;
        hkRemoveNearHullPoints(tolerances.m_nearPoint, hullPoints, numLeft);
    }
    hkBool isChanged = true;
    hkBool wasUnchanged = false;
    while (!wasUnchanged || isChanged) {
        wasUnchanged = !isChanged;
        for (int j = 0; j < hullPoints.getSize(); ++j) {
            hullPoints[j](3) = 0.0f;
        }
        topology.m_edges.clear();
        hkBuildHullRange(tolerances, hullPoints, 0, hullPoints.getSize() - 1, topology);
        hkDropUnusedHullPoints(topology, hullPoints);
        hkRemoveUnusedHullPoints(hullPoints);
        hkSimplifyHull(topology, 0, hullPoints.getSize() - 1, tolerances, isChanged);
        hkRemoveUnusedHullPoints(hullPoints);
    }
    hkUnscaleHullPoints(hullPoints, size, center);
}

// hkBuildHull: tries four sets of tolerances until the hull passes its test. The name is invented.
void hkBuildHull(const hkVector4* points, int numPoints, hkHullTopology& topology,
                 hkArray<hkVector4>& hullPoints)
{
    hkHullTolerances tolerances;
    tolerances.isCareful = false;
    tolerances.unk_08 = 4e-06f;
    hkBuildHull(tolerances, points, numPoints, topology, hullPoints);
    hkBool isOk = hkCheckHull(tolerances, points, numPoints, topology, hullPoints);
    if (!isOk) {
        tolerances.isCareful = true;
        hkBuildHull(tolerances, points, numPoints, topology, hullPoints);
        isOk = hkCheckHull(tolerances, points, numPoints, topology, hullPoints);
        if (!isOk) {
            tolerances.unk_08 = 2e-07f;
            hkBuildHull(tolerances, points, numPoints, topology, hullPoints);
            isOk = hkCheckHull(tolerances, points, numPoints, topology, hullPoints);
            if (!isOk) {
                tolerances.unk_30 = 1e-06f;
                hkBuildHull(tolerances, points, numPoints, topology, hullPoints);
                isOk = hkCheckHull(tolerances, points, numPoints, topology, hullPoints);
            }
        }
    }
}
