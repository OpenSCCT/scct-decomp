// motor_action.cpp -- turns a body around an axis
//
// The names of the functions are invented.
#include "../rigid_body.h"
#include "motor_action.h"

// Fills a construction record.
void hkMotorAction::getCinfo(Cinfo& cinfo) const
{
    hkUnaryAction::getCinfo(cinfo);
    cinfo.m_active = m_active;
    cinfo.m_axis = m_axis;
    cinfo.m_gain = m_gain;
    cinfo.m_spinRate = m_spinRate;
}

// Takes the values of a construction record.
void hkMotorAction::updateFromCinfo(const Cinfo& cinfo)
{
    hkUnaryAction::updateFromCinfo(cinfo);
    m_active = cinfo.m_active;
    m_axis = cinfo.m_axis;
    m_gain = cinfo.m_gain;
    m_spinRate = cinfo.m_spinRate;
}

// Turns the body until it has the speed.
void hkMotorAction::applyAction(const hkStepInfo& stepInfo)
{
    if (m_active) {
        const hkMotion* motion = m_body->m_motion;
        const hkRotation& rotation = motion->m_state.m_transform.m_rotation;
        hkVector4 localVelocity;
        localVelocity.setInverseRotated(rotation, motion->m_angularVelocity);
        hkReal speed = localVelocity.dot3(m_axis);
        hkVector4 torque;
        torque.setMul((m_spinRate - speed) * m_gain, m_axis);
        hkMatrix3 inertia;
        m_body->m_motion->getInertiaLocal(inertia);
        torque.setMul(inertia, torque);
        torque.setRotated(rotation, torque);
        m_body->applyTorque(torque);
    }
}

// Constructor.
hkMotorAction::hkMotorAction(const Cinfo& cinfo) : hkUnaryAction(cinfo)
{
    updateFromCinfo(cinfo);
}
