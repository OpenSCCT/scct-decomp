// keyframe_functions.cpp -- moves bodies along a path by way of their velocities
//
// All names are invented.
#include "keyframe_functions.h"

// Takes the velocities from the way to the next key. Holds for small turns only.
void hkKeyframe::setFromCloseKeys(const hkVector4& position, const hkQuaternion& rotation,
                                  const hkVector4& nextPosition, const hkQuaternion& nextRotation,
                                  hkReal invDeltaTime)
{
    m_position = position;
    m_linearVelocity.setSub(nextPosition, position);
    m_linearVelocity.setMul(invDeltaTime);
    m_rotation = rotation;
    hkQuaternion turn;
    turn.setMulInverse(nextRotation, rotation);
    hkReal scale = 2.0f * invDeltaTime;
    m_angularVelocity.setMul(scale, turn.m_vector);
    if (turn.m_vector.w < 0.0f) {
        m_angularVelocity.setNeg(m_angularVelocity);
    }
}

// Takes the velocities from the way to the next key.
void hkKeyframe::setFromKeys(const hkVector4& position, const hkQuaternion& rotation,
                             const hkVector4& nextPosition, const hkQuaternion& nextRotation,
                                 hkReal invDeltaTime)
{
    m_position = position;
    m_linearVelocity.setSub(nextPosition, position);
    m_linearVelocity.setMul(invDeltaTime);
    m_rotation = rotation;
    hkQuaternion turn;
    turn.setMulInverse(nextRotation, rotation);
    turn.renormalize();
    if (hkMath::fabs(turn.m_vector.w) > 0.9999999f) {
        m_angularVelocity.setZero();
    } else {
        turn.getAxis(m_angularVelocity);
        m_angularVelocity.setMul(turn.calcAngle() * invDeltaTime);
    }
}
