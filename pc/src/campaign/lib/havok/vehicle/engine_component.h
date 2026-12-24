// engine_component.h -- hkEngineComponent, the engine of a vehicle, and hkDefaultEngine
#ifndef CAMPAIGN_LIB_HAVOK_ENGINE_COMPONENT_H
#define CAMPAIGN_LIB_HAVOK_ENGINE_COMPONENT_H

#include "vehicle_component.h"

// The table is at 0x11151760, the class description at 0x1131c3ec. The names of the members are
// invented.
class hkEngineComponent : public hkVehicleComponent {
public:
    struct Cinfo : public hkVehicleComponent::Cinfo {
        Cinfo();
    };

    hkEngineComponent(const Cinfo& cinfo);

    virtual const hkClass* getClass() const;

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);

    hkReal m_outputTorque;
    hkReal m_rpm;
};

// The table is at 0x1115178c. The class description at 0x1131c20c names the members.
class hkDefaultEngine : public hkEngineComponent {
public:
    struct Cinfo : public hkEngineComponent::Cinfo {
        Cinfo();

        hkReal m_minRPM;
        hkReal m_optRPM;
        hkReal m_maxRPM;
        hkReal m_torque;
        hkReal m_torqueFactorAtMinRPM;
        hkReal m_torqueFactorAtMaxRPM;
        hkReal m_resistanceFactorAtMinRPM;
        hkReal m_resistanceFactorAtOptRPM;
        hkReal m_resistanceFactorAtMaxRPM;
        hkReal m_clutchSlipRPM;
    };

    hkDefaultEngine(const Cinfo& cinfo);

    virtual const hkClass* getClass() const;
    virtual void update(const hkVehicleStepInfo& stepInfo);

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);
    void reinitialize(const Cinfo& cinfo);

    hkReal getRPM() const;
    hkReal getTorque() const;

    hkReal m_minRPM;
    hkReal m_optRPM;
    hkReal m_maxRPM;
    hkReal m_torque;
    hkReal m_torqueFactorAtMinRPM;
    hkReal m_torqueFactorAtMaxRPM;
    hkReal m_resistanceFactorAtMinRPM;
    hkReal m_resistanceFactorAtOptRPM;
    hkReal m_resistanceFactorAtMaxRPM;
    hkReal m_clutchSlipRPM;

private:
    void setMembers(const Cinfo& cinfo);
};

#endif // CAMPAIGN_LIB_HAVOK_ENGINE_COMPONENT_H
