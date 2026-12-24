// default_suspension.cpp -- hkDefaultSuspension: springs with a damping that differs for the two
// directions
#include "vehicle.h"

// hkDefaultSuspension::update: the force of each spring. The name is invented.
void hkDefaultSuspension::update(const hkVehicleStepInfo&)
{
    const hkWheelsComponent* wheels = m_vehicle->m_wheels;
    hkReal mass = m_vehicle->m_chassisMotionState->m_motion->getMass();
    for (int i = 0; i < m_numSprings; ++i) {
        const hkWheelsComponent::Wheel& wheel = wheels->getWheel(i);
        if (wheel.m_isInContact) {
            hkReal force = (m_wheelsLength[i]
                            - wheel.m_suspensionLength) * m_wheelsStrength[i] * wheel.m_forceScale;
            hkReal speed = wheel.m_closingSpeed;
            hkReal damping = speed < 0.0f ? m_wheelsDampingCompression[i]
                : m_wheelsDampingRelaxation[i];
            m_wheelsForce[i] = (force - damping * speed) * mass;
        } else {
            m_wheelsForce[i] = 0.0f;
        }
    }
}

// hkDefaultSuspension::setMembers: takes the values of a construction record over. The name is
// invented.
void hkDefaultSuspension::setMembers(const Cinfo& cinfo)
{
    m_numSprings = cinfo.m_wheelsStrength.getSize();
    m_wheelsStrength = cinfo.m_wheelsStrength;
    m_wheelsDampingCompression = cinfo.m_wheelsDampingCompression;
    m_wheelsDampingRelaxation = cinfo.m_wheelsDampingRelaxation;
}

// hkDefaultSuspension::getCinfo: fills a construction record that makes the same springs. The name
// comes from the class description.
void hkDefaultSuspension::getCinfo(Cinfo& cinfo) const
{
    hkSuspensionComponent::getCinfo(cinfo);
    cinfo.m_wheelsStrength = m_wheelsStrength;
    cinfo.m_wheelsDampingCompression = m_wheelsDampingCompression;
    cinfo.m_wheelsDampingRelaxation = m_wheelsDampingRelaxation;
}

// hkDefaultSuspension::reinitialize: takes the values of a construction record over. The name is
// invented.
void hkDefaultSuspension::reinitialize(const Cinfo& cinfo)
{
    hkSuspensionComponent::updateFromCinfo(cinfo);
    setMembers(cinfo);
}

// hkDefaultSuspension::hkDefaultSuspension: makes the springs a construction record describes.
hkDefaultSuspension::hkDefaultSuspension(const Cinfo& cinfo) : hkSuspensionComponent(cinfo)
{
    setMembers(cinfo);
}
