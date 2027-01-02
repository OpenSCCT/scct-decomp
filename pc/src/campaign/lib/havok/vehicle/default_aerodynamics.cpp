// default_aerodynamics.cpp -- hkDefaultAerodynamics: drag, lift and an extra gravity
#include "vehicle.h"

// hkDefaultAerodynamics::getDrag: the force of the air against the direction of travel. The name is
// invented.
hkReal hkDefaultAerodynamics::getDrag(hkReal forwardSpeed) const
{
    return (hkReal)fabs(forwardSpeed) * m_dragCoefficient * m_frontalArea * m_airDensity * forwardSpeed * -0.5f;
}

// hkDefaultAerodynamics::getLift: the force of the air along the up axis. The name is invented.
hkReal hkDefaultAerodynamics::getLift(hkReal forwardSpeed) const
{
    return m_liftCoefficient * m_frontalArea * m_airDensity * forwardSpeed * forwardSpeed * 0.5f;
}

// hkDefaultAerodynamics::setMembers: takes the values of a construction record over. The name is
// invented.
void hkDefaultAerodynamics::setMembers(const Cinfo& cinfo)
{
    m_airDensity = cinfo.m_airDensity;
    m_frontalArea = cinfo.m_frontalArea;
    m_dragCoefficient = cinfo.m_dragCoefficient;
    m_liftCoefficient = cinfo.m_liftCoefficient;
    m_extraGravityws = cinfo.m_extraGravityws;
}

// hkDefaultAerodynamics::getCinfo: fills a construction record that makes the same air. The name
// comes from the class description.
void hkDefaultAerodynamics::getCinfo(Cinfo& cinfo) const
{
    hkAerodynamicsComponent::getCinfo(cinfo);
    cinfo.m_airDensity = m_airDensity;
    cinfo.m_frontalArea = m_frontalArea;
    cinfo.m_dragCoefficient = m_dragCoefficient;
    cinfo.m_liftCoefficient = m_liftCoefficient;
    cinfo.m_extraGravityws = m_extraGravityws;
}

// hkDefaultAerodynamics::updateFromCinfo: takes the values of a construction record over. The name
// comes from the class description.
void hkDefaultAerodynamics::updateFromCinfo(const Cinfo& cinfo)
{
    hkAerodynamicsComponent::updateFromCinfo(cinfo);
    setMembers(cinfo);
}

// hkDefaultAerodynamics::reinitialize: the same once more under a second name. The name is
// invented.
void hkDefaultAerodynamics::reinitialize(const Cinfo& cinfo)
{
    hkAerodynamicsComponent::updateFromCinfo(cinfo);
    setMembers(cinfo);
}

// hkDefaultAerodynamics::hkDefaultAerodynamics: makes the air a construction record describes.
hkDefaultAerodynamics::hkDefaultAerodynamics(const Cinfo& cinfo) : hkAerodynamicsComponent(cinfo)
{
    setMembers(cinfo);
}

// hkDefaultAerodynamics::update: the forces of the air for the present speed. The name is invented.
void hkDefaultAerodynamics::update(const hkVehicleStepInfo&)
{
    const hkMotion* motion = m_vehicle->m_chassisMotionState->m_motion;
    hkVector4 forward;
    forward.setRotatedInline(motion->m_state.m_transform.m_rotation, m_vehicle->m_chassis->m_forwardAxis);
    hkVector4 up;
    up.setRotatedInline(motion->m_state.m_transform.m_rotation, m_vehicle->m_chassis->m_upAxis);
    hkReal forwardSpeed = motion->m_linearVelocity.dot3(forward);
    hkReal lift = getLift(forwardSpeed);
    m_force.setMul(getDrag(forwardSpeed), forward);
    m_force.addMul(lift, up);
    m_force.addMul(m_vehicle->m_chassisMotionState->m_motion->getMass(), m_extraGravityws);
}
