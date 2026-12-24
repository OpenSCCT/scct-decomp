// steering_component.h -- hkSteeringComponent, the steering of a vehicle, and hkDefaultSteering
#ifndef CAMPAIGN_LIB_HAVOK_STEERING_COMPONENT_H
#define CAMPAIGN_LIB_HAVOK_STEERING_COMPONENT_H

#include "vehicle_component.h"

// The table is at 0x11151cb8, the class description at 0x1131c414. The names of the members are
// invented.
class hkSteeringComponent : public hkVehicleComponent {
public:
    struct Cinfo : public hkVehicleComponent::Cinfo {
        Cinfo();

        char m_numWheels;
    };

    hkSteeringComponent(const Cinfo& cinfo);

    virtual const hkClass* getClass() const;

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);
    void reinitialize(const Cinfo& cinfo);

    int m_numWheels;
    hkReal m_mainSteeringAngle;
    hkArray<hkReal> m_wheelsSteeringAngle;

private:
    void setMembers(const Cinfo& cinfo);
};

// The table is at 0x111517a4. The class description at 0x1131c234 names the members.
class hkDefaultSteering : public hkSteeringComponent {
public:
    struct Cinfo : public hkSteeringComponent::Cinfo {
        Cinfo();

        hkReal m_maxSteeringAngle;
        hkReal m_maxSpeedFullSteeringAngle;
        hkArray<bool> m_wheelsDoesSteer;
    };

    hkDefaultSteering(const Cinfo& cinfo);

    virtual const hkClass* getClass() const;
    virtual void update(const hkVehicleStepInfo& stepInfo);

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);
    void reinitialize(const Cinfo& cinfo);

    __forceinline hkReal getMainSteeringAngle() const;

    int m_numSteeringWheels;
    hkReal m_maxSteeringAngle;
    hkReal m_maxSpeedFullSteeringAngle;
    hkArray<bool> m_wheelsDoesSteer;

private:
    void setMembers(const Cinfo& cinfo);
};

#endif // CAMPAIGN_LIB_HAVOK_STEERING_COMPONENT_H
