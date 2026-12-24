// suspension_component.cpp -- hkSuspensionComponent, the springs of a vehicle
#include "suspension_component.h"

// hkSuspensionComponent::setMembers: takes the places, directions and lengths of the springs over.
// The name is invented.
void hkSuspensionComponent::setMembers(const Cinfo& cinfo)
{
    const hkArray<hkVector4>& hardpoints = cinfo.m_wheelsHardpointCS;
    m_numWheels = hardpoints.getSize();
    m_wheelsForce.setSize(m_numWheels, 0.0f);
    m_wheelsHardpointCS = hardpoints;
    m_wheelsDirectionCS = cinfo.m_wheelsDirectionCS;
    m_wheelsLength = cinfo.m_wheelsLength;
}

// hkSuspensionComponent::getCinfo: fills a construction record that makes the same springs. The
// name comes from the class description.
void hkSuspensionComponent::getCinfo(Cinfo& cinfo) const
{
    cinfo.m_wheelsHardpointCS = m_wheelsHardpointCS;
    cinfo.m_wheelsDirectionCS = m_wheelsDirectionCS;
    cinfo.m_wheelsLength = m_wheelsLength;
}

// hkSuspensionComponent::updateFromCinfo: takes the values of a construction record over. The name
// comes from the class description.
void hkSuspensionComponent::updateFromCinfo(const Cinfo& cinfo)
{
    setMembers(cinfo);
}

// hkSuspensionComponent::reinitialize: the same once more under a second name. The name is
// invented.
void hkSuspensionComponent::reinitialize(const Cinfo& cinfo)
{
    setMembers(cinfo);
}

// hkSuspensionComponent::hkSuspensionComponent: springs for the wheels of the construction record.
hkSuspensionComponent::hkSuspensionComponent(const Cinfo& cinfo)
{
    setMembers(cinfo);
}
