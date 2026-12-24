// suspension_component.h -- hkSuspensionComponent, the springs of a vehicle, and
// hkDefaultSuspension
#ifndef CAMPAIGN_LIB_HAVOK_SUSPENSION_COMPONENT_H
#define CAMPAIGN_LIB_HAVOK_SUSPENSION_COMPONENT_H

#include "vehicle_component.h"

// The table is at 0x11151c58. The class description at 0x1131c34c names the members of Cinfo, the
// other names are invented.
class hkSuspensionComponent : public hkVehicleComponent {
public:
    struct Cinfo : public hkVehicleComponent::Cinfo {
        Cinfo();

        hkArray<hkVector4> m_wheelsHardpointCS;
        hkArray<hkVector4> m_wheelsDirectionCS;
        hkArray<hkReal> m_wheelsLength;
    };

    hkSuspensionComponent(const Cinfo& cinfo);

    virtual const hkClass* getClass() const;

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);
    void reinitialize(const Cinfo& cinfo);

    int m_numWheels;
    hkArray<hkVector4> m_wheelsHardpointCS;
    hkArray<hkVector4> m_wheelsDirectionCS;
    hkArray<hkReal> m_wheelsLength;
    hkArray<hkReal> m_wheelsForce;

private:
    void setMembers(const Cinfo& cinfo);
};

// The table is at 0x11151590. The class description at 0x1131c16c names the members.
class hkDefaultSuspension : public hkSuspensionComponent {
public:
    struct Cinfo : public hkSuspensionComponent::Cinfo {
        Cinfo();

        hkArray<hkReal> m_wheelsStrength;
        hkArray<hkReal> m_wheelsDampingCompression;
        hkArray<hkReal> m_wheelsDampingRelaxation;
    };

    hkDefaultSuspension(const Cinfo& cinfo);

    virtual const hkClass* getClass() const;
    virtual void update(const hkVehicleStepInfo& stepInfo);

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);
    void reinitialize(const Cinfo& cinfo);

    int m_numSprings;
    hkArray<hkReal> m_wheelsStrength;
    hkArray<hkReal> m_wheelsDampingCompression;
    hkArray<hkReal> m_wheelsDampingRelaxation;

private:
    void setMembers(const Cinfo& cinfo);
};

#endif // CAMPAIGN_LIB_HAVOK_SUSPENSION_COMPONENT_H
