// bounding_sphere.h -- the smallest sphere round a set of points
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_BOUNDING_SPHERE_H
#define CAMPAIGN_LIB_HAVOK_BOUNDING_SPHERE_H

#include "hull_points.h"

// A center and a radius in its fourth number.
struct hkSphere {
    hkSphere() {}
    hkSphere(const hkVector4& center, hkReal radius) : m_center(center) { m_center(3) = radius; }

    hkReal getRadius() const { return m_center(3); }

    hkVector4 m_center;
};

hkSphere hkGetSphereOfPoints(hkVector4* points, int numPoints, unsigned int numFixed,
                             hkReal tolerance); // 0x590a80
hkSphere hkGetBoundingSphere(const hkStridedPoints& points, hkReal tolerance);

#endif // CAMPAIGN_LIB_HAVOK_BOUNDING_SPHERE_H
