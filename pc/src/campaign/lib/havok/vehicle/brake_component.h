// brake_component.h -- hkBrakeComponent, the brakes of a vehicle, and hkDefaultBrake
#ifndef CAMPAIGN_LIB_HAVOK_BRAKE_COMPONENT_H
#define CAMPAIGN_LIB_HAVOK_BRAKE_COMPONENT_H

#include "vehicle_component.h"

// The table is at 0x11151c88, the class description at 0x1131c39c. The names of the arrays are
// invented.
class hkBrakeComponent : public hkVehicleComponent {
public:
    struct Cinfo : public hkVehicleComponent::Cinfo {
        Cinfo();

        char m_numWheels;
    };

    hkBrakeComponent(const Cinfo& cinfo);

    virtual const hkClass* getClass() const;

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);
    void reinitialize(const Cinfo& cinfo);

    int m_numWheels;
    hkArray<hkReal> m_wheelsBrakingTorque;
    hkArray<bool> m_wheelsIsFixed;

private:
    void setMembers(const Cinfo& cinfo);
};

// The table is at 0x11151688. The class description at 0x1131c1bc names the members.
class hkDefaultBrake : public hkBrakeComponent {
public:
    struct Cinfo : public hkBrakeComponent::Cinfo {
        Cinfo();

        hkArray<hkReal> m_wheelsMaxBrakingTorque;
        hkArray<hkReal> m_wheelsMinPedalInputToBlock;
        hkReal m_wheelsMinTimeToBlock;
        hkArray<bool> m_wheelsIsConnectedToHandbrake;
    };

    hkDefaultBrake(const Cinfo& cinfo);

    virtual const hkClass* getClass() const;
    virtual void update(const hkVehicleStepInfo& stepInfo);

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);
    void reinitialize(const Cinfo& cinfo);

    hkArray<hkReal> m_wheelsMaxBrakingTorque;
    hkArray<hkReal> m_wheelsMinPedalInputToBlock;
    hkArray<bool> m_wheelsIsConnectedToHandbrake;
    hkReal m_wheelsMinTimeToBlock;
    hkReal m_timeUntilBlock;

private:
    void setMembers(const Cinfo& cinfo);
};

#endif // CAMPAIGN_LIB_HAVOK_BRAKE_COMPONENT_H
