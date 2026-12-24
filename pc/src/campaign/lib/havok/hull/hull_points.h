// hull_points.h -- the points and planes from which the hull of a point set is built
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_HULL_POINTS_H
#define CAMPAIGN_LIB_HAVOK_HULL_POINTS_H

#include "../aabb_phantom.h"
#include "../hk_array.h"
#include "../hk_math.h"

// The smallest number that changes 1 when it is added to it.
#define HK_REAL_EPSILON 1.192092896e-07f

// Points that lie a fixed distance apart, however the caller stores them.
struct hkStridedPoints {
    const hkReal* m_points;
    int m_numPoints;
    int m_stride; // bytes from one point to the next
};

// The smallest box round all points (0x5929f0).
void hkGetHullBox(const hkArray<hkVector4>& points, hkAabb& box);

hkBool hkIsHullPointBefore(const hkVector4& a, const hkVector4& b);
void hkScaleHullPoints(hkArray<hkVector4>& points, hkVector4& size, hkVector4& center);
void hkUnscaleHullPoints(hkArray<hkVector4>& points, const hkVector4& size,
                         const hkVector4& center);
void hkRemoveNearHullPoints(hkReal tolerance, hkArray<hkVector4>& points, int& numPoints);
void hkAddHullPlane(const hkVector4& normal, const hkVector4& b, const hkVector4& c,
                    const hkVector4& inside, hkArray<hkVector4>& planes);
void hkRemoveUnusedHullPoints(hkArray<hkVector4>& points);

#endif // CAMPAIGN_LIB_HAVOK_HULL_POINTS_H
