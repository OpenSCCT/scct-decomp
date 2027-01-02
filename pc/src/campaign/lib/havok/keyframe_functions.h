// keyframe_functions.h -- moves bodies along a path by way of their velocities
//
// All names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_KEYFRAME_FUNCTIONS_H
#define CAMPAIGN_LIB_HAVOK_KEYFRAME_FUNCTIONS_H

#include "hk_math.h"
#include "rigid_body.h"

// Where a body should be and how it should move there.
struct hkKeyframe {
    // Takes the velocities from the way to the next key.
    void setFromKeys(const hkVector4& position, const hkQuaternion& rotation,
        const hkVector4& nextPosition,
                     const hkQuaternion& nextRotation, hkReal invDeltaTime); // 0x5764c0
    // The same with an angular velocity that holds for small turns only.
    void setFromCloseKeys(const hkVector4& position, const hkQuaternion& rotation,
        const hkVector4& nextPosition,
                          const hkQuaternion& nextRotation, hkReal invDeltaTime); // 0x5763c0

    hkVector4 m_position;
    hkQuaternion m_rotation;
    hkVector4 m_linearVelocity;
    hkVector4 m_angularVelocity;
};

// How hard a body is pulled to its keyframe.
struct hkKeyframePull {
    hkVector4 m_positionFactor;
    hkVector4 m_rotationFactor;
    hkVector4 m_linearVelocityFactor;
    hkVector4 m_angularVelocityFactor;
    hkReal m_maxLinearAcceleration;
    hkReal m_maxAngularAcceleration;
    hkReal m_maxDistance; // Farther away the body is put onto its keyframe.
};

// Gives a body the velocities with which it reaches a place in one step.
void hkMoveToKeyframe(const hkVector4& nextPosition, const hkQuaternion& nextRotation,
    hkReal invDeltaTime,
                      hkRigidBody* body); // 0x576a40
// Changes the velocities of a body towards those of its keyframe.
void hkPullToKeyframe(const hkKeyframe& keyframe, const hkKeyframePull& pull, hkReal deltaTime,
                      hkRigidBody* body); // 0x5765d0

#endif // CAMPAIGN_LIB_HAVOK_KEYFRAME_FUNCTIONS_H
