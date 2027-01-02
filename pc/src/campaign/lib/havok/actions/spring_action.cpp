// spring_action.cpp -- a spring between two bodies
//
// The names of the functions are invented.
#include "../rigid_body.h"
#include "spring_action.h"

// Constructor.
hkSpringAction::hkSpringAction(const Cinfo& cinfo) : hkBinaryAction(cinfo)
{
    m_restLength = cinfo.m_restLength;
    m_strength = cinfo.m_strength;
    m_damping = cinfo.m_damping;
    m_pivotA = cinfo.m_pivotA;
    m_pivotB = cinfo.m_pivotB;
    m_onCompression = cinfo.m_onCompression;
    m_onExtension = cinfo.m_onExtension;
}

// Fills a construction record.
void hkSpringAction::getCinfo(Cinfo& cinfo) const
{
    hkBinaryAction::getCinfo(cinfo);
    cinfo.m_restLength = m_restLength;
    cinfo.m_strength = m_strength;
    cinfo.m_damping = m_damping;
    cinfo.m_pivotA = m_pivotA;
    cinfo.m_pivotB = m_pivotB;
    cinfo.m_onCompression = m_onCompression;
    cinfo.m_onExtension = m_onExtension;
}

// Takes the values of a construction record.
void hkSpringAction::updateFromCinfo(const Cinfo& cinfo)
{
    hkBinaryAction::updateFromCinfo(cinfo);
    m_restLength = cinfo.m_restLength;
    m_strength = cinfo.m_strength;
    m_damping = cinfo.m_damping;
    m_pivotA = cinfo.m_pivotA;
    m_pivotB = cinfo.m_pivotB;
    m_onCompression = cinfo.m_onCompression;
    m_onExtension = cinfo.m_onExtension;
}

// Pulls or pushes both bodies.
void hkSpringAction::applyAction(const hkStepInfo& stepInfo)
{
    if (m_strength == 0.0f) {
        return;
    }
    hkRigidBody* bodyA = m_bodyA;
    hkRigidBody* bodyB = m_bodyB;
    hkVector4 pointA;
    pointA.setTransformedPoint(bodyA->getTransform(), m_pivotA);
    hkVector4 pointB;
    pointB.setTransformedPoint(bodyB->getTransform(), m_pivotB);
    hkVector4 direction;
    direction.setSub(pointB, pointA);
    hkReal length = direction.length3();
    if (length < 0.001f) {
        return;
    }
    direction.setMul(1.0f / length);
    if (!m_onCompression && length < m_restLength) {
        return;
    }
    if (!m_onExtension && length > m_restLength) {
        return;
    }
    hkVector4 velocityA;
    bodyA->getPointVelocity(pointA, velocityA);
    hkVector4 velocityB;
    bodyB->getPointVelocity(pointB, velocityB);
    hkVector4 relativeVelocity;
    relativeVelocity.setSub(velocityB, velocityA);
    hkReal force = (length - m_restLength) * m_strength
        + relativeVelocity.dot3(direction) * m_damping;
    m_lastForce.setMul(-force, direction);
    bodyB->applyForce(m_lastForce, pointB);
    m_lastForce.setMul(force, direction);
    bodyA->applyForce(m_lastForce, pointA);
}
