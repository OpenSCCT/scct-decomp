// aerodynamics_component.h -- hkAerodynamicsComponent, the forces of the air on a vehicle, and
// hkDefaultAerodynamics
#ifndef CAMPAIGN_LIB_HAVOK_AERODYNAMICS_COMPONENT_H
#define CAMPAIGN_LIB_HAVOK_AERODYNAMICS_COMPONENT_H

#include "vehicle_component.h"

// The table is at 0x11151c70, the class description at 0x1131c374. The names of the members are
// invented.
class hkAerodynamicsComponent : public hkVehicleComponent {
public:
    struct Cinfo : public hkVehicleComponent::Cinfo {
        Cinfo();
    };

    hkAerodynamicsComponent(const Cinfo& cinfo);

    virtual const hkClass* getClass() const;

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);
    void reinitialize(const Cinfo& cinfo);

    hkVector4 m_force;
    hkVector4 m_torque;

private:
    void setMembers(const Cinfo& cinfo);
};

// The table is at 0x11151640. The class description at 0x1131c194 names the members.
class hkDefaultAerodynamics : public hkAerodynamicsComponent {
public:
    struct Cinfo : public hkAerodynamicsComponent::Cinfo {
        Cinfo();

        hkReal m_airDensity;
        hkReal m_frontalArea;
        hkReal m_dragCoefficient;
        hkReal m_liftCoefficient;
        hkVector4 m_extraGravityws;
    };

    hkDefaultAerodynamics(const Cinfo& cinfo);

    virtual const hkClass* getClass() const;
    virtual void update(const hkVehicleStepInfo& stepInfo);

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);
    void reinitialize(const Cinfo& cinfo);

    hkReal getDrag(hkReal forwardSpeed) const;
    hkReal getLift(hkReal forwardSpeed) const;

    hkReal m_airDensity;
    hkReal m_frontalArea;
    hkReal m_dragCoefficient;
    hkReal m_liftCoefficient;
    hkVector4 m_extraGravityws;

private:
    void setMembers(const Cinfo& cinfo);
};

#endif // CAMPAIGN_LIB_HAVOK_AERODYNAMICS_COMPONENT_H
