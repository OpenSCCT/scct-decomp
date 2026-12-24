// triangle_distance.cpp -- the point of a triangle that is nearest to a point. The names are invented.
#include "triangle_distance.h"
#include "segment_distance.h"

// Prepares hkClosestPointOnTriangle.
void hkSetTriangleDistanceCache(const hkVector4* corners, hkTriangleDistanceCache& cache)
{
    hkVector4 edgeA;
    edgeA.setSub(corners[0], corners[1]);
    hkVector4 edgeC;
    edgeC.setSub(corners[2], corners[1]);
    hkReal squaredA = edgeA.lengthSquared3();
    hkReal squaredC = edgeC.lengthSquared3();
    hkReal product = edgeC.dot3(edgeA);
    hkReal inverse = 1.0f / (squaredA * squaredC - product * product);
    cache.m_edgeSquaredA = inverse * squaredA;
    cache.m_edgeSquaredC = inverse * squaredC;
    cache.m_edgeProduct = inverse * product;
    hkVector4 normal;
    normal.setCross(edgeA, edgeC);
    cache.m_inverseNormalLength = 1.0f / normal.length3();
}

// Measures the edges and the normal of a triangle.
void hkSetTriangleEdgeCache(const hkVector4* corners, hkTriangleEdgeCache& cache)
{
    hkVector4 edgeA;
    edgeA.setSub(corners[2], corners[1]);
    hkVector4 edgeB;
    edgeB.setSub(corners[0], corners[2]);
    hkVector4 edgeC;
    edgeC.setSub(corners[1], corners[0]);
    cache.m_inverseEdgeLength[0] = edgeA.inverseLength3();
    cache.m_inverseEdgeLength[1] = edgeB.inverseLength3();
    cache.m_inverseEdgeLength[2] = edgeC.inverseLength3();
    hkVector4 normal;
    normal.setCross(edgeA, edgeB);
    hkReal length = normal.length3();
    cache.m_normalLength = length;
    cache.m_inverseNormalLength = 1.0f / length;
}

// What is nearest to a point, by the signs of its three weights (8 for corner 0, 4 for corner 1, 2 for corner 2): a
// corner, or 8 less than the number of the corner opposite to an edge.
static const signed char hkTriangleRegions[16] = { -1, -1, 2, -1, 1, -1, -8, -1, 0, -1, -7, -1, -6, -1, -1, -1 };

// The corner before corner i is entry i, the corner after it is entry i + 2.
static const signed char hkTriangleNeighbours[5] = { 2, 0, 1, 2, 0 };

// The direction from the nearest point of a triangle to a point, and the distance.
int hkClosestPointOnTriangle(const hkVector4& point, const hkVector4* corners, const hkTriangleDistanceCache& cache,
                             hkTrianglePoint& closest)
{
    hkVector4 toCorner;
    toCorner.setSub(corners[1], point);
    hkVector4 edgeA;
    edgeA.setSub(corners[0], corners[1]);
    hkReal dotA = edgeA.dot3(toCorner);
    hkVector4 edgeC;
    edgeC.setSub(corners[2], corners[1]);
    hkReal dotC = edgeC.dot3(toCorner);
    hkReal weightA = dotC * cache.m_edgeProduct - dotA * cache.m_edgeSquaredC;
    hkReal weightC = dotA * cache.m_edgeProduct - dotC * cache.m_edgeSquaredA;
    hkVector4 weights;
    weights.x = weightA + 0.001f;
    weights.y = 1.001f - weightA - weightC;
    weights.z = weightC + 0.001f;
    weights.w = 0.001f;
    int inside = hkZeroVector.getLessMask(weights) & 0xe;
    if (inside == 0xe) {
        closest.m_normal.setCross(edgeA, edgeC);
        closest.m_normal.setMul(cache.m_inverseNormalLength);
        hkReal distance = closest.m_normal.dot3(toCorner);
        closest.m_distance = distance;
        if (distance > 0.0f) {
            closest.m_normal.setNeg(closest.m_normal);
        } else {
            closest.m_distance = -distance;
        }
        return 0;
    }
    int region = hkTriangleRegions[inside];
    if (region < 0) {
        region += 8;
        hkVector4 nearest;
        hkClosestPointOnSegment(point, corners[hkTriangleNeighbours[region + 2]], corners[hkTriangleNeighbours[region]],
                                nearest);
        closest.m_normal.setSub(point, nearest);
        closest.m_distance = closest.m_normal.normalizeWithLength3();
        return 1;
    }
    hkVector4 nearestNext;
    hkClosestPointOnSegment(point, corners[region], corners[hkTriangleNeighbours[region + 2]], nearestNext);
    hkVector4 nearestLast;
    hkClosestPointOnSegment(point, corners[hkTriangleNeighbours[region]], corners[region], nearestLast);
    hkVector4 toNext;
    toNext.setSub(point, nearestNext);
    hkVector4 toLast;
    toLast.setSub(point, nearestLast);
    hkReal squaredNext = toNext.lengthSquared3();
    hkReal squaredLast = toLast.lengthSquared3();
    if (squaredNext < squaredLast) {
        hkReal inverse = 1.0f / (hkReal)sqrt(squaredNext);
        closest.m_distance = inverse * squaredNext;
        closest.m_normal.setMul(inverse, toNext);
    } else {
        hkReal inverse = 1.0f / (hkReal)sqrt(squaredLast);
        closest.m_distance = inverse * squaredLast;
        closest.m_normal.setMul(inverse, toLast);
    }
    return 1;
}
