// dashpot_action.cpp -- pulls a point of one body to a point of another
//
// The names of the functions are invented.
#include "../rigid_body.h"
#include "../timer_stream.h"
#include "dashpot_action.h"

// Fills a construction record.
void hkDashpotAction::getCinfo(Cinfo& cinfo) const
{
    hkBinaryAction::getCinfo(cinfo);
    cinfo.m_pivotA = m_pivotA;
    cinfo.m_pivotB = m_pivotB;
    cinfo.m_strength = m_strength;
    cinfo.m_damping = m_damping;
}

// Takes the values of a construction record.
void hkDashpotAction::updateFromCinfo(const Cinfo& cinfo)
{
    hkBinaryAction::updateFromCinfo(cinfo);
    m_pivotA = cinfo.m_pivotA;
    m_pivotB = cinfo.m_pivotB;
    m_strength = cinfo.m_strength;
    m_damping = cinfo.m_damping;
}

// Pushes both bodies by the distance and the speed between the points.
void hkDashpotAction::applyAction(const hkStepInfo& stepInfo)
{
    HK_TIMER_BEGIN("Dashpot");
    hkReal factor = stepInfo.m_deltaTime * 151.0f;
    hkVector4 pointA;
    pointA.setTransformedPoint(m_bodyA->getTransform(), m_pivotA);
    const hkVector4& velocityA = m_bodyA->m_motion->m_linearVelocity;
    hkVector4 pointB;
    pointB.setTransformedPoint(m_bodyB->getTransform(), m_pivotB);
    hkVector4 distance;
    distance.setSub(pointA, pointB);
    const hkVector4& velocityB = m_bodyB->m_motion->m_linearVelocity;
    hkVector4 velocity;
    velocity.setSub(velocityA, velocityB);
    m_impulse.setMul(factor * m_strength, distance);
    velocity.setMul(factor * m_damping);
    m_impulse.addMul(1.0f, velocity);
    hkVector4 opposite;
    opposite.setMul(-1.0f, m_impulse);
    m_bodyA->applyPointImpulse(opposite, pointA);
    m_bodyB->applyPointImpulse(m_impulse, pointB);
    HK_TIMER_END();
}

// Constructor.
hkDashpotAction::hkDashpotAction(const Cinfo& cinfo) : hkBinaryAction(cinfo)
{
    m_pivotA = cinfo.m_pivotA;
    m_pivotB = cinfo.m_pivotB;
    m_strength = cinfo.m_strength;
    m_damping = cinfo.m_damping;
}
