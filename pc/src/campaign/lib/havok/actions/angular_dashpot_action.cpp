// angular_dashpot_action.cpp -- turns one body to the direction of another
//
// The names of the functions are invented.
#include "../rigid_body.h"
#include "angular_dashpot_action.h"

// Constructor.
hkAngularDashpotAction::hkAngularDashpotAction(const Cinfo& cinfo) : hkBinaryAction(cinfo)
{
    m_strength = cinfo.m_strength;
    m_damping = cinfo.m_damping;
    m_rotation = cinfo.m_rotation;
}

// Fills a construction record.
void hkAngularDashpotAction::getCinfo(Cinfo& cinfo) const
{
    hkBinaryAction::getCinfo(cinfo);
    cinfo.m_damping = m_damping;
    cinfo.m_rotation = m_rotation;
    cinfo.m_strength = m_strength;
}

// Takes the values of a construction record.
void hkAngularDashpotAction::updateFromCinfo(const Cinfo& cinfo)
{
    hkBinaryAction::updateFromCinfo(cinfo);
    m_damping = cinfo.m_damping;
    m_rotation = cinfo.m_rotation;
    m_strength = cinfo.m_strength;
}

// Turns both bodies by the angle and the speed between them.
void hkAngularDashpotAction::applyAction(const hkStepInfo& stepInfo)
{
    hkReal factor = stepInfo.m_deltaTime * 200.0f;
    hkRigidBody* bodyB = m_bodyB;
    hkMotion* motionB = bodyB->m_motion;
    hkQuaternion target;
    target.setMul(motionB->m_rotation, m_rotation);
    hkQuaternion inverse;
    inverse.setInverse(target);
    hkMotion* motionA = m_bodyA->m_motion;
    hkQuaternion difference;
    difference.setMul(motionA->m_rotation, inverse);
    hkVector4 velocity;
    velocity.setSub(motionA->m_angularVelocity, motionB->m_angularVelocity);
    hkReal angle = difference.getAngle();
    hkVector4 axis;
    axis.setZero();
    if (hkMath::fabs(angle) > 0.001f) {
        axis.setMul(angle, difference.m_vector);
    }
    axis.setMul(factor * m_strength);
    velocity.setMul(factor * m_damping);
    hkVector4 impulse;
    impulse.setAdd(axis, velocity);
    bodyB->applyAngularImpulse(impulse);
    impulse.setNeg(impulse);
    m_bodyA->applyAngularImpulse(impulse);
}
