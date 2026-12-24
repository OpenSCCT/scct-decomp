// wheels_component.h -- hkWheelsComponent, the wheels of a vehicle, and hkDefaultWheels
#ifndef CAMPAIGN_LIB_HAVOK_WHEELS_COMPONENT_H
#define CAMPAIGN_LIB_HAVOK_WHEELS_COMPONENT_H

#include "../hk_math.h"
#include "vehicle_component.h"

class hkRigidBody;
class hkSuspensionComponent;

// The table is at 0x11151cd0. The class description at 0x1131c43c names and places the members of
// Cinfo; the members that are copied from it carry the same names. The other names are invented.
class hkWheelsComponent : public hkSerializable {
public:
    HK_COUNTED_ALLOCATION(HK_USE_VEHICLE)

    struct Cinfo : public hkVehicleComponent::Cinfo {
        Cinfo();

        unsigned int m_wheelCollisionFilterInfo;
        hkArray<int> m_wheelsAxle;
        hkArray<hkReal> m_wheelsRadius;
        hkArray<hkReal> m_wheelsWidth;
        hkArray<hkReal> m_wheelsFriction;
        hkArray<hkReal> m_wheelsViscosityFriction;
        hkArray<hkReal> m_wheelsMaxFriction;
        hkArray<hkReal> m_wheelsForceFeedbackMultiplier;
        hkArray<hkReal> m_wheelsMass;
    };

    // What the vehicle keeps for each wheel.
    struct Wheel {
        Wheel()
        {
            m_contactBody = 0;
            m_isInContact = false;
            m_contactPoint.setZero();
            m_contactNormal.setZero();
            m_spinVelocity = 0.0f;
            m_spinAngle = 0.0f;
            m_skidEnergy = 0.0f;
            unk_9c = 0.0f;
        }

        hkVector4 m_hardpoint;
        hkVector4 m_rayEnd;
        hkVector4 m_contactPoint;
        hkVector4 m_contactNormal;
        hkVector4 m_spinAxisCS;
        hkVector4 m_suspensionDirection;
        hkVector4 m_spinAxis;
        hkQuaternion m_steeringRotation;
        bool m_isInContact;
        hkReal m_mass;
        hkReal m_contactFriction;
        hkReal m_spinVelocity;
        hkReal m_spinAngle;
        hkReal m_skidEnergy;
        hkReal unk_98;
        hkReal unk_9c;
        hkReal unk_a0;
        hkRigidBody* m_contactBody;
        hkBool m_isOnFixedBody;
        hkReal m_forceScale;
        hkReal m_suspensionLength;
        hkReal m_closingSpeed;
    };

    hkWheelsComponent(const Cinfo& cinfo);

    virtual const hkClass* getClass() const;

    const Wheel& getWheel(int i) const { return m_wheels[i]; }
    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);
    void reinitialize(const Cinfo& cinfo);
    // Where a wheel is and how it is turned, for a picture of the vehicle.
    void getWheelTransform(const hkRigidBody* chassis, const hkSuspensionComponent* suspension,
                           int wheel, hkVector4& position, hkQuaternion& rotation) const;

    unsigned int m_wheelCollisionFilterInfo;
    int m_numWheels;
    hkArray<hkReal> m_wheelsRadius;
    hkArray<hkReal> m_wheelsWidth;
    hkArray<hkReal> m_wheelsFriction;
    hkArray<hkReal> m_wheelsViscosityFriction;
    hkArray<hkReal> m_wheelsMaxFriction;
    hkArray<hkReal> m_wheelsForceFeedbackMultiplier;
    hkArray<int> m_wheelsAxle;
    int m_numAxles;
    hkArray<int> m_numWheelsPerAxle;
    hkInplaceArray<Wheel, 4> m_wheels;

private:
    void setMembers(const Cinfo& cinfo);
};

// The wheels without anything of their own. The table is at 0x111517f8, the class description at
// 0x1131c284.
class hkDefaultWheels : public hkWheelsComponent {
public:
    struct Cinfo : public hkWheelsComponent::Cinfo {
    };

    hkDefaultWheels(const Cinfo& cinfo);

    virtual const hkClass* getClass() const;

    const Wheel& getWheel(int i) const { return m_wheels[i]; }
    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);
    void reinitialize(const Cinfo& cinfo);
};

#endif // CAMPAIGN_LIB_HAVOK_WHEELS_COMPONENT_H
