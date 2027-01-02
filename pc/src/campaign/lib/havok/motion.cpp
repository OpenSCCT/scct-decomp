// motion.cpp -- hkMotion: what all kinds of motion share
//
// The names are invented.
#include "motion.h"

void hkMotion::setMass(hkReal mass)
{
    hkReal invMass;
    if (mass == 0.0f) {
        invMass = 0.0f;
    } else {
        invMass = 1.0f / mass;
    }
    setInverseMass(invMass);
}

void hkMotion::setInverseMass(hkReal invMass)
{
    m_centerOfMassLocal(3) = invMass;
}

void hkMotion::setCenterOfMassLocal(const hkVector4& center)
{
    m_state.m_centerBefore(3) += 1000000.0f;
    hkReal invMass = m_centerOfMassLocal(3);
    m_centerOfMassLocal = center;
    m_centerOfMassLocal(3) = invMass;
    hkReal time = m_state.m_centerAfter(3);
    m_state.m_centerAfter.setTransformedPoint(m_state.m_transform, m_centerOfMassLocal);
    m_state.m_centerAfter(3) = time;
}

void hkMotion::setPosition(const hkVector4& position)
{
    m_state.m_transform.m_translation = position;
    m_state.m_centerAfter.setTransformedPoint(m_state.m_transform, m_centerOfMassLocal);
    m_state.m_centerBefore = m_state.m_centerAfter;
    m_state.m_centerBefore(3) += 1000000.0f;
    m_state.m_centerAfter(3) = 0.0f;
}

void hkMotion::setRotation(const hkQuaternion& rotation)
{
    setPositionAndRotationInline(m_state.m_transform.m_translation, rotation);
}

void hkMotion::setPositionAndRotation(const hkVector4& position, const hkQuaternion& rotation)
{
    setPositionAndRotationInline(position, rotation);
}

void hkMotion::setLinearVelocity(const hkVector4& velocity)
{
    m_linearVelocity = velocity;
}

void hkMotion::setAngularVelocity(const hkVector4& velocity)
{
    m_angularVelocity = velocity;
}

void hkMotion::applyLinearImpulse(const hkVector4& impulse)
{
    m_linearVelocity.addMul(m_centerOfMassLocal(3), impulse);
}

void hkMotion::copyTo(hkMotion& motion) const
{
    motion.m_rotation = m_rotation;
    motion.m_linearVelocity = m_linearVelocity;
    motion.m_angularVelocity = m_angularVelocity;
    motion.m_state.m_centerBefore = m_state.m_centerBefore;
    motion.m_state.m_centerAfter = m_state.m_centerAfter;
    motion.m_state.m_transform = m_state.m_transform;
}

void hkMotion::setTransform(const hkTransform& transform)
{
    m_state.m_centerBefore(3) += 1000000.0f;
    m_state.m_transform = transform;
    m_rotation.setFromRotation(transform.m_rotation);
    m_state.m_centerAfter.setTransformedPoint(m_state.m_transform, m_centerOfMassLocal);
    m_state.m_centerAfter(3) = 0.0f;
}

// The velocity of a point that moves with the body.
void hkMotion::getPointVelocity(const hkVector4& point, hkVector4& velocity) const
{
    hkVector4 arm;
    arm.setSub(point, m_state.m_centerAfter);
    velocity.setCross(m_angularVelocity, arm);
    velocity.add(m_linearVelocity);
}
