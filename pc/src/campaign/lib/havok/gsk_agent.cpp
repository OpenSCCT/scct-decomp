// gsk_agent.cpp -- the contacts of two convex shapes
//
// "TtGsk" is a timer text in retail. The names of the classes and their members are invented.
#include "gsk_agent.h"
#include "collision_dispatcher.h"
#include "timer_stream.h"

// Takes corners to begin with.
__forceinline void hkInitGskCache(hkGskCache& cache, const hkShape* shapeA, const hkShape* shapeB,
                                  const hkTransform& transform)
{
    if (shapeB->getType() == HK_SHAPE_TRIANGLE) {
        cache.init(static_cast<const hkConvexShape*>(shapeA), static_cast<const hkTriangleShape*>(shapeB), transform);
    } else {
        cache.init(static_cast<const hkConvexShape*>(shapeA), static_cast<const hkConvexShape*>(shapeB), transform);
    }
}

// Starts without points.
hkGskAgent::hkGskAgent(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB, hkContactManager* manager)
    : hkCollisionAgent(manager)
{
    const hkShape* shapeA = bodyA.m_shape;
    const hkShape* shapeB = bodyB.m_shape;
    hkTransform transform;
    transform.setMulInverseMul(bodyA.m_motion->m_transform, bodyB.m_motion->m_transform);
    hkInitGskCache(m_cache, shapeA, shapeB, transform);
    m_numPoints = 0;
    m_separatingAxis(3) = -1.0f;
}

// Makes an agent.
hkCollisionAgent* hkGskAgent::create(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                     const hkCollisionInput&, hkContactManager* manager)
{
    return new hkGskAgent(bodyA, bodyB, manager);
}

// Forgets the points and deletes the agent.
void hkGskAgent::cleanup()
{
    hkRemoveManifoldPoints(m_points, m_numPoints, m_manager);
    delete this;
}

// Tells the collector when the shapes meet.
void hkGskAgent::getPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                 const hkCollisionInput&, hkPenetrationCollector& collector)
{
    HK_TIMER_BEGIN("Gsk");
    const hkConvexShape* shapeA = static_cast<const hkConvexShape*>(bodyA.m_shape);
    const hkConvexShape* shapeB = static_cast<const hkConvexShape*>(bodyB.m_shape);
    hkTransform transform;
    transform.setMulInverseMul(bodyA.m_motion->m_transform, bodyB.m_motion->m_transform);
    hkGskMachine machine;
    machine.m_onlySeparation = true;
    hkVector4 axis;
    int meets = machine.findSeparatingAxis(shapeA, shapeB, transform, m_cache, axis);
    HK_TIMER_END();
    if (meets == 0) {
        if (axis.w - shapeA->m_radius - shapeB->m_radius < 0.0f) {
            collector.addPair(bodyA, bodyB);
        }
    } else {
        collector.addPair(bodyA, bodyB);
    }
}

// The same without an agent.
void hkGskAgent::findPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                  const hkCollisionInput&, hkPenetrationCollector& collector)
{
    HK_TIMER_BEGIN("Gsk");
    const hkConvexShape* shapeA = static_cast<const hkConvexShape*>(bodyA.m_shape);
    const hkConvexShape* shapeB = static_cast<const hkConvexShape*>(bodyB.m_shape);
    hkTransform transform;
    transform.setMulInverseMul(bodyA.m_motion->m_transform, bodyB.m_motion->m_transform);
    hkGskCache cache;
    hkInitGskCache(cache, shapeA, shapeB, transform);
    hkGskMachine machine;
    machine.m_onlySeparation = true;
    hkVector4 axis;
    int meets = machine.findSeparatingAxis(shapeA, shapeB, transform, cache, axis);
    HK_TIMER_END();
    if (meets != 0 || axis.w - shapeA->m_radius - shapeB->m_radius < 0.0f) {
        collector.addPair(bodyA, bodyB);
    }
}

// The nearest points of two shapes. Returns false when they are farther than the tolerance.
__forceinline hkBool hkGskAgent::findContact(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                             const hkTransform& transform, const hkCollisionInput& input,
                                             hkGskCache& cache, hkGskContact& contact)
{
    const hkConvexShape* shapeA = static_cast<const hkConvexShape*>(bodyA.m_shape);
    const hkConvexShape* shapeB = static_cast<const hkConvexShape*>(bodyB.m_shape);
    hkGskMachine machine;
    hkVector4 axis;
    if (machine.findSeparatingAxis(shapeA, shapeB, transform, cache, axis) == 0) {
        machine.getContact(cache, axis, contact);
        contact.m_normal.setRotated(bodyA.m_motion->m_transform.m_rotation, contact.m_normalInA);
        hkReal distance = contact.m_distance - shapeA->m_radius - shapeB->m_radius;
        contact.m_distance = distance;
        if (distance < input.m_tolerance) {
            contact.m_pointInA.addMul(-shapeA->m_radius, contact.m_normalInA);
            hkVector4 pointB = contact.m_pointInA;
            pointB.addMul(-distance, contact.m_normalInA);
            contact.m_pointInB.setInverseTransformedPoint(transform, pointB);
            return true;
        }
    }
    return false;
}

// The nearest points of the two shapes, unless they cannot have met since the last search.
__forceinline hkBool hkGskAgent::searchContact(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                               const hkCollisionInput& input, hkGskContact& contact)
{
    const hkConvexShape* shapeA = static_cast<const hkConvexShape*>(bodyA.m_shape);
    const hkConvexShape* shapeB = static_cast<const hkConvexShape*>(bodyB.m_shape);
    if (m_separatingAxis.w > 0.0f) {
        HK_TIMER_SPLIT("Tim");
        const hkMotionState* motionA = bodyA.m_motion;
        const hkMotionState* motionB = bodyB.m_motion;
        hkVector4 pathB;
        pathB.setSub(motionB->m_centerAfter, motionB->m_centerBefore);
        hkVector4 pathA;
        pathA.setSub(motionA->m_centerAfter, motionA->m_centerBefore);
        hkVector4 path;
        path.setSub(pathB, pathA);
        m_separatingAxis.w -= path.dot3(m_separatingAxis) + motionB->m_centerBefore.w + motionA->m_centerBefore.w;
        if (m_separatingAxis.w > 0.0f) {
            return false;
        }
    }
    HK_TIMER_SPLIT("Gsk");
    {
        hkTransform transform;
        transform.setMulInverseMul(bodyA.m_motion->m_transform, bodyB.m_motion->m_transform);
        hkGskMachine machine;
        hkVector4 axis;
        if (machine.findSeparatingAxis(shapeA, shapeB, transform, m_cache, axis) == 0) {
            machine.getContact(m_cache, axis, contact);
            contact.m_normal.setRotated(bodyA.m_motion->m_transform.m_rotation, contact.m_normalInA);
            hkReal distance = contact.m_distance - shapeA->m_radius - shapeB->m_radius;
            contact.m_distance = distance;
            if (distance < input.m_tolerance) {
                contact.m_pointInA.addMul(-shapeA->m_radius, contact.m_normalInA);
                hkVector4 pointB = contact.m_pointInA;
                pointB.addMul(-distance, contact.m_normalInA);
                contact.m_pointInB.setInverseTransformedPoint(transform, pointB);
                return true;
            }
            if (m_numPoints == 0 && input.m_settings->m_skipFarPairs) {
                m_separatingAxis = contact.m_normal;
                m_separatingAxis.w = distance - input.m_tolerance * 1.1f;
            }
        }
    }
    return false;
}

// Finds one point and keeps the others that are still near.
void hkGskAgent::processCollision(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                  const hkCollisionInput& input, hkProcessResult& result)
{
    HK_TIMER_LIST_BEGIN("Gsk");
    hkGskContact contact;
    if (searchContact(bodyA, bodyB, input, contact)) {
        hkAddManifoldPoint(bodyA, bodyB, input, contact, m_manager, m_points, m_numPoints);
        hkProcessManifold(bodyA, bodyB, input, contact.m_distance - 0.001f, m_points, m_numPoints, result, m_manager);
    } else {
        hkRemoveManifoldPoints(m_points, m_numPoints, m_manager);
    }
    HK_TIMER_LIST_END();
}

// Gives the nearest points to the collector.
void hkGskAgent::getClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                  const hkCollisionInput& input, hkPointCollector& collector)
{
    HK_TIMER_LIST_BEGIN("Gsk");
    hkGskContact contact;
    if (searchContact(bodyA, bodyB, input, contact)) {
        hkBodyContactPoint point(bodyA, bodyB);
        point.m_contact.m_position.setTransformed(bodyB.m_motion->m_transform, contact.m_pointInB);
        point.m_contact.m_normal = contact.m_normal;
        point.m_contact.m_position(3) = contact.m_distance;
        collector.addPoint(point);
    }
    HK_TIMER_LIST_END();
}

// The same without an agent.
void hkGskAgent::findClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                   const hkCollisionInput& input, hkPointCollector& collector)
{
    HK_TIMER_LIST_BEGIN("Gsk");
    const hkShape* shapeA = bodyA.m_shape;
    const hkShape* shapeB = bodyB.m_shape;
    hkTransform transform;
    transform.setMulInverseMul(bodyA.m_motion->m_transform, bodyB.m_motion->m_transform);
    hkGskCache cache;
    hkInitGskCache(cache, shapeA, shapeB, transform);
    hkGskContact contact;
    if (findContact(bodyA, bodyB, transform, input, cache, contact)) {
        hkBodyContactPoint point(bodyA, bodyB);
        point.m_contact.m_position.setTransformed(bodyB.m_motion->m_transform, contact.m_pointInB);
        point.m_contact.m_normal = contact.m_normal;
        point.m_contact.m_position(3) = contact.m_distance;
        collector.addPoint(point);
    }
    HK_TIMER_LIST_END();
}

// Tells a dispatcher the functions for convex shapes. The name is invented.
void hkRegisterGskAgent(hkCollisionDispatcher* dispatcher)
{
    hkAgentFunctions functions;
    functions.m_create = hkGskAgent::create;
    functions.m_findPenetrations = hkGskAgent::findPenetrations;
    functions.m_findClosestPoints = hkGskAgent::findClosestPoints;
    functions.m_findCastContacts = hkGskAgent::findCastContacts;
    dispatcher->registerAgent(functions, HK_SHAPE_CONVEX, HK_SHAPE_CONVEX);
}
