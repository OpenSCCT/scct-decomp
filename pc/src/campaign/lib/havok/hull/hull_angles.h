// hull_angles.h -- how far a plane turns round an edge until it meets the points of a hull
//
// The names in this file are invented. An angle is a number from 0 to 8: 2 for each quarter of a
// turn.
#ifndef CAMPAIGN_LIB_HAVOK_HULL_ANGLES_H
#define CAMPAIGN_LIB_HAVOK_HULL_ANGLES_H

#include "hull_merge.h"

// The angle of a point on the line itself: half of the largest number.
#define HK_HULL_NO_ANGLE 1.70141173e+38f

hkReal hkGetHullAngle(const hkHullTolerances& tolerances, const hkVector4& point,
                      const hkVector4& normal, const hkVector4& from, const hkVector4& to);
void hkSortEqualHullAngles(const hkHullTolerances& tolerances, const hkHullTopology& topology,
                           const hkVector4& plane, const hkHullEdge* edge, const hkVector4& from,
                           const hkVector4& to, hkArray<hkHullEdgeAngle>& angles);
void hkFindHullAngles(const hkHullTolerances& tolerances, const hkHullTopology& topology,
                      const hkVector4& plane, hkUint16 oppositeVertex, const hkHullEdge* start,
                      const hkVector4& from, const hkVector4& to,
                      hkArray<hkHullEdgeAngle>& angles);

#endif // CAMPAIGN_LIB_HAVOK_HULL_ANGLES_H
