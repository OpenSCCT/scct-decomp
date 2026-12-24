// brake_component.cpp -- hkBrakeComponent, the brakes of a vehicle
#include "brake_component.h"

// hkBrakeComponent::setMembers: gives every wheel a torque of zero and lets it turn. The name is
// invented.
void hkBrakeComponent::setMembers(const Cinfo& cinfo)
{
    m_numWheels = cinfo.m_numWheels;
    m_wheelsBrakingTorque.setSize(m_numWheels, 0.0f);
    m_wheelsIsFixed.setSize(m_numWheels, false);
}

// hkBrakeComponent::getCinfo: fills in the number of wheels. The name comes from the class
// description.
void hkBrakeComponent::getCinfo(Cinfo& cinfo) const
{
    cinfo.m_numWheels = (char)m_numWheels;
}

// hkBrakeComponent::updateFromCinfo: takes the number of wheels over. The name comes from the class
// description.
void hkBrakeComponent::updateFromCinfo(const Cinfo& cinfo)
{
    setMembers(cinfo);
}

// hkBrakeComponent::reinitialize: the same once more under a second name. The name is invented.
void hkBrakeComponent::reinitialize(const Cinfo& cinfo)
{
    setMembers(cinfo);
}

// hkBrakeComponent::hkBrakeComponent: brakes for the wheels of the construction record.
hkBrakeComponent::hkBrakeComponent(const Cinfo& cinfo)
{
    setMembers(cinfo);
}
