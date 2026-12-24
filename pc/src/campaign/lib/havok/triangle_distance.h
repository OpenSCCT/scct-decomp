// triangle_distance.h -- the point of a triangle that is nearest to a point
//
// All names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_TRIANGLE_DISTANCE_H
#define CAMPAIGN_LIB_HAVOK_TRIANGLE_DISTANCE_H

#include "hk_math.h"

// What hkClosestPointOnTriangle needs to know about the triangle; it stays the same when the triangle moves.
class hkTriangleDistanceCache {
public:
    // The products of the edges B-A and B-C, divided by the squared area.
    hkReal m_edgeSquaredA;
    hkReal m_edgeSquaredC;
    hkReal m_edgeProduct;
    // One divided by the length of the cross product of the edges.
    hkReal m_inverseNormalLength;
};

// The direction from the nearest point of the triangle to the point, and the distance.
class hkTrianglePoint {
public:
    hkVector4 m_normal;
    hkReal m_distance;
};

void hkSetTriangleDistanceCache(const hkVector4* corners, hkTriangleDistanceCache& cache);

// Returns 0 when the nearest point lies inside the triangle, 1 when it lies on an edge or a corner.
int hkClosestPointOnTriangle(const hkVector4& point, const hkVector4* corners, const hkTriangleDistanceCache& cache,
                             hkTrianglePoint& closest);

#endif // CAMPAIGN_LIB_HAVOK_TRIANGLE_DISTANCE_H
