// raycast_vehicle.h -- hkRaycastVehicle, a vehicle that finds the ground under each wheel with a
// ray
#ifndef CAMPAIGN_LIB_HAVOK_RAYCAST_VEHICLE_H
#define CAMPAIGN_LIB_HAVOK_RAYCAST_VEHICLE_H

#include "../aabb_phantom.h"
#include "../hk_world.h"
#include "vehicle.h"

// Something outside the vehicle that steers it. The name comes from the class description at
// 0x1131c324.
class hkExternalVehicleController : public hkSerializable {
public:
    virtual const hkClass* getClass() const;
    virtual void update(const hkVehicleStepInfo& stepInfo, hkHavokVehicle* vehicle) = 0;
};

// What the friction of an axle remembers from one step to the next. The names are invented.
struct hkAxleFrictionStatus {
    hkAxleFrictionStatus()
    {
        unk_10 = 0.0f;
        unk_00 = 0.0f;
        unk_04 = 0.0f;
        unk_08 = 0.0f;
        unk_14 = 0.0f;
        unk_18 = 0.0f;
    }

    hkReal unk_00;
    hkReal unk_04;
    hkReal unk_08;
    hkReal unk_0c;
    hkReal unk_10;
    hkReal unk_14;
    hkReal unk_18;
};

// What the wheels of an axle do in this step, summed up for the friction. The names are invented.
struct hkAxleFrictionForces {
    void clear(); // 0x59ca50

    hkVector4 m_contactPoint;
    hkVector4 m_sideDirection;
    hkVector4 m_forwardDirection;
    const void* unk_30;
    const void* unk_34;
    hkReal m_friction;
    hkReal m_viscosityFriction;
    hkReal m_maxFriction;
    hkReal m_suspensionForce;
    hkReal m_forwardForce;
    hkBool m_isBlocked;
};

struct hkVehicleFrictionStatus {
    hkAxleFrictionStatus m_axles[2];
};

// The numbers of the chassis and its two axles that the friction needs. The names are invented.
struct hkVehicleFrictionInfo {
    hkVector4 m_axleContactPoints[2];
    hkVector4 m_centerOfMass;
    hkVector4 m_rightAxis;
    hkVector4 m_forwardAxis;
    hkVector4 m_upAxis;
    hkRotation m_invInertia;
    hkReal m_invMass;
    hkReal m_axleMasses[2];
    hkReal m_axleWheelRadii[2];
    hkReal m_frictionEqualizer;
};

// The friction of the two axles, prepared for the solver.
struct hkVehicleFrictionDescription {
    int unk_00[52];
};

// Prepares the friction for the solver (0x7170e0). The name is invented.
void hkInitVehicleFriction(const hkVehicleFrictionInfo& info,
                           hkVehicleFrictionDescription& description);

// The body to which a part of the collision detection belongs, or none.
hkRigidBody* hkGetRigidBody(const hkCollidable* collidable);

// Keeps the vehicle's own body out of its phantom (table at 0x11151560). The name is invented.
class hkVehicleChassisListener : public hkPhantomListener {
public:
    hkVehicleChassisListener() : m_chassis(0) {}

    virtual void collidableAdded(hkPhantomEvent& event);
    virtual void collidableRemoved(hkPhantomEvent& event);

    const hkCollidable* m_chassis;
};

// The table is at 0x11151568. The class description at 0x1131c144 names and places the members of
// Cinfo; the members that are copied from it carry the same names. The other names are invented.
class hkRaycastVehicle : public hkHavokVehicle {
public:
    struct Cinfo : public hkHavokVehicle::Cinfo {
        Cinfo();

        hkReal m_frictionEqualizer;
        hkReal m_torqueRollFactor;
        hkReal m_torquePitchFactor;
        hkReal m_torqueYawFactor;
        hkReal m_extraTorqueFactor;
        hkReal m_maxVelocityForPositionalFriction;
        hkReal m_normalClippingAngle;
        hkReal m_chassisUnitInertiaYaw;
        hkReal m_chassisUnitInertiaRoll;
        hkReal m_chassisUnitInertiaPitch;
        hkArray<hkExternalVehicleController*> m_externalVehicleControllers;
    };

    hkRaycastVehicle(const Cinfo& cinfo);
    virtual ~hkRaycastVehicle();

    virtual const hkClass* getClass() const;
    virtual void updateWheels(const hkVehicleStepInfo& stepInfo);
    virtual void applyForces(const hkVehicleStepInfo& stepInfo);
    // The box around all wheels.
    virtual void getAabb(hkAabb& aabb) const;
    virtual void castRay(int wheel, hkRayCastOutput& output) const;
    // A place for a game to change the friction of the ground under a wheel.
    virtual void adjustFriction(hkWheelsComponent::Wheel& wheel, const hkRayCastOutput& output,
                                hkReal& friction);

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);
    void prepare(const Cinfo& cinfo);
    void reinitialize(const Cinfo& cinfo);

    hkWorld* m_world;
    hkAabbPhantom* m_phantom;
    hkVehicleChassisListener m_chassisListener;
    unsigned int m_wheelCollisionFilterInfo;
    hkVehicleFrictionDescription m_frictionDescription;
    hkVehicleFrictionStatus m_frictionStatus;
    hkReal m_normalClippingAngle;
    hkVector4 m_chassisInvInertia;
    hkVector4 m_torqueFactors;
    hkArray<hkExternalVehicleController*> m_externalVehicleControllers;
    hkReal m_torqueRollFactor;
    hkReal m_torquePitchFactor;
    hkReal m_torqueYawFactor;
    hkReal m_extraTorqueFactor;
    hkReal m_maxVelocityForPositionalFriction;
    hkReal m_chassisUnitInertiaYaw;
    hkReal m_chassisUnitInertiaRoll;
    hkReal m_chassisUnitInertiaPitch;
    hkReal m_frictionEqualizer;

private:
    void updatePhantom();
    void setMembers(const Cinfo& cinfo);
};

#endif // CAMPAIGN_LIB_HAVOK_RAYCAST_VEHICLE_H
