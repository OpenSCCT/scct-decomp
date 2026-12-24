// segment_distance.cpp -- the nearest points of points and line segments
#include "segment_distance.h"

// The nearest points of two segments, each given by its start and the way to its end. The name is invented.
int hkClosestPointsOfSegments(const hkVector4& startA, const hkVector4& directionA, const hkVector4& startB,
                              const hkVector4& directionB, hkSegmentDistance& result)
{
    hkVector4 startDifference;
    startDifference.setSub(startB, startA);
    hkReal dotAB = directionA.dot3(directionB);
    hkReal dotA = startDifference.dot3(directionA);
    hkReal dotB = startDifference.dot3(directionB);
    hkReal lengthSquaredA = directionA.lengthSquared3();
    hkReal lengthSquaredB = directionB.lengthSquared3();
    hkReal t;
    hkReal u;
    int ends;
    hkReal product = lengthSquaredA * lengthSquaredB;
    hkReal dotSquared = dotAB * dotAB;
    hkReal determinant = (hkReal)fabs(product - dotSquared);
    hkReal numerator = lengthSquaredB * dotA - dotB * dotAB;
    if (numerator * determinant >= determinant * determinant) {
        t = 1.0f;
        ends = 1;
    } else if (numerator <= 0.0f) {
        t = 0.0f;
        ends = 2;
    } else if ((dotSquared + product) * 9.5367432e-7f < determinant) {
        t = numerator / determinant;
        ends = 0;
    } else {
        t = 1.0f;
        ends = 1;
    }
    u = t * dotAB - dotB;
    if (u >= lengthSquaredB || u <= 0.0f) {
        if (u >= lengthSquaredB) {
            u = 1.0f;
            ends = 4;
        } else {
            u = 0.0f;
            ends = 8;
        }
        t = u * dotAB + dotA;
        if (t <= 0.0f) {
            ends |= 2;
            t = 0.0f;
        } else if (t >= lengthSquaredA) {
            ends |= 1;
            t = 1.0f;
        } else {
            t /= lengthSquaredA;
        }
    } else {
        u /= lengthSquaredB;
    }
    result.m_pointA.setAddMul(startA, directionA, t);
    hkVector4 pointB;
    pointB.setAddMul(startB, directionB, u);
    result.m_difference.setSub(result.m_pointA, pointB);
    result.m_distanceSquared = result.m_difference.lengthSquared3();
    return ends;
}

// The point of a segment that is nearest to a point. The name is invented.
int hkClosestPointOnSegment(const hkVector4& point, const hkVector4& start, const hkVector4& end, hkVector4& closest)
{
    hkVector4 toStart;
    toStart.setSub(start, point);
    hkVector4 direction;
    direction.setSub(end, start);
    hkReal lengthSquared = direction.lengthSquared3();
    hkReal projection = -direction.dot3(toStart);
    if (projection <= 0.0f) {
        closest = start;
        return HK_SEGMENT_START;
    }
    if (projection >= lengthSquared) {
        closest.setAdd(direction, start);
        return HK_SEGMENT_END;
    }
    closest.setAddMul(start, direction, projection / lengthSquared);
    return HK_SEGMENT_INSIDE;
}
