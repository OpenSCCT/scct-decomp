// ray_records.cpp -- functions of the records for rays and bodies that the image has on their own
//
// The names are invented.
#include "mopp_machines.h"

// VIEW: a constructor of hkMoppRay, to be joined with mopp_machines.h.
struct hkRayEnds {
    hkRayEnds(const hkVector4& from, const hkVector4& to);

    hkVector4 m_from;
    hkVector4 m_to;
};

// Notes where a ray starts and ends.
hkRayEnds::hkRayEnds(const hkVector4& from, const hkVector4& to) : m_from(from), m_to(to)
{
}

// The assignment of a ray.
typedef hkShapeRayCastInput& (hkShapeRayCastInput::*hkRayAssign)(const hkShapeRayCastInput&);

// Makes the compiler give out the assignment. This function is not part of the image.
hkRayAssign hkKeepRayAssignment()
{
    return &hkShapeRayCastInput::operator=;
}

#pragma inline_depth(0)
// Makes the compiler give out the constructor of hkCollisionBody. This function is not part of the image.
void hkKeepBodyStart(const hkCollisionBody* parent, const hkMotionState* motion)
{
    hkCollisionBody body(parent, motion);
    body.m_shape = 0;
}
#pragma inline_depth()
