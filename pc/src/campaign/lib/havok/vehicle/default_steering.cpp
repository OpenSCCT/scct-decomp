// default_steering.cpp -- hkDefaultSteering: a steering that turns the wheels less at high speed
#include "vehicle.h"

// hkDefaultSteering::getMainSteeringAngle: the angle for the present input and speed. The name is
// invented.
hkReal hkDefaultSteering::getMainSteeringAngle() const
{
    hkReal angle = m_vehicle->m_driverInput->m_steeringInput * m_maxSteeringAngle;
    hkVector4 forward;
    forward.setRotated(m_vehicle->m_chassisMotionState->m_motion->m_state.m_transform.m_rotation,
        m_vehicle->m_chassis->m_forwardAxis);
    hkReal speed = m_vehicle->m_chassisMotionState->m_motion->m_linearVelocity.dot3(forward);
    if (speed < m_maxSpeedFullSteeringAngle) {
        return angle;
    }
    hkReal factor = m_maxSpeedFullSteeringAngle / speed;
    return factor * factor * angle;
}

// hkDefaultSteering::update: turns the wheels that steer. The name is invented.
void hkDefaultSteering::update(const hkVehicleStepInfo&)
{
    m_mainSteeringAngle = getMainSteeringAngle();
    for (int i = 0; i < m_wheelsDoesSteer.getSize(); ++i) {
        if (m_wheelsDoesSteer[i]) {
            m_wheelsSteeringAngle[i] = m_mainSteeringAngle;
        } else {
            m_wheelsSteeringAngle[i] = 0.0f;
        }
    }
}

// hkDefaultSteering::setMembers: takes the values of a construction record over. The name is
// invented.
void hkDefaultSteering::setMembers(const Cinfo& cinfo)
{
    m_maxSteeringAngle = cinfo.m_maxSteeringAngle;
    m_maxSpeedFullSteeringAngle = cinfo.m_maxSpeedFullSteeringAngle;
    m_wheelsDoesSteer = cinfo.m_wheelsDoesSteer;
    m_numSteeringWheels = m_wheelsDoesSteer.getSize();
}

// hkDefaultSteering::getCinfo: fills a construction record that makes the same steering. The name
// comes from the class description.
void hkDefaultSteering::getCinfo(Cinfo& cinfo) const
{
    hkSteeringComponent::getCinfo(cinfo);
    cinfo.m_maxSteeringAngle = m_maxSteeringAngle;
    cinfo.m_maxSpeedFullSteeringAngle = m_maxSpeedFullSteeringAngle;
    cinfo.m_wheelsDoesSteer = m_wheelsDoesSteer;
}

// hkDefaultSteering::reinitialize: takes the values of a construction record over. The name is
// invented.
void hkDefaultSteering::reinitialize(const Cinfo& cinfo)
{
    hkSteeringComponent::updateFromCinfo(cinfo);
    setMembers(cinfo);
}

// hkDefaultSteering::hkDefaultSteering: makes the steering a construction record describes.
hkDefaultSteering::hkDefaultSteering(const Cinfo& cinfo) : hkSteeringComponent(cinfo)
{
    setMembers(cinfo);
}
