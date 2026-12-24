// steering_component.cpp -- hkSteeringComponent, the steering of a vehicle
#include "steering_component.h"

// hkSteeringComponent::setMembers: gives every wheel an angle of zero. The name is invented.
void hkSteeringComponent::setMembers(const Cinfo& cinfo)
{
    m_numWheels = cinfo.m_numWheels;
    m_wheelsSteeringAngle.setSize(m_numWheels, 0.0f);
}

// hkSteeringComponent::getCinfo: fills in the number of wheels. The name comes from the class
// description.
void hkSteeringComponent::getCinfo(Cinfo& cinfo) const
{
    cinfo.m_numWheels = (char)m_numWheels;
}

// hkSteeringComponent::updateFromCinfo: takes the number of wheels over. The name comes from the
// class description.
void hkSteeringComponent::updateFromCinfo(const Cinfo& cinfo)
{
    setMembers(cinfo);
    m_mainSteeringAngle = 0.0f;
}

// hkSteeringComponent::reinitialize: the same once more under a second name. The name is invented.
void hkSteeringComponent::reinitialize(const Cinfo& cinfo)
{
    setMembers(cinfo);
    m_mainSteeringAngle = 0.0f;
}

// hkSteeringComponent::hkSteeringComponent: a steering for the wheels of the construction record.
hkSteeringComponent::hkSteeringComponent(const Cinfo& cinfo)
{
    setMembers(cinfo);
}
