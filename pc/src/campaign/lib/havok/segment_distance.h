// segment_distance.h -- the nearest points of points and line segments
#ifndef CAMPAIGN_LIB_HAVOK_SEGMENT_DISTANCE_H
#define CAMPAIGN_LIB_HAVOK_SEGMENT_DISTANCE_H

#include "hk_math.h"

// Which end of a segment a nearest point is. The names are invented.
enum hkSegmentEnd {
    HK_SEGMENT_INSIDE = 0,
    HK_SEGMENT_END = 4,
    HK_SEGMENT_START = 8
};

// 0x5425a0: the point of a segment that is nearest to a point. The name is invented.
int hkClosestPointOnSegment(const hkVector4& point, const hkVector4& start, const hkVector4& end, hkVector4& closest);

// The nearest points of two segments. The names are invented.
class hkSegmentDistance {
public:
    hkVector4 m_pointA;
    hkVector4 m_difference; // from the point of the second segment to the one of the first
    hkReal m_distanceSquared;
};

// 0x5422b0: the nearest points of two segments, each given by its start and the way to its end. The name is invented.
int hkClosestPointsOfSegments(const hkVector4& startA, const hkVector4& directionA, const hkVector4& startB,
                              const hkVector4& directionB, hkSegmentDistance& result);

// Some direction at a right angle to another one. The name is invented.
__forceinline void hkSetPerpendicular(hkVector4& result, const hkVector4& direction)
{
    int smallest = 0;
    int second = 1;
    int third = 2;
    hkReal smallestSize = (hkReal)fabs(direction.x);
    hkReal sizeY = (hkReal)fabs(direction.y);
    hkReal sizeZ = (hkReal)fabs(direction.z);
    if (sizeY < smallestSize) {
        second = 0;
        smallestSize = sizeY;
        smallest = 1;
    }
    if (sizeZ < smallestSize) {
        third = smallest;
        smallest = 2;
    }
    result(smallest) = 0.0f;
    hkReal value = direction(second);
    result(second) = direction(third);
    result(third) = -value;
}

#endif // CAMPAIGN_LIB_HAVOK_SEGMENT_DISTANCE_H
