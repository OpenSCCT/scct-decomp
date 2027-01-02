// welder_contact_checks.cpp -- which contacts the welder agents may leave out
//
// The names are invented.
#include "collision.h"

// The welder agent for any convex shape. VIEW: part of hkAnyWelderAgent, to be joined with convex_shape_welder_agent.h.
struct hkAnyWelderChecks {
    hkBool isIndependentPoint(const hkContactPoint& point, const hkContactPoint& other,
                              const hkCollisionSettings& settings) const;
};

// Whether a point tells more than another one: it lies deep, on another plane or behind that plane.
hkBool hkAnyWelderChecks::isIndependentPoint(const hkContactPoint& point, const hkContactPoint& other,
                                             const hkCollisionSettings& settings) const
{
    if (other.m_position(3) < -0.1f) {
        return true;
    }
    hkReal cosine = point.m_normal.dot3(other.m_normal);
    if (cosine < settings.m_maxWeldCosine) {
        hkVector4 offset;
        offset.setSub(other.m_position, point.m_position);
        if (offset.dot3(point.m_normal) <= settings.m_weldTolerance) {
            return false;
        }
    }
    return true;
}

// The same for a sphere, where the plane does not matter.
static hkBool hkIsIndependentSpherePoint(const hkContactPoint& point, const hkContactPoint& other, hkReal tolerance)
{
    if (other.m_position(3) < -0.1f) {
        return true;
    }
    hkVector4 offset;
    offset.setSub(other.m_position, point.m_position);
    if (offset.dot3(point.m_normal) <= tolerance) {
        return false;
    }
    return true;
}

#pragma inline_depth(0)
// Makes the compiler give out the function for spheres. This function is not part of the image.
bool hkKeepSphereCheck(const hkContactPoint* points, hkReal tolerance)
{
    return hkIsIndependentSpherePoint(points[0], points[1], tolerance);
}
#pragma inline_depth()
