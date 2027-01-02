// rigid_body_accessors.cpp -- short members of hkRigidBody, hkMotion and hkMaterial that give or set a single thing
//
// The names in this file are invented.
#include "world/world_accessors.h"

// How fast the body slows down.
hkReal hkMotionAccess::getLinearDamping() const
{
    return m_linearDamping;
}

// The inverse of the mass, which is 0 for a body that nothing moves.
hkReal hkMotionAccess::getInverseMass() const
{
    return m_centerOfMassLocal(3);
}

// Sets the mass of the body.
void hkRigidBodyAccess::setMass(hkReal mass)
{
    m_motion->setMass(mass);
}

// The inertia of the body in its own space.
void hkRigidBodyAccess::getInertiaLocal(hkMatrix3& inertia) const
{
    m_motion->getInertiaLocal(inertia);
}

// Sets the inertia of the body in its own space.
void hkRigidBodyAccess::setInertiaLocal(const hkMatrix3& inertia)
{
    m_motion->setInertiaLocal(inertia);
}

// The centre of mass in the space of the body.
const hkVector4& hkRigidBodyAccess::getCenterOfMassLocal() const
{
    return m_motion->m_centerOfMassLocal;
}

// How fast the body slows down.
hkReal hkRigidBodyAccess::getLinearDamping() const
{
    return m_motion->m_linearDamping;
}

// How fast the turning of the body slows down.
hkReal hkRigidBodyAccess::getAngularDamping() const
{
    return m_motion->m_angularDamping;
}

// Sets how fast the body slows down.
void hkRigidBodyAccess::setLinearDamping(hkReal damping)
{
    m_motion->m_linearDamping = damping;
}

// Sets how fast the turning of the body slows down.
void hkRigidBodyAccess::setAngularDamping(hkReal damping)
{
    m_motion->m_angularDamping = damping;
}

// The friction of a material.
hkReal hkMaterialAccess::getFriction() const
{
    return m_friction;
}

// How much of its speed a body keeps when it bounces off.
hkReal hkMaterialAccess::getRestitution() const
{
    return m_restitution;
}

// What the body is made of.
hkMaterial& hkEntityAccess::getMaterial()
{
    return m_material;
}

// The same for a body that stays as it is.
const hkMaterial& hkEntityAccess::getMaterial() const
{
    return m_material;
}
