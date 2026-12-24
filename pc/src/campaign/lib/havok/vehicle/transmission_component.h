// transmission_component.h -- hkTransmissionComponent, the gearbox of a vehicle, and
// hkDefaultTransmission
#ifndef CAMPAIGN_LIB_HAVOK_TRANSMISSION_COMPONENT_H
#define CAMPAIGN_LIB_HAVOK_TRANSMISSION_COMPONENT_H

#include "vehicle_component.h"

// The table is at 0x11151ca0, the class description at 0x1131c3c4. The names of the members are
// invented.
class hkTransmissionComponent : public hkVehicleComponent {
public:
    struct Cinfo : public hkVehicleComponent::Cinfo {
        Cinfo();

        char m_numWheels;
    };

    hkTransmissionComponent(const Cinfo& cinfo);

    virtual const hkClass* getClass() const;

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);
    void reinitialize(const Cinfo& cinfo);

    int m_numWheels;
    int m_currentGear;
    hkBool m_isReversing;
    hkReal m_rpm;
    hkReal m_mainTorque;
    hkArray<hkReal> m_wheelsTorque;

private:
    void setMembers(const Cinfo& cinfo);
};

// The table is at 0x111516f0. The class description at 0x1131c1e4 names the members.
class hkDefaultTransmission : public hkTransmissionComponent {
public:
    struct Cinfo : public hkTransmissionComponent::Cinfo {
        Cinfo();

        hkReal m_downshiftRPM;
        hkReal m_upshiftRPM;
        hkReal m_primaryTransmissionRatio;
        hkReal m_clutchDelayTime;
        hkReal m_reverseGearRatio;
        hkArray<hkReal> m_gearsRatio;
        hkArray<hkReal> m_wheelsTorqueRatio;
    };

    hkDefaultTransmission(const Cinfo& cinfo);

    virtual const hkClass* getClass() const;
    virtual void update(const hkVehicleStepInfo& stepInfo);

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);
    void reinitialize(const Cinfo& cinfo);

    hkReal getCurrentRatio() const;
    hkReal getMainTorque() const;
    hkReal getRPM() const;
    void changeGear();
    hkBool isReversing() const;

    hkReal m_downshiftRPM;
    hkReal m_upshiftRPM;
    hkReal m_primaryTransmissionRatio;
    hkReal m_clutchDelayTime;
    hkReal m_reverseGearRatio;
    hkArray<hkReal> m_gearsRatio;
    hkArray<hkReal> m_wheelsTorqueRatio;
    bool m_isClutchDelayed;
    hkReal m_clutchDelayStart;

private:
    void setMembers(const Cinfo& cinfo);
};

#endif // CAMPAIGN_LIB_HAVOK_TRANSMISSION_COMPONENT_H
