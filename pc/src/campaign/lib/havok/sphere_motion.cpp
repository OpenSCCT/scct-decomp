// sphere_motion.cpp -- hkSphereMotion: a free body whose inertia is the same about every axis
//
// The names are invented.
#include "motion.h"

int hkSphereMotion::getSizeOfSolverBody() const
{
    return sizeof(hkSolverBody);
}

int hkSphereMotion::getType() const
{
    return TYPE_SPHERE;
}

void hkSphereMotion::getInertiaLocal(hkMatrix3& inertia) const
{
    hkReal value = 1.0f / m_inverseInertia;
    inertia.setDiagonal(value, value, value);
}

void hkSphereMotion::getInertiaWorld(hkMatrix3& inertia) const
{
    hkReal value = 1.0f / m_inverseInertia;
    inertia.setDiagonal(value, value, value);
}

// The largest number on the diagonal counts.
void hkSphereMotion::setInertiaLocal(const hkMatrix3& inertia)
{
    hkReal value = hkMax(hkMax(inertia(0, 0), inertia(1, 1)), inertia(2, 2));
    if (value > 0.0f) {
        m_inverseInertia = 1.0f / value;
    } else {
        m_inverseInertia = 0.0f;
    }
}

void hkSphereMotion::setInverseInertiaLocal(const hkMatrix3& invInertia)
{
    m_inverseInertia = hkMin(hkMin(invInertia(0, 0), invInertia(1, 1)), invInertia(2, 2));
}

void hkSphereMotion::getInverseInertiaLocal(hkMatrix3& invInertia) const
{
    invInertia.setDiagonal(m_inverseInertia, m_inverseInertia, m_inverseInertia);
}

void hkSphereMotion::getInverseInertiaWorld(hkMatrix3& invInertia) const
{
    invInertia.setDiagonal(m_inverseInertia, m_inverseInertia, m_inverseInertia);
}

void hkSphereMotion::applyAngularImpulse(const hkVector4& impulse)
{
    m_angularVelocity.addMul(m_inverseInertia, impulse);
}

void hkSphereMotion::applyLinearForce(const hkVector4& force)
{
    m_force.add(force);
}

void hkSphereMotion::applyTorque(const hkVector4& torque)
{
    m_torque.add(torque);
    m_torque(3) = 1.0f;
}

void hkSphereMotion::applyGravityAlone(const hkStepInfo& stepInfo, const hkVector4& gravity)
{
    applyGravityInline(stepInfo, gravity);
}

void hkSphereMotion::applyGravity(const hkStepInfo& stepInfo, const hkVector4& gravity)
{
    applyGravityInline(stepInfo, gravity);
}

hkSolverBody* hkSphereMotion::buildSolverBody(const hkStepInfo& stepInfo, const hkVector4& gravity, hkSolverBody* body)
{
    applyGravityInline(stepInfo, gravity);
    body->m_type = hkSolverBody::TYPE_MOTION;
    hkReal inverseInertia = m_inverseInertia;
    body->m_inverseInertia.set(inverseInertia, inverseInertia, inverseInertia, inverseInertia);
    body->m_inverseInertia(3) = m_centerOfMassLocal(3);
    body->m_centerOfMass = m_state.m_centerAfter;
    body->m_angularVelocity = m_angularVelocity;
    body->m_linearVelocity = m_linearVelocity;
    body->m_worldToInertia.setIdentity();
    body->m_isInertiaRound = true;
    return body + 1;
}

void hkSphereMotion::applyPointImpulse(const hkVector4& impulse, const hkVector4& point)
{
    m_linearVelocity.addMul(m_centerOfMassLocal(3), impulse);
    hkVector4 arm;
    arm.setSub(point, m_state.m_centerAfter);
    hkVector4 turn;
    turn.setCross(arm, impulse);
    m_angularVelocity.addMul(m_inverseInertia, turn);
}

void hkSphereMotion::applyForce(const hkVector4& force, const hkVector4& point)
{
    m_force.add(force);
    hkVector4 arm;
    arm.setSub(point, m_state.m_centerAfter);
    hkVector4 torque;
    torque.setCross(arm, force);
    m_torque.add(torque);
    m_torque(3) = 1.0f;
}

// The body moves with the mean of the velocities and keeps the last ones.
hkSolvedBody* hkSphereMotion::readSolvedBody(const hkStepInfo& stepInfo, hkReal invNumSteps, hkSolvedBody* body)
{
    m_linearVelocity.setMul(invNumSteps, body->m_linearVelocitySum);
    m_angularVelocity.setMul(invNumSteps, body->m_angularVelocitySum);
    keepVelocities();
    integrateInline(stepInfo);
    m_linearVelocity = body->m_linearVelocity;
    m_angularVelocity = body->m_angularVelocity;
    m_linearVelocity(3) = 0.0f;
    m_angularVelocity(3) = 0.0f;
    return body + 1;
}

void hkSphereMotion::moveBy(hkReal time)
{
    integrate(time, m_stepLinearVelocity, m_stepAngularVelocity);
}
