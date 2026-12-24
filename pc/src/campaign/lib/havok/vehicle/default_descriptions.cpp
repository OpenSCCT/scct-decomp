// default_descriptions.cpp -- what the ready-made parts of a vehicle give their class descriptions
#include "../cinfo_functions.h"
#include "../hk_string.h"
#include "vehicle.h"
#include "vehicle_classes.h"
#include "vehicle_framework.h"

// hkVehicleFramework::Cinfo::Cinfo: the values a new construction record has, no vehicle and no
// name.
hkVehicleFramework::Cinfo::Cinfo()
{
    m_vehicle = 0;
    m_numSkidPoints = 0;
    m_minSkidmarkEnergy = 0.0f;
    m_maxSkidmarkEnergy = 0.0f;
    Unk_10dffeb0(m_vehicleName, 0, sizeof(m_vehicleName));
}

// hkVehicleFramework::getClass: the class description.
const hkClass* hkVehicleFramework::getClass() const
{
    return &hkVehicleFrameworkClass;
}

// The functions of hkVehicleFramework in its class description.
template struct hkCinfoFunctionsOf<hkVehicleFramework>;

// hkDefaultAnalogDriverInput::Cinfo::Cinfo: the values a new construction record has, an input
// without a curve.
hkDefaultAnalogDriverInput::Cinfo::Cinfo()
{
    m_slopeChangePointX = 0.0f;
    m_initialSlope = 0.0f;
    m_deadZone = 0.0f;
    m_autoReverse = false;
}

// hkDefaultAnalogDriverInput::getClass: the class description.
const hkClass* hkDefaultAnalogDriverInput::getClass() const
{
    return &hkDefaultAnalogDriverInputClass;
}

// The functions of hkDefaultAnalogDriverInput in its class description.
template struct hkCinfoFunctionsOf<hkDefaultAnalogDriverInput>;

// hkDefaultSuspension::Cinfo::Cinfo: the values a new construction record has, no wheels.
hkDefaultSuspension::Cinfo::Cinfo()
{
}

// hkDefaultSuspension::getClass: the class description.
const hkClass* hkDefaultSuspension::getClass() const
{
    return &hkDefaultSuspensionClass;
}

// The functions of hkDefaultSuspension in its class description.
template struct hkCinfoFunctionsOf<hkDefaultSuspension>;

// hkDefaultAerodynamics::Cinfo::Cinfo: the values a new construction record has, no air.
hkDefaultAerodynamics::Cinfo::Cinfo()
{
    m_airDensity = 0.0f;
    m_frontalArea = 0.0f;
    m_dragCoefficient = 0.0f;
    m_liftCoefficient = 0.0f;
    m_extraGravityws.setZero();
}

// hkDefaultAerodynamics::getClass: the class description.
const hkClass* hkDefaultAerodynamics::getClass() const
{
    return &hkDefaultAerodynamicsClass;
}

// The functions of hkDefaultAerodynamics in its class description.
template struct hkCinfoFunctionsOf<hkDefaultAerodynamics>;

// hkDefaultBrake::Cinfo::Cinfo: the values a new construction record has, no wheels.
hkDefaultBrake::Cinfo::Cinfo()
{
    m_wheelsMinTimeToBlock = 0.0f;
}

// hkDefaultBrake::getClass: the class description.
const hkClass* hkDefaultBrake::getClass() const
{
    return &hkDefaultBrakeClass;
}

// The functions of hkDefaultBrake in its class description.
template struct hkCinfoFunctionsOf<hkDefaultBrake>;

// hkDefaultTransmission::Cinfo::Cinfo: the values a new construction record has, no gears.
hkDefaultTransmission::Cinfo::Cinfo()
{
    m_downshiftRPM = 0.0f;
    m_upshiftRPM = 0.0f;
    m_primaryTransmissionRatio = 0.0f;
    m_clutchDelayTime = 0.0f;
    m_reverseGearRatio = 0.0f;
}

// hkDefaultTransmission::getClass: the class description.
const hkClass* hkDefaultTransmission::getClass() const
{
    return &hkDefaultTransmissionClass;
}

// The functions of hkDefaultTransmission in its class description.
template struct hkCinfoFunctionsOf<hkDefaultTransmission>;

// hkDefaultEngine::Cinfo::Cinfo: the values a new construction record has, an engine of 800 newton
// metres.
hkDefaultEngine::Cinfo::Cinfo()
{
    m_minRPM = 1000.0f;
    m_optRPM = 4000.0f;
    m_maxRPM = 6000.0f;
    m_torque = 800.0f;
    m_torqueFactorAtMinRPM = 1.0f;
    m_torqueFactorAtMaxRPM = 1.0f;
    m_resistanceFactorAtMinRPM = 0.0f;
    m_resistanceFactorAtOptRPM = 0.0f;
    m_resistanceFactorAtMaxRPM = 0.0f;
    m_clutchSlipRPM = 2000.0f;
}

// hkDefaultEngine::getClass: the class description.
const hkClass* hkDefaultEngine::getClass() const
{
    return &hkDefaultEngineClass;
}

// The functions of hkDefaultEngine in its class description.
template struct hkCinfoFunctionsOf<hkDefaultEngine>;

// hkDefaultSteering::Cinfo::Cinfo: the values a new construction record has, no wheels.
hkDefaultSteering::Cinfo::Cinfo()
{
    m_maxSteeringAngle = 0.0f;
    m_maxSpeedFullSteeringAngle = 0.0f;
}

// hkDefaultSteering::getClass: the class description.
const hkClass* hkDefaultSteering::getClass() const
{
    return &hkDefaultSteeringClass;
}

// The functions of hkDefaultSteering in its class description.
template struct hkCinfoFunctionsOf<hkDefaultSteering>;

// hkVehicleComponent::Cinfo::Cinfo: the values a new construction record has, nothing to set.
hkVehicleComponent::Cinfo::Cinfo()
{
}

// hkVehicleComponent::getCinfo: a part without members adds nothing to the construction record. The
// name comes from the class description.
void hkVehicleComponent::getCinfo(Cinfo&) const
{
}

// hkVehicleComponent::updateFromCinfo: a part without members takes nothing over. The name comes
// from the class description.
void hkVehicleComponent::updateFromCinfo(const Cinfo&)
{
}

// hkVehicleComponent::hkVehicleComponent: the vehicle is set when the part is given to it.
hkVehicleComponent::hkVehicleComponent(const Cinfo&)
{
}

// hkVehicleComponent::update: does nothing. The name is invented.
void hkVehicleComponent::update(const hkVehicleStepInfo&)
{
}

// hkVehicleComponent::getClass: the class description.
const hkClass* hkVehicleComponent::getClass() const
{
    return &hkVehicleComponentClass;
}

// The functions of hkVehicleComponent in its class description.
template struct hkCinfoFunctionsOf<hkVehicleComponent>;

// hkDefaultWheels::getClass: the class description.
const hkClass* hkDefaultWheels::getClass() const
{
    return &hkDefaultWheelsClass;
}

// The functions of hkDefaultWheels in its class description.
template struct hkCinfoFunctionsOf<hkDefaultWheels>;

// hkDefaultChassis::getClass: the class description.
const hkClass* hkDefaultChassis::getClass() const
{
    return &hkDefaultChassisClass;
}

// The functions of hkDefaultChassis in its class description.
template struct hkCinfoFunctionsOf<hkDefaultChassis>;
