// joint_checks.h -- tests of the axes of a joint
//
// The names are invented; retail has the function inside most of its callers.
#ifndef CAMPAIGN_LIB_HAVOK_CONSTRAINTS_JOINT_CHECKS_H
#define CAMPAIGN_LIB_HAVOK_CONSTRAINTS_JOINT_CHECKS_H

#include "../hk_math.h"

// How far a length may be from 1 and a cosine from 0.
#define AXIS_TOLERANCE 1e-5f

// Whether two numbers differ by less than the tolerance.
inline hkBool isNear(hkReal a, hkReal b, hkReal tolerance)
{
    return hkMath::fabs(a - b) < tolerance;
}

// The square of a length, which retail never calls.
static __forceinline hkReal getLengthSquared(const hkVector4& vector)
{
    return vector.x * vector.x + vector.y * vector.y + vector.z * vector.z;
}

#endif // CAMPAIGN_LIB_HAVOK_CONSTRAINTS_JOINT_CHECKS_H
