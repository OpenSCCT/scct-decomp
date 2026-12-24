// transmission_component.cpp -- hkTransmissionComponent, the gearbox of a vehicle
#include "transmission_component.h"

// hkTransmissionComponent::setMembers: gives every wheel a torque of zero. The name is invented.
void hkTransmissionComponent::setMembers(const Cinfo& cinfo)
{
    m_numWheels = cinfo.m_numWheels;
    m_wheelsTorque.setSize(m_numWheels, 0.0f);
}

// hkTransmissionComponent::getCinfo: fills in the number of wheels. The name comes from the class
// description.
void hkTransmissionComponent::getCinfo(Cinfo& cinfo) const
{
    cinfo.m_numWheels = (char)m_numWheels;
}

// hkTransmissionComponent::updateFromCinfo: takes the number of wheels over. The name comes from
// the class description.
void hkTransmissionComponent::updateFromCinfo(const Cinfo& cinfo)
{
    setMembers(cinfo);
}

// hkTransmissionComponent::reinitialize: the same once more under a second name. The name is
// invented.
void hkTransmissionComponent::reinitialize(const Cinfo& cinfo)
{
    setMembers(cinfo);
}

// hkTransmissionComponent::hkTransmissionComponent: a gearbox at rest in the first gear.
hkTransmissionComponent::hkTransmissionComponent(const Cinfo& cinfo)
{
    setMembers(cinfo);
    m_currentGear = 0;
    m_isReversing = false;
    m_rpm = 0.0f;
    m_mainTorque = 0.0f;
}
