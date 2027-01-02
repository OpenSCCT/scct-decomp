// box_motion.cpp -- hkBoxMotion: a free body with an inertia of its own about each of three axes
//
// The names are invented.
#include "motion.h"

void hkBoxMotion::setMass(hkReal mass)
{
    setInverseMass(1.0f / mass);
}

int hkBoxMotion::getSizeOfSolverBody() const
{
    return sizeof(hkSolverBody);
}

int hkBoxMotion::getType() const
{
    return TYPE_BOX;
}

hkBoxMotion::hkBoxMotion(const hkVector4& position, const hkQuaternion& rotation) : hkMotion(position, rotation)
{
    m_inverseInertiaDiagonal.set(1.0f, 1.0f, 1.0f, 1.0f);
    m_force.setZero();
    m_torque.setZero();
    m_stepLinearVelocity.setZero();
    m_stepAngularVelocity.setZero();
    m_inverseInertia = -1.0f;
}

void hkBoxMotion::getInertiaLocal(hkMatrix3& inertia) const
{
    hkReal x = 1.0f / m_inverseInertiaDiagonal(0);
    hkReal y = 1.0f / m_inverseInertiaDiagonal(1);
    hkReal z = 1.0f / m_inverseInertiaDiagonal(2);
    inertia.setDiagonal(x, y, z);
}

void hkBoxMotion::setInertiaLocal(const hkMatrix3& inertia)
{
    hkReal x = 1.0f / inertia(0, 0);
    hkReal y = 1.0f / inertia(1, 1);
    hkReal z = 1.0f / inertia(2, 2);
    m_inverseInertiaDiagonal.set(x, y, z, m_inverseInertiaDiagonal(3));
}

void hkBoxMotion::getInverseInertiaLocal(hkMatrix3& invInertia) const
{
    hkReal x = m_inverseInertiaDiagonal(0);
    hkReal y = m_inverseInertiaDiagonal(1);
    hkReal z = m_inverseInertiaDiagonal(2);
    invInertia.setDiagonal(x, y, z);
}

void hkBoxMotion::setInverseInertiaLocal(const hkMatrix3& invInertia)
{
    m_inverseInertiaDiagonal.set(invInertia(0, 0), invInertia(1, 1), invInertia(2, 2), m_inverseInertiaDiagonal(3));
}

void hkBoxMotion::getInverseInertiaWorld(hkMatrix3& invInertia) const
{
    hkRotation scaled;
    scaled.m_column0.setMul(m_inverseInertiaDiagonal(0), m_state.m_transform.m_rotation.m_column0);
    scaled.m_column1.setMul(m_inverseInertiaDiagonal(1), m_state.m_transform.m_rotation.m_column1);
    scaled.m_column2.setMul(m_inverseInertiaDiagonal(2), m_state.m_transform.m_rotation.m_column2);
    static_cast<hkRotation&>(invInertia).setMulInverse(scaled, m_state.m_transform.m_rotation);
}

void hkBoxMotion::getInertiaWorld(hkMatrix3& inertia) const
{
    const hkRotation& rotation = m_state.m_transform.m_rotation;
    hkReal x = 1.0f / m_inverseInertiaDiagonal(0);
    hkReal y = 1.0f / m_inverseInertiaDiagonal(1);
    hkReal z = 1.0f / m_inverseInertiaDiagonal(2);
    inertia.setDiagonal(x, y, z);
    static_cast<hkRotation&>(inertia).changeBasis(rotation);
}

void hkBoxMotion::setInverseMass(hkReal invMass)
{
    m_centerOfMassLocal(3) = invMass;
    m_inverseInertiaDiagonal(3) = invMass;
}

void hkBoxMotion::applyLinearForce(const hkVector4& force)
{
    m_force.add(force);
}

void hkBoxMotion::applyTorque(const hkVector4& torque)
{
    m_torque.add(torque);
    m_torque(3) = 1.0f;
}

void hkBoxMotion::applyPointImpulse(const hkVector4& impulse, const hkVector4& point)
{
    m_linearVelocity.addMul(m_centerOfMassLocal(3), impulse);
    hkVector4 arm;
    arm.setSub(point, m_state.m_centerAfter);
    hkVector4 turn;
    turn.setCross(arm, impulse);
    applyAngularImpulseInline(turn);
}

void hkBoxMotion::applyAngularImpulse(const hkVector4& impulse)
{
    applyAngularImpulseInline(impulse);
}

void hkBoxMotion::applyForce(const hkVector4& force, const hkVector4& point)
{
    m_force.add(force);
    hkVector4 arm;
    arm.setSub(point, m_state.m_centerAfter);
    hkVector4 torque;
    torque.setCross(arm, force);
    m_torque.add(torque);
    m_torque(3) = 1.0f;
}

void hkBoxMotion::stepAlone(const hkStepInfo& stepInfo)
{
    keepVelocities();
    integrateInline(stepInfo);
}

void hkBoxMotion::step(const hkStepInfo& stepInfo)
{
    keepVelocities();
    integrateInline(stepInfo);
}

void hkBoxMotion::applyGravityAlone(const hkStepInfo& stepInfo, const hkVector4& gravity)
{
    applyGravityInline(stepInfo, gravity);
}

void hkBoxMotion::applyGravity(const hkStepInfo& stepInfo, const hkVector4& gravity)
{
    applyGravityInline(stepInfo, gravity);
}

// The velocity about the axes of the inertia.
hkSolverBody* hkBoxMotion::buildSolverBody(const hkStepInfo& stepInfo, const hkVector4& gravity, hkSolverBody* body)
{
    applyGravityInline(stepInfo, gravity);
    body->m_worldToInertia.setTranspose(m_state.m_transform.m_rotation);
    body->m_type = hkSolverBody::TYPE_MOTION;
    body->m_inverseInertia = m_inverseInertiaDiagonal;
    body->m_linearVelocity = m_linearVelocity;
    body->m_centerOfMass = m_state.m_centerAfter;
    body->m_angularVelocity.setRotatedInline(body->m_worldToInertia, m_angularVelocity);
    body->m_isInertiaRound = false;
    return body + 1;
}

// The body moves with the mean of the velocities and keeps the last ones. The solver turns about the axes of the inertia.
hkSolvedBody* hkBoxMotion::readSolvedBody(const hkStepInfo& stepInfo, hkReal invNumSteps, hkSolvedBody* body)
{
    m_linearVelocity.setMul(invNumSteps, body->m_linearVelocitySum);
    hkVector4 angular;
    angular.setRotatedInline(m_state.m_transform.m_rotation, body->m_angularVelocitySum);
    m_angularVelocity.setMul(invNumSteps, angular);
    keepVelocities();
    integrateInline(stepInfo);
    m_linearVelocity = body->m_linearVelocity;
    m_angularVelocity.setRotatedInline(m_state.m_transform.m_rotation, body->m_angularVelocity);
    m_linearVelocity(3) = 0.0f;
    m_angularVelocity(3) = 0.0f;
    return body + 1;
}

void hkBoxMotion::moveBy(hkReal time)
{
    integrate(time, m_stepLinearVelocity, m_stepAngularVelocity);
}
