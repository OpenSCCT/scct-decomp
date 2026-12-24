// raycast_vehicle.cpp -- hkRaycastVehicle: finds the ground under each wheel with a ray
#include "../cinfo_functions.h"
#include "raycast_vehicle.h"
#include "vehicle_classes.h"

// hkRaycastVehicle::getClass: the class description.
const hkClass* hkRaycastVehicle::getClass() const
{
    return &hkRaycastVehicleClass;
}

// hkRaycastVehicle::Cinfo::Cinfo: the values a new construction record has, no parts and a body
// with a unit inertia.
hkRaycastVehicle::Cinfo::Cinfo()
{
    m_frictionEqualizer = 0.0f;
    m_torqueRollFactor = 0.0f;
    m_torquePitchFactor = 0.0f;
    m_torqueYawFactor = 1.0f;
    m_extraTorqueFactor = 0.0f;
    m_maxVelocityForPositionalFriction = 10.0f;
    m_normalClippingAngle = 0.1f;
    m_chassisUnitInertiaYaw = 1.0f;
    m_chassisUnitInertiaRoll = 1.0f;
    m_chassisUnitInertiaPitch = 1.0f;
}

// The functions of hkRaycastVehicle in its class description.
template struct hkCinfoFunctionsOf<hkRaycastVehicle>;

// hkExternalVehicleController::getClass: the class description.
const hkClass* hkExternalVehicleController::getClass() const
{
    return &hkExternalVehicleControllerClass;
}

// hkRayCastOutput::hkRayCastOutput: no hit yet. The name is invented.
hkRayCastOutput::hkRayCastOutput() : m_hitFraction(1.0f), m_collidable(0) {}

// hkRayCastOutput::hasHit: did the ray meet anything? The name is invented.
hkBool hkRayCastOutput::hasHit() const
{
    return m_collidable != 0;
}

// hkGetRigidBody: the body of a collidable, or none when it belongs to a phantom. The name is
// invented.
hkRigidBody* hkGetRigidBody(const hkCollidable* collidable)
{
    return collidable->getRigidBody();
}

// hkAxleFrictionForces::clear: no forces yet. The name is invented.
void hkAxleFrictionForces::clear()
{
    m_contactPoint.setZero();
    m_sideDirection.setZero();
    m_forwardDirection.setZero();
    m_friction = 0.0f;
    m_viscosityFriction = 0.0f;
    m_maxFriction = 0.0f;
    m_suspensionForce = 0.0f;
    m_forwardForce = 0.0f;
    m_isBlocked = false;
    unk_30 = 0;
    unk_34 = 0;
}

// hkRaycastVehicle::getCinfo: fills a construction record with the values of the vehicle. The
// controllers stay out. The name comes from the class description.
void hkRaycastVehicle::getCinfo(Cinfo& cinfo) const
{
    hkHavokVehicle::getCinfo(cinfo);
    cinfo.m_frictionEqualizer = m_frictionEqualizer;
    cinfo.m_torqueRollFactor = m_torqueRollFactor;
    cinfo.m_torquePitchFactor = m_torquePitchFactor;
    cinfo.m_torqueYawFactor = m_torqueYawFactor;
    cinfo.m_extraTorqueFactor = m_extraTorqueFactor;
    cinfo.m_maxVelocityForPositionalFriction = m_maxVelocityForPositionalFriction;
    cinfo.m_chassisUnitInertiaYaw = m_chassisUnitInertiaYaw;
    cinfo.m_chassisUnitInertiaRoll = m_chassisUnitInertiaRoll;
    cinfo.m_chassisUnitInertiaPitch = m_chassisUnitInertiaPitch;
    cinfo.m_normalClippingAngle = m_normalClippingAngle;
}

// hkRaycastVehicle::adjustFriction: the vehicle itself takes the friction of the ground as it is.
// The name is invented.
void hkRaycastVehicle::adjustFriction(hkWheelsComponent::Wheel&, const hkRayCastOutput&, hkReal&)
{
}

// hkVehicleChassisListener::collidableAdded: keeps the vehicle's own body out. The name is
// invented.
void hkVehicleChassisListener::collidableAdded(hkPhantomEvent& event)
{
    if (event.m_collidable == m_chassis) {
        event.m_isRejected = 1;
    }
}

// hkVehicleChassisListener::collidableRemoved: there is nothing to do. The name is invented.
void hkVehicleChassisListener::collidableRemoved(hkPhantomEvent&)
{
}

// hkRaycastVehicle::prepare: takes over only what this class adds to its base class. The name is
// invented.
void hkRaycastVehicle::prepare(const Cinfo& cinfo)
{
    setMembers(cinfo);
}

// hkRaycastVehicle::reinitialize: the same as updateFromCinfo under a second name. The name is
// invented.
void hkRaycastVehicle::reinitialize(const Cinfo& cinfo)
{
    hkHavokVehicle::setMembers(cinfo);
    setMembers(cinfo);
}

// hkRaycastVehicle::getAabb: the box around the rays of all wheels. The name is invented.
void hkRaycastVehicle::getAabb(hkAabb& aabb) const
{
    aabb.m_min.setMin(getWheel(0).m_hardpoint, getWheel(0).m_rayEnd);
    aabb.m_max.setMax(getWheel(0).m_hardpoint, getWheel(0).m_rayEnd);
    const hkWheelsComponent* wheels = m_wheels;
    for (int i = 1; i < wheels->m_numWheels; ++i) {
        const hkWheelsComponent::Wheel& wheel = getWheel(i);
        aabb.m_min.setMin(aabb.m_min, wheel.m_rayEnd);
        aabb.m_min.setMin(aabb.m_min, wheel.m_hardpoint);
        aabb.m_max.setMax(aabb.m_max, wheel.m_rayEnd);
        aabb.m_max.setMax(aabb.m_max, wheel.m_hardpoint);
    }
}

// hkRaycastVehicle::castRay: looks for the ground under one wheel. The name is invented.
void hkRaycastVehicle::castRay(int wheel, hkRayCastOutput& output) const
{
    const hkWheelsComponent::Wheel& ray = getWheel(wheel);
    hkRayCastInput input;
    input.m_from = ray.m_hardpoint;
    input.m_to = ray.m_rayEnd;
    input.m_usesFilter = true;
    input.m_collisionFilterInfo = m_wheelCollisionFilterInfo;
    m_phantom->castRay(input, output);
}

// hkRaycastVehicle::hkRaycastVehicle: a vehicle of the parts given, with the controllers given.
hkRaycastVehicle::hkRaycastVehicle(const Cinfo& cinfo) : hkHavokVehicle(cinfo), m_phantom(0)
{
    setMembers(cinfo);
    m_externalVehicleControllers.setSize(cinfo.m_externalVehicleControllers.m_size);
    for (int i = 0; i < cinfo.m_externalVehicleControllers.m_size; ++i) {
        m_externalVehicleControllers[i] = cinfo.m_externalVehicleControllers[i];
    }
    m_wheelCollisionFilterInfo = cinfo.m_wheels->m_wheelCollisionFilterInfo;
    m_chassisMotionState->addReference();
}

// hkRaycastVehicle::~hkRaycastVehicle: takes the phantom out of the world and lets go of the body
// and the controllers.
hkRaycastVehicle::~hkRaycastVehicle()
{
    if (m_phantom) {
        if (m_phantom->m_world) {
            m_world->removePhantom(m_phantom);
        }
        m_phantom->removeListener(&m_chassisListener);
        m_phantom->removeReference();
    }
    m_chassisMotionState->removeReference();
    if (m_externalVehicleControllers.m_size) {
        for (int i = 0; i < m_externalVehicleControllers.m_size; ++i) {
            m_externalVehicleControllers[i]->removeReference();
        }
    }
}
