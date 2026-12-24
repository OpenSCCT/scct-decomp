// aerodynamics_component.cpp -- hkAerodynamicsComponent, the forces of the air on a vehicle
#include "aerodynamics_component.h"

// hkAerodynamicsComponent::setMembers: no force and no torque. The name is invented.
void hkAerodynamicsComponent::setMembers(const Cinfo&)
{
    m_torque.setZero();
    m_force.setZero();
}

// hkAerodynamicsComponent::getCinfo: there is nothing to fill in. The name comes from the class
// description.
void hkAerodynamicsComponent::getCinfo(Cinfo&) const
{
}

// hkAerodynamicsComponent::updateFromCinfo: starts again without force. The name comes from the
// class description.
void hkAerodynamicsComponent::updateFromCinfo(const Cinfo& cinfo)
{
    setMembers(cinfo);
}

// hkAerodynamicsComponent::reinitialize: the same once more under a second name. The name is
// invented.
void hkAerodynamicsComponent::reinitialize(const Cinfo& cinfo)
{
    setMembers(cinfo);
}

// hkAerodynamicsComponent::hkAerodynamicsComponent: air at rest.
hkAerodynamicsComponent::hkAerodynamicsComponent(const Cinfo& cinfo)
{
    setMembers(cinfo);
}
