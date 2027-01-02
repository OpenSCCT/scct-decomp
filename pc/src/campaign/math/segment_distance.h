// segment_distance.h -- the distance from a place to a stretch of a line
#ifndef CAMPAIGN_MATH_SEGMENT_DISTANCE_H
#define CAMPAIGN_MATH_SEGMENT_DISTANCE_H

#include "core_math.h"

// Alpha receives how far along the way from A to B the nearest point lies, from 0 to 1. The name is invented.
FLOAT PointToSegmentDistance(const FVector &A, const FVector &B, const FVector &Point, FLOAT &Alpha);  // 0x3f9890

#endif // CAMPAIGN_MATH_SEGMENT_DISTANCE_H
