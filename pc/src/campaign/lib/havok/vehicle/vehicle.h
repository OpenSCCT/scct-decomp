// vehicle.h -- hkHavokVehicle, a vehicle made of exchangeable parts
#ifndef CAMPAIGN_LIB_HAVOK_VEHICLE_H
#define CAMPAIGN_LIB_HAVOK_VEHICLE_H

#include "../rigid_body.h"
#include "aerodynamics_component.h"
#include "brake_component.h"
#include "chassis_component.h"
#include "driver_input_component.h"
#include "engine_component.h"
#include "steering_component.h"
#include "suspension_component.h"
#include "transmission_component.h"
#include "wheels_component.h"

// The table is at 0x11151c30. The class description at 0x1131c2d4 names the parts, the other names
// are invented.
class hkHavokVehicle : public hkSerializable {
public:
    struct Cinfo {
        Cinfo();

        hkChassisComponent* m_chassis;
        hkWheelsComponent* m_wheels;
        hkDriverInputComponent* m_driverInput;
        hkSteeringComponent* m_steering;
        hkEngineComponent* m_engine;
        hkTransmissionComponent* m_transmission;
        hkBrakeComponent* m_brake;
        hkAerodynamicsComponent* m_aerodynamics;
        hkSuspensionComponent* m_suspension;
        hkRigidBody* m_chassisMotionState;
    };

    HK_COUNTED_ALLOCATION(HK_USE_VEHICLE)

    hkHavokVehicle(const Cinfo& cinfo);
    virtual ~hkHavokVehicle();

    virtual const hkClass* getClass() const;
    // Finds the ground under each wheel.
    virtual void updateWheels(const hkVehicleStepInfo& stepInfo) = 0;
    // Gives the forces of all parts to the body.
    virtual void applyForces(const hkVehicleStepInfo& stepInfo) = 0;

    const hkWheelsComponent::Wheel& getWheel(int i) const { return m_wheels->getWheel(i); }
    void getCinfo(Cinfo& cinfo) const;
    void setTime(hkReal time);
    void setMembers(const Cinfo& cinfo);
    void updateComponents(const hkVehicleStepInfo& stepInfo);
    void applyAction(const hkVehicleStepInfo& stepInfo);

    hkReal m_time;
    hkWheelsComponent* m_wheels;
    hkChassisComponent* m_chassis;
    hkDriverInputComponent* m_driverInput;
    hkSteeringComponent* m_steering;
    hkEngineComponent* m_engine;
    hkTransmissionComponent* m_transmission;
    hkBrakeComponent* m_brake;
    hkSuspensionComponent* m_suspension;
    hkAerodynamicsComponent* m_aerodynamics;
    hkRigidBody* m_chassisMotionState;
};

#endif // CAMPAIGN_LIB_HAVOK_VEHICLE_H
