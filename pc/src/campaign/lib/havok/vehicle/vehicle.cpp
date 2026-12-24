// vehicle.cpp -- hkHavokVehicle: holds the parts of a vehicle and steps them in order
#include "../timer_stream.h"
#include "vehicle.h"
#include "vehicle_classes.h"

// hkHavokVehicle::Cinfo::Cinfo: the values a new construction record has, no parts.
hkHavokVehicle::Cinfo::Cinfo()
{
    m_chassis = 0;
    m_wheels = 0;
    m_driverInput = 0;
    m_steering = 0;
    m_engine = 0;
    m_transmission = 0;
    m_brake = 0;
    m_aerodynamics = 0;
    m_suspension = 0;
    m_chassisMotionState = 0;
}

// hkHavokVehicle::getClass: the class description.
const hkClass* hkHavokVehicle::getClass() const
{
    return &hkHavokVehicleClass;
}

// hkHavokVehicle::updateComponents: computes the results of all parts for one step. The name is
// invented.
void hkHavokVehicle::updateComponents(const hkVehicleStepInfo& stepInfo)
{
    m_driverInput->update(stepInfo);
    m_steering->update(stepInfo);
    m_engine->update(stepInfo);
    m_transmission->update(stepInfo);
    m_brake->update(stepInfo);
    m_suspension->update(stepInfo);
    m_aerodynamics->update(stepInfo);
}

// hkHavokVehicle::applyAction: one step of the vehicle, the wheels first, the forces last. The
// library's timer calls it "Vehicle". The name is invented.
void hkHavokVehicle::applyAction(const hkVehicleStepInfo& stepInfo)
{
    HK_TIMER_BEGIN("Vehicle");
    m_time += stepInfo.m_deltaTime;
    updateWheels(stepInfo);
    m_driverInput->update(stepInfo);
    m_steering->update(stepInfo);
    m_engine->update(stepInfo);
    m_transmission->update(stepInfo);
    m_brake->update(stepInfo);
    m_suspension->update(stepInfo);
    m_aerodynamics->update(stepInfo);
    applyForces(stepInfo);
    HK_TIMER_END();
}

// hkHavokVehicle::setTime: sets the clock of the vehicle. The name is invented.
void hkHavokVehicle::setTime(hkReal time)
{
    m_time = time;
}

// hkHavokVehicle::setMembers: takes the parts over and tells each one whose part it is. The name is
// invented.
void hkHavokVehicle::setMembers(const Cinfo& cinfo)
{
    m_chassis = cinfo.m_chassis;
    m_wheels = cinfo.m_wheels;
    m_driverInput = cinfo.m_driverInput;
    m_steering = cinfo.m_steering;
    m_engine = cinfo.m_engine;
    m_transmission = cinfo.m_transmission;
    m_brake = cinfo.m_brake;
    m_suspension = cinfo.m_suspension;
    m_aerodynamics = cinfo.m_aerodynamics;
    m_chassisMotionState = cinfo.m_chassisMotionState;
    m_driverInput->m_vehicle = this;
    m_steering->m_vehicle = this;
    m_engine->m_vehicle = this;
    m_transmission->m_vehicle = this;
    m_brake->m_vehicle = this;
    m_suspension->m_vehicle = this;
    m_aerodynamics->m_vehicle = this;
}

// hkHavokVehicle::~hkHavokVehicle: the parts belong to the vehicle.
hkHavokVehicle::~hkHavokVehicle()
{
    delete m_chassis;
    delete m_wheels;
    delete m_driverInput;
    delete m_steering;
    delete m_engine;
    delete m_transmission;
    delete m_brake;
    delete m_suspension;
    delete m_aerodynamics;
}

// hkHavokVehicle::hkHavokVehicle: a vehicle of the parts given.
hkHavokVehicle::hkHavokVehicle(const Cinfo& cinfo) : m_time(0.0f)
{
    setMembers(cinfo);
}
