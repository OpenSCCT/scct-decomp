// rigid_body.cpp -- hkRigidBody, a body that keeps its shape
//
// The names are invented apart from those of the classes.
#include "rigid_body.h"

#include "aabb.h"
#include "hk_stack_array.h"
#include "hk_world.h"

hkMotion::hkMotion(const hkVector4& position, const hkQuaternion& rotation)
{
    unk_08 = 0;
    m_linearVelocity.setZero();
    m_angularVelocity.setZero();
    m_centerOfMassLocal.setZero();
    m_objectRadius = 1.0f;
    m_linearDamping = 0.0f;
    m_angularDamping = 0.0f;
    m_centerOfMassLocal.setZero();
    m_state.m_centerBefore = position;
    m_state.m_centerBefore(3) = 0.0f;
    m_state.m_centerAfter = position;
    m_state.m_transform.m_translation = position;
    m_rotation = rotation;
    m_state.m_transform.m_rotation.set(rotation);
    m_state.m_centerAfter(3) = 0.0f;
}

hkSphereMotion::hkSphereMotion(const hkVector4& position, const hkQuaternion& rotation) : hkMotion(position, rotation)
{
    m_force.set(0.0f, 0.0f, 0.0f);
    m_torque.set(0.0f, 0.0f, 0.0f);
    m_stepLinearVelocity.set(0.0f, 0.0f, 0.0f);
    m_stepAngularVelocity.set(0.0f, 0.0f, 0.0f);
}

hkStabilizedSphereMotion::hkStabilizedSphereMotion(const hkVector4& position, const hkQuaternion& rotation)
    : hkSphereMotion(position, rotation)
{
}

// Makes a motion of a type.
static hkMotion* createMotion(const hkVector4& position, const hkQuaternion& rotation, int type, hkReal mass,
                              const hkMatrix3& inertia, const hkVector4& centerOfMass)
{
    hkMotion* motion;
    switch (type) {
    case hkMotion::TYPE_SPHERE:
        motion = new hkSphereMotion(position, rotation);
        break;
    case hkMotion::TYPE_BOX:
        motion = new hkBoxMotion(position, rotation);
        break;
    case hkMotion::TYPE_STABILIZED_SPHERE:
        motion = new hkStabilizedSphereMotion(position, rotation);
        break;
    case hkMotion::TYPE_STABILIZED_BOX:
        motion = new hkStabilizedBoxMotion(position, rotation);
        break;
    case hkMotion::TYPE_DYNAMIC: {
        hkReal inertiaX = inertia(0, 0);
        hkReal inertiaY = inertia(1, 1);
        hkReal inertiaZ = inertia(2, 2);
        hkReal difference = hkMath::fabs(inertiaX - inertiaY) + hkMath::fabs(inertiaY - inertiaZ)
            + hkMath::fabs(inertiaX - inertiaZ);
        if (difference < 0.1f * (inertiaX + inertiaY + inertiaZ)) {
            motion = new hkSphereMotion(position, rotation);
        } else {
            motion = new hkBoxMotion(position, rotation);
        }
        break;
    }
    case hkMotion::TYPE_KEYFRAMED:
        motion = new hkKeyframedMotion(position, rotation);
        break;
    default:
        motion = new hkFixedMotion(position, rotation);
        break;
    }
    if (type != hkMotion::TYPE_KEYFRAMED) {
        motion->setInertiaLocal(inertia);
        motion->setCenterOfMassLocal(centerOfMass);
        motion->setMass(mass);
    }
    return motion;
}

// The body owns its motion, and the one that a keyframed or fixed motion has put aside.
hkRigidBody::~hkRigidBody()
{
    hkMotion* motion = m_motion;
    if (m_motion->getType() == hkMotion::TYPE_KEYFRAMED) {
        delete static_cast<hkKeyframedMotion*>(motion)->getSavedMotion();
    }
    if (m_motion->getType() == hkMotion::TYPE_FIXED) {
        delete static_cast<hkKeyframedMotion*>(motion)->getSavedMotion();
    }
    delete motion;
}

// Copies what the body is made of.
void hkRigidBody::getCinfo(hkRigidBodyCinfo& info) const
{
    hkEntity::getCinfo(info);
    info.m_position = m_motion->m_state.m_transform.m_translation;
    info.m_rotation = m_motion->m_rotation;
    info.m_linearVelocity = m_motion->m_linearVelocity;
    info.m_angularVelocity = m_motion->m_angularVelocity;
    info.m_motionType = (char)m_motion->getType();
    m_motion->getInertiaLocal(info.m_inertia);
    info.m_mass = m_motion->getMass();
    info.m_centerOfMass = m_motion->m_centerOfMassLocal;
    info.m_friction = m_material.m_friction;
    info.m_linearDamping = m_motion->m_linearDamping;
    info.m_angularDamping = m_motion->m_angularDamping;
    info.m_restitution = m_material.m_restitution;
    info.m_deactivatorType = (char)(getDeactivator() ? getDeactivator()->getType() : hkRigidBodyDeactivator::TYPE_FAKE);
}

// Gives the body another object that watches whether it rests.
void hkRigidBody::setDeactivatorType(int type)
{
    if (m_deactivator && m_deactivator->getType() == type) {
        return;
    }
    switch (type) {
    case hkRigidBodyDeactivator::TYPE_SPATIAL: {
        hkSpatialRigidBodyDeactivator* deactivator = new hkSpatialRigidBodyDeactivator(this);
        setDeactivator(deactivator);
        deactivator->removeReference();
        break;
    }
    case hkRigidBodyDeactivator::TYPE_FAKE:
        setDeactivator(hkFakeRigidBodyDeactivator::getInstance());
        break;
    }
}

// Measures how far the shape reaches from the centre of mass.
void hkRigidBody::updateObjectRadius()
{
    hkAabb box;
    m_collidable.m_shape->getAabb(hkIdentityTransform, 0.0f, box);
    hkVector4 halfSize;
    halfSize.setSub(box.m_max, box.m_min);
    hkVector4 center;
    center.setAdd(box.m_max, box.m_min);
    center.setMul(0.5f);
    center.sub3(m_motion->m_centerOfMassLocal);
    m_motion->m_objectRadius = center.length3() + halfSize.length3() * 0.5f;
}

// Lets the deactivator measure the shape.
void hkRigidBody::updateDeactivator()
{
    if (m_collidable.m_shape && getDeactivator()
        && getDeactivator()->getType() == hkRigidBodyDeactivator::TYPE_SPATIAL) {
        static_cast<hkSpatialRigidBodyDeactivator*>(getDeactivator())->setShape(m_collidable.m_shape);
    }
}

hkRigidBody::hkRigidBody(const hkRigidBodyCinfo& info) : hkEntity(info)
{
    if (info.m_motionType == hkMotion::TYPE_FIXED) {
        m_isFixed = true;
        m_motion = new hkFixedMotion(info.m_position, info.m_rotation);
        m_collidable.m_motion = &m_motion->m_state;
    } else {
        m_motion = createMotion(info.m_position, info.m_rotation, info.m_motionType, info.m_mass, info.m_inertia,
                                info.m_centerOfMass);
        setLinearVelocity(info.m_linearVelocity);
        setAngularVelocity(info.m_angularVelocity);
        m_motion->m_linearDamping = info.m_linearDamping;
        m_motion->m_angularDamping = info.m_angularDamping;
        m_collidable.m_motion = &m_motion->m_state;
        setDeactivatorType(info.m_deactivatorType);
        if (m_collidable.m_shape) {
            updateObjectRadius();
        }
    }
    m_material.m_friction = info.m_friction;
    m_material.m_restitution = info.m_restitution;
}

// Not exact yet; createMotion above has its form only with both of its callers.
// Exchanges the motion. A keyframed or fixed body puts its old motion aside and has it back when it is free again.
void hkRigidBody::setMotionType(int type)
{
    int oldType = m_motion->getType();
    if (oldType == type) {
        return;
    }
    bool isFree = type != hkMotion::TYPE_FIXED && type != hkMotion::TYPE_KEYFRAMED;
    bool wasFree = oldType != hkMotion::TYPE_FIXED && oldType != hkMotion::TYPE_KEYFRAMED;
    if (isFree && !wasFree && static_cast<hkKeyframedMotion*>(m_motion)->getSavedMotion() == 0) {
        return;
    }
    hkWorld* world = m_world;
    hkStackArray<hkConstraint*> constraints(16);
    if (world) {
        if (oldType == hkMotion::TYPE_FIXED) {
            world->removeFixedEntity(this, constraints);
        }
        if (type == hkMotion::TYPE_FIXED) {
            world->removeMovingEntity(this);
        }
    }
    if (isFree) {
        if (wasFree) {
            if (type != hkMotion::TYPE_DYNAMIC) {
                hkMotion* oldMotion = m_motion;
                hkMatrix3 inertia;
                oldMotion->getInertiaLocal(inertia);
                hkMotion* motion = createMotion(oldMotion->m_state.m_transform.m_translation, oldMotion->m_rotation, type,
                                                oldMotion->getMass(), inertia, oldMotion->m_centerOfMassLocal);
                oldMotion->copyTo(*motion);
                motion->m_linearDamping = oldMotion->m_linearDamping;
                motion->m_angularDamping = oldMotion->m_angularDamping;
                m_motion = motion;
                delete oldMotion;
            }
        } else {
            hkKeyframedMotion* oldMotion = static_cast<hkKeyframedMotion*>(m_motion);
            m_motion = oldMotion->getSavedMotion();
            if (m_motion->getType() != type && type != hkMotion::TYPE_DYNAMIC) {
                hkMotion* savedMotion = m_motion;
                hkMatrix3 inertia;
                savedMotion->getInertiaLocal(inertia);
                hkMotion* motion = createMotion(savedMotion->m_state.m_transform.m_translation, savedMotion->m_rotation,
                                                type, savedMotion->getMass(), inertia, savedMotion->m_centerOfMassLocal);
                motion->m_linearDamping = savedMotion->m_linearDamping;
                motion->m_angularDamping = savedMotion->m_angularDamping;
                m_motion = motion;
                delete savedMotion;
            }
            oldMotion->copyTo(*m_motion);
            oldMotion->setSavedMotion(0);
            delete oldMotion;
        }
    } else {
        hkKeyframedMotion* motion;
        if (type == hkMotion::TYPE_FIXED) {
            motion = new hkFixedMotion(m_motion->m_state.m_transform.m_translation, m_motion->m_rotation);
        } else {
            motion = new hkKeyframedMotion(m_motion->m_state.m_transform.m_translation, m_motion->m_rotation);
        }
        if (wasFree) {
            motion->setSavedMotion(m_motion);
            m_motion = motion;
        } else {
            hkKeyframedMotion* oldMotion = static_cast<hkKeyframedMotion*>(m_motion);
            if (oldMotion->getSavedMotion()) {
                oldMotion->copyTo(*oldMotion->getSavedMotion());
                motion->setSavedMotion(oldMotion->getSavedMotion());
            }
            m_motion = motion;
            delete oldMotion;
        }
    }
    m_collidable.m_motion = &m_motion->m_state;
    m_isFixed = type == hkMotion::TYPE_FIXED;
    if (world) {
        if (oldType == hkMotion::TYPE_FIXED) {
            world->insertMovingEntity(this, constraints);
        }
        if (type == hkMotion::TYPE_FIXED) {
            world->insertEntityAgain(this);
        }
    }
}

// Takes the values that may change apart from those of the entity.
void hkRigidBody::updateMotionFromCinfo(const hkRigidBodyCinfo& info)
{
    setMotionType(info.m_motionType);
    if (m_motion->getType() != hkMotion::TYPE_FIXED) {
        setLinearVelocity(info.m_linearVelocity);
        setAngularVelocity(info.m_angularVelocity);
        if (m_motion->getType() != hkMotion::TYPE_KEYFRAMED) {
            m_motion->setInertiaLocal(info.m_inertia);
            m_motion->setCenterOfMassLocal(info.m_centerOfMass);
            m_motion->setMass(info.m_mass);
        }
        m_motion->m_linearDamping = info.m_linearDamping;
        m_motion->m_angularDamping = info.m_angularDamping;
        if (getDeactivator() == 0 || !getDeactivator()->isOfType(info.m_deactivatorType)) {
            setDeactivatorType(info.m_deactivatorType);
        }
    }
    m_material.m_friction = info.m_friction;
    m_material.m_restitution = info.m_restitution;
}

hkRigidBodyCinfo::hkRigidBodyCinfo()
{
    m_position.setZero();
    m_rotation.setIdentity();
    m_linearVelocity.setZero();
    m_angularVelocity.setZero();
    m_inertia.setIdentity();
    m_centerOfMass.setZero();
    m_linearDamping = 0.0f;
    m_mass = 1.0f;
    m_angularDamping = 0.05f;
    m_friction = 0.5f;
    m_restitution = 0.4f;
    m_motionType = hkMotion::TYPE_DYNAMIC;
    m_deactivatorType = hkRigidBodyDeactivator::TYPE_SPATIAL;
}
