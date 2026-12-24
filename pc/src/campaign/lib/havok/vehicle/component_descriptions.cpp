// component_descriptions.cpp -- what the base classes of the vehicle parts give their class
// descriptions
#include "../cinfo_functions.h"
#include "vehicle.h"
#include "vehicle_classes.h"

// hkSuspensionComponent::Cinfo::Cinfo: the values a new construction record has, no wheels.
hkSuspensionComponent::Cinfo::Cinfo()
{
}

// hkSuspensionComponent::getClass: the class description.
const hkClass* hkSuspensionComponent::getClass() const
{
    return &hkSuspensionComponentClass;
}

// The functions of hkSuspensionComponent in its class description.
template struct hkCinfoFunctionsOf<hkSuspensionComponent>;

// hkAerodynamicsComponent::Cinfo::Cinfo: the values a new construction record has, nothing to set.
hkAerodynamicsComponent::Cinfo::Cinfo()
{
}

// hkAerodynamicsComponent::getClass: the class description.
const hkClass* hkAerodynamicsComponent::getClass() const
{
    return &hkAerodynamicsComponentClass;
}

// The functions of hkAerodynamicsComponent in its class description.
template struct hkCinfoFunctionsOf<hkAerodynamicsComponent>;

// hkBrakeComponent::Cinfo::Cinfo: the values a new construction record has, no wheels.
hkBrakeComponent::Cinfo::Cinfo()
{
    m_numWheels = 0;
}

// hkBrakeComponent::getClass: the class description.
const hkClass* hkBrakeComponent::getClass() const
{
    return &hkBrakeComponentClass;
}

// The functions of hkBrakeComponent in its class description.
template struct hkCinfoFunctionsOf<hkBrakeComponent>;

// hkTransmissionComponent::Cinfo::Cinfo: the values a new construction record has, no wheels.
hkTransmissionComponent::Cinfo::Cinfo()
{
    m_numWheels = 0;
}

// hkTransmissionComponent::getClass: the class description.
const hkClass* hkTransmissionComponent::getClass() const
{
    return &hkTransmissionComponentClass;
}

// The functions of hkTransmissionComponent in its class description.
template struct hkCinfoFunctionsOf<hkTransmissionComponent>;

// hkSteeringComponent::Cinfo::Cinfo: the values a new construction record has, no wheels.
hkSteeringComponent::Cinfo::Cinfo()
{
    m_numWheels = 0;
}

// hkSteeringComponent::getClass: the class description.
const hkClass* hkSteeringComponent::getClass() const
{
    return &hkSteeringComponentClass;
}

// The functions of hkSteeringComponent in its class description.
template struct hkCinfoFunctionsOf<hkSteeringComponent>;

// hkWheelsComponent::Cinfo::Cinfo: the values a new construction record has, no wheels.
hkWheelsComponent::Cinfo::Cinfo()
{
    m_wheelCollisionFilterInfo = 0;
}

// hkWheelsComponent::getClass: the class description.
const hkClass* hkWheelsComponent::getClass() const
{
    return &hkWheelsComponentClass;
}

// The functions of hkWheelsComponent in its class description.
template struct hkCinfoFunctionsOf<hkWheelsComponent>;

// hkChassisComponent::Cinfo::Cinfo: the values a new construction record has, a chassis of 1000
// kilograms.
hkChassisComponent::Cinfo::Cinfo()
{
    m_coordinateSystem = hkChassisCoordinateSystem(CCS_Z_UP_POS_X_RIGHT_POS_Y_FORWARD);
    m_chassisMass = 1000.0f;
}

// hkChassisComponent::getClass: the class description.
const hkClass* hkChassisComponent::getClass() const
{
    return &hkChassisComponentClass;
}

// The functions of hkChassisComponent in its class description.
template struct hkCinfoFunctionsOf<hkChassisComponent>;
