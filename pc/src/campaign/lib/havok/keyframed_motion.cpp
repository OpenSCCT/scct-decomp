// keyframed_motion.cpp -- hkKeyframedMotion: a body that moves with given velocities and that nothing else moves
//
// The names are invented.
#include "motion.h"

void hkKeyframedMotion::setInertiaLocal(const hkMatrix3& inertia) {}

void hkKeyframedMotion::setInverseInertiaLocal(const hkMatrix3& invInertia) {}

void hkKeyframedMotion::applyLinearImpulse(const hkVector4& impulse) {}

void hkKeyframedMotion::applyPointImpulse(const hkVector4& impulse, const hkVector4& point) {}

void hkKeyframedMotion::applyAngularImpulse(const hkVector4& impulse) {}

void hkKeyframedMotion::applyLinearForce(const hkVector4& force) {}

void hkKeyframedMotion::applyForce(const hkVector4& force, const hkVector4& point) {}

void hkKeyframedMotion::applyTorque(const hkVector4& torque) {}

int hkKeyframedMotion::getSizeOfSolverBody() const
{
    return sizeof(hkSolverBody);
}

void hkKeyframedMotion::applyGravity(const hkStepInfo& stepInfo, const hkVector4& gravity) {}

int hkKeyframedMotion::getType() const
{
    return TYPE_KEYFRAMED;
}

void hkKeyframedMotion::moveToTime(hkReal time, hkReal deltaTime) {}

// The mass has no end.
hkKeyframedMotion::hkKeyframedMotion(const hkVector4& position, const hkQuaternion& rotation)
    : hkMotion(position, rotation), m_savedMotion(0)
{
    m_inverseInertia = 0.0f;
    hkMotion::setInverseMass(0.0f);
    m_state.m_centerAfter(3) = 1.0f;
}

void hkKeyframedMotion::getInertiaLocal(hkMatrix3& inertia) const
{
    inertia.setZero();
}

void hkKeyframedMotion::getInertiaWorld(hkMatrix3& inertia) const
{
    inertia.setZero();
}

void hkKeyframedMotion::getInverseInertiaLocal(hkMatrix3& invInertia) const
{
    invInertia.setZero();
}

void hkKeyframedMotion::getInverseInertiaWorld(hkMatrix3& invInertia) const
{
    invInertia.setZero();
}

// Nothing that the solver finds can move the body.
hkSolverBody* hkKeyframedMotion::buildSolverBody(
    const hkStepInfo& stepInfo, const hkVector4& gravity, hkSolverBody* body)
{
    body->m_type = hkSolverBody::TYPE_MOTION;
    body->m_inverseInertia.setZero();
    body->m_centerOfMass = m_state.m_centerAfter;
    body->m_angularVelocity = m_angularVelocity;
    body->m_linearVelocity = m_linearVelocity;
    body->m_worldToInertia.setIdentity();
    body->m_isInertiaRound = true;
    return body + 1;
}

// Takes over the place of the other motion.
void hkKeyframedMotion::setSavedMotion(hkMotion* motion)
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

void hkKeyframedMotion::stepAlone(const hkStepInfo& stepInfo)
{
    integrate(stepInfo.m_deltaTime, m_linearVelocity, m_angularVelocity);
}

hkSolvedBody* hkKeyframedMotion::readSolvedBody(const hkStepInfo& stepInfo, hkReal invNumSteps, hkSolvedBody* body)
{
    integrate(stepInfo.m_deltaTime, m_linearVelocity, m_angularVelocity);
    return body + 1;
}

void hkKeyframedMotion::step(const hkStepInfo& stepInfo)
{
    integrate(stepInfo.m_deltaTime, m_linearVelocity, m_angularVelocity);
}
