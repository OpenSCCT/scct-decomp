// spatial_deactivator.cpp -- lets a body rest that has stayed in one place for a while
//
// The names of the classes are in the library's class table, the others are invented.
#include "spatial_deactivator.h"
#include "aabb.h"
#include "cinfo_functions.h"
#include "rigid_body.h"
#include "shapes.h"

// Sets how far a body may move and turn while it rests.
void hkSpatialRigidBodyDeactivator::setDefaults()
{
    m_distance = 0.01f;
    m_turn = 0.005f;
    m_longDistance = 0.1f;
    m_longTurn = 0.2f;
}

// Fills a construction record.
void hkSpatialRigidBodyDeactivator::getCinfo(Cinfo& cinfo) const
{
    cinfo.m_limits.m_distance = m_distance;
    cinfo.m_limits.m_turn = m_turn;
    cinfo.m_limits.m_longDistance = m_longDistance;
    cinfo.m_limits.m_longTurn = m_longTurn;
    cinfo.m_radiusSquared = m_radiusSquared;
}

// Takes the values of a construction record.
void hkSpatialRigidBodyDeactivator::updateFromCinfo(const Cinfo& cinfo)
{
    m_distance = cinfo.m_limits.m_distance;
    m_turn = cinfo.m_limits.m_turn;
    m_longDistance = cinfo.m_limits.m_longDistance;
    m_longTurn = cinfo.m_limits.m_longTurn;
    m_radiusSquared = cinfo.m_radiusSquared;
}

// Forgets where the body was, for it rests nowhere now.
void hkSpatialRigidBodyDeactivator::forgetPlaces()
{
    m_sample.m_position.set(FLT_MAX, FLT_MAX, FLT_MAX, FLT_MAX);
    m_longSample.m_position.set(FLT_MAX, FLT_MAX, FLT_MAX, FLT_MAX);
    m_sample.m_rotation.setIdentity();
    m_longSample.m_rotation.setIdentity();
}

// Whether the body has stayed where it was at the last call that returned false.
hkBool hkSpatialRigidBodyDeactivator::isResting(hkEntity* entity)
{
    const hkMotion* motion = entity->m_motion;
    hkVector4 way;
    way.setSub(m_sample.m_position, motion->getPosition());
    hkVector4View turn;
    turn.setSub(m_sample.m_rotation.m_vector, motion->m_rotation.m_vector);
    if (way.lengthSquared3() < m_distance * m_distance
        && turn.lengthSquared4() * m_radiusSquared < m_turn * m_turn) {
        return true;
    }
    m_sample.m_rotation = entity->getRotation();
    m_sample.m_position = entity->m_motion->getPosition();
    return false;
}

// The same with the limits for a longer time.
hkBool hkSpatialRigidBodyDeactivator::isRestingLong(hkEntity* entity)
{
    const hkMotion* motion = entity->m_motion;
    hkVector4 way;
    way.setSub(m_longSample.m_position, motion->getPosition());
    hkVector4View turn;
    turn.setSub(m_longSample.m_rotation.m_vector, motion->m_rotation.m_vector);
    if (way.lengthSquared3() < m_longDistance * m_longDistance
        && turn.lengthSquared4() * m_radiusSquared < m_longTurn * m_longTurn) {
        return true;
    }
    m_longSample.m_rotation = entity->getRotation();
    m_longSample.m_position = entity->m_motion->getPosition();
    return false;
}

// Measures the shape: half the diagonal of its box stands for the radius.
hkReal hkSpatialRigidBodyDeactivator::setShape(const hkShape* shape)
{
    if (shape) {
        hkAabb box;
        shape->getAabb(hkIdentityTransform, 0.0f, box);
        hkVector4 halfExtents;
        halfExtents.setSub(box.m_max, box.m_min);
        halfExtents.setMul(0.5f);
        m_radiusSquared = halfExtents.lengthSquared3();
    } else {
        m_radiusSquared = -1.0f;
    }
    return m_radiusSquared;
}

// Constructor from the square of the radius.
hkSpatialRigidBodyDeactivator::hkSpatialRigidBodyDeactivator(hkReal radiusSquared)
{
    m_radiusSquared = radiusSquared;
    setDefaults();
    forgetPlaces();
}

// Constructor: measures the shape of the body.
hkSpatialRigidBodyDeactivator::hkSpatialRigidBodyDeactivator(hkRigidBody* body)
{
    setDefaults();
    forgetPlaces();
    setShape(body->m_collidable.m_shape);
}

// Constructor from a construction record.
hkSpatialRigidBodyDeactivator::hkSpatialRigidBodyDeactivator(const Cinfo& cinfo)
{
    m_distance = cinfo.m_limits.m_distance;
    m_turn = cinfo.m_limits.m_turn;
    m_longDistance = cinfo.m_limits.m_longDistance;
    m_longTurn = cinfo.m_limits.m_longTurn;
    forgetPlaces();
    m_radiusSquared = cinfo.m_radiusSquared;
}

template struct hkCinfoFunctionsOf<hkSpatialRigidBodyDeactivator>;
