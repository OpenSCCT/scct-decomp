// fixed_motion.cpp -- hkFixedMotion: a body that never moves
//
// The names are invented.
#include "motion.h"

void hkFixedMotion::setInertiaLocal(const hkMatrix3& inertia) {}

void hkFixedMotion::setInverseInertiaLocal(const hkMatrix3& invInertia) {}

void hkFixedMotion::applyPointImpulse(const hkVector4& impulse, const hkVector4& point) {}

void hkFixedMotion::applyAngularImpulse(const hkVector4& impulse) {}

void hkFixedMotion::applyLinearForce(const hkVector4& force) {}

void hkFixedMotion::applyForce(const hkVector4& force, const hkVector4& point) {}

void hkFixedMotion::applyTorque(const hkVector4& torque) {}

hkSolvedBody* hkFixedMotion::readSolvedBody(const hkStepInfo& stepInfo, hkReal invNumSteps, hkSolvedBody* body)
{
    return body + 1;
}

int hkFixedMotion::getSizeOfSolverBody() const
{
    return sizeof(hkSolverBody);
}

void hkFixedMotion::applyGravity(const hkStepInfo& stepInfo, const hkVector4& gravity) {}

void hkFixedMotion::step(const hkStepInfo& stepInfo) {}

int hkFixedMotion::getType() const
{
    return TYPE_FIXED;
}

void hkFixedMotion::moveToTime(hkReal time, hkReal deltaTime) {}

void hkSolverBody::setFixedBody()
{
    setFixed();
}

hkFixedMotion::hkFixedMotion(const hkVector4& position, const hkQuaternion& rotation)
    : hkKeyframedMotion(position, rotation)
{
    m_inverseInertia = 0.0f;
    hkMotion::setInverseMass(0.0f);
    m_state.m_centerAfter(3) = 1.0f;
}

void hkFixedMotion::getInertiaLocal(hkMatrix3& inertia) const
{
    inertia.setZero();
}

void hkFixedMotion::getInertiaWorld(hkMatrix3& inertia) const
{
    inertia.setZero();
}

void hkFixedMotion::getInverseInertiaLocal(hkMatrix3& invInertia) const
{
    invInertia.setZero();
}

void hkFixedMotion::getInverseInertiaWorld(hkMatrix3& invInertia) const
{
    invInertia.setZero();
}

hkSolverBody* hkFixedMotion::buildSolverBody(const hkStepInfo& stepInfo, const hkVector4& gravity, hkSolverBody* body)
{
    body->setFixed();
    return body + 1;
}

// Takes over the place of the other motion.
void hkFixedMotion::setSavedMotion(hkMotion* motion)
{
    m_savedMotion = motion;
    if (motion) {
        m_objectRadius = motion->m_objectRadius;
        m_centerOfMassLocal = motion->m_centerOfMassLocal;
        m_centerOfMassLocal(3) = 0.0f;
        m_state.m_centerAfter = motion->m_state.m_centerAfter;
        m_state.m_centerBefore = motion->m_state.m_centerBefore;
    }
}

// The copy has no velocities.
void hkFixedMotion::copyTo(hkMotion& motion) const
{
    motion.m_rotation = m_rotation;
    motion.m_linearVelocity.setZero();
    motion.m_angularVelocity.setZero();
    motion.m_state.m_centerBefore = m_state.m_centerBefore;
    motion.m_state.m_centerAfter = m_state.m_centerAfter;
    motion.m_state.m_transform = m_state.m_transform;
}
