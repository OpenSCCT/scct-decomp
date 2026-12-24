// sphere_capsule_agent.cpp -- contacts of a sphere and a capsule. The timers of these functions are called
// TtSphereCapsule.
#include "collision_dispatcher.h"
#include "flipped_agent.h"
#include "segment_distance.h"

// Finds the contacts of a sphere and a capsule. The name follows the timers.
class hkSphereCapsuleAgent : public hkCollisionAgent {
public:
    HK_COUNTED_ALLOCATION(HK_USE_AGENT)

    hkSphereCapsuleAgent(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB, const hkCollisionInput& input,
                         hkContactManager* manager)
        : hkCollisionAgent(manager)
    {
        m_contactId = 0xffff;
    }

    virtual void getPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                 const hkCollisionInput& input, hkPenetrationCollector& collector);
    virtual void getClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                  const hkCollisionInput& input, hkPointCollector& collector);
    virtual void processCollision(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                  const hkCollisionInput& input, hkProcessResult& result);
    virtual void cleanup();

    static hkCollisionAgent* create(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                    const hkCollisionInput& input, hkContactManager* manager);
    static int getContact(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                          const hkCollisionInput& input, hkContactPoint& contact);
    static int getClosestContact(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                          const hkCollisionInput& input, hkContactPoint& contact);
    static void findPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                 const hkCollisionInput& input, hkPenetrationCollector& collector);
    static void findClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                  const hkCollisionInput& input, hkPointCollector& collector);

    // The number of the contact; 0xffff without one.
    unsigned short m_contactId;
};

// Forgets the contact and deletes the agent.
void hkSphereCapsuleAgent::cleanup()
{
    if (m_contactId != 0xffff) {
        m_manager->removeContactPoint(m_contactId);
    }
    delete this;
}

// Makes an agent.
hkCollisionAgent* hkSphereCapsuleAgent::create(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                               const hkCollisionInput& input, hkContactManager* manager)
{
    return new hkSphereCapsuleAgent(bodyA, bodyB, input, manager);
}

// The contact of a sphere and a capsule that are nearer than the tolerance. The name is invented.
__forceinline int hkSphereCapsuleAgent::getContact(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                                   const hkCollisionInput& input, hkContactPoint& contact)
{
    const hkSphereShape* sphere = static_cast<const hkSphereShape*>(bodyA.m_shape);
    const hkCapsuleShape* capsule = static_cast<const hkCapsuleShape*>(bodyB.m_shape);
    const hkVector4& center = bodyA.m_motion->m_transform.m_translation;
    const hkTransform& transform = bodyB.m_motion->m_transform;
    const hkVector4& vertexA = capsule->m_vertexA;
    const hkVector4& vertexB = capsule->m_vertexB;
    hkVector4 ends[2];
    hkVector4* end = ends;
    end[0].setTransformed(transform, vertexA);
    end[1].setTransformed(transform, vertexB);
    hkVector4 closest;
    hkClosestPointOnSegment(center, ends[0], ends[1], closest);
    hkVector4 direction;
    direction.setSub(center, closest);
    hkReal radiusSum = sphere->m_radius + capsule->m_radius;
    hkReal limit = radiusSum + input.m_tolerance;
    hkReal distanceSquared = direction.lengthSquared3();
    if (distanceSquared >= limit * limit) {
        return 0;
    }
    hkReal distance;
    if (distanceSquared > 0.0f) {
        distance = (hkReal)sqrt(distanceSquared);
        contact.m_normal = direction;
    } else {
        distance = 0.0f;
        direction.setSub(ends[1], ends[0]);
        hkSetPerpendicular(contact.m_normal, direction);
    }
    contact.m_normal.normalize3();
    hkReal radius = capsule->m_radius;
    contact.m_position = center;
    contact.m_position.addMul(radius - distance, contact.m_normal);
    contact.m_position(3) = distance - radiusSum;
    return 1;
}

// The same as getContact, written once more. The name is invented.
__forceinline int hkSphereCapsuleAgent::getClosestContact(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                                   const hkCollisionInput& input, hkContactPoint& contact)
{
    const hkSphereShape* sphere = static_cast<const hkSphereShape*>(bodyA.m_shape);
    const hkVector4& center = bodyA.m_motion->m_transform.m_translation;
    const hkTransform& transform = bodyB.m_motion->m_transform;
    const hkCapsuleShape* capsule = static_cast<const hkCapsuleShape*>(bodyB.m_shape);
    const hkVector4& vertexA = capsule->m_vertexA;
    const hkVector4& vertexB = capsule->m_vertexB;
    hkVector4 ends[2];
    hkVector4* end = ends;
    end[0].setTransformed(transform, vertexA);
    end[1].setTransformed(transform, vertexB);
    hkVector4 closest;
    hkClosestPointOnSegment(center, ends[0], ends[1], closest);
    hkVector4 direction;
    direction.setSub(center, closest);
    hkReal radiusSum = sphere->m_radius + capsule->m_radius;
    hkReal limit = radiusSum + input.m_tolerance;
    hkReal distanceSquared = direction.lengthSquared3();
    if (distanceSquared >= limit * limit) {
        return 0;
    }
    hkReal distance;
    if (distanceSquared > 0.0f) {
        distance = (hkReal)sqrt(distanceSquared);
        contact.m_normal = direction;
    } else {
        distance = 0.0f;
        direction.setSub(ends[1], ends[0]);
        hkSetPerpendicular(contact.m_normal, direction);
    }
    contact.m_normal.normalize3();
    hkReal radius = capsule->m_radius;
    contact.m_position = center;
    contact.m_position.addMul(radius - distance, contact.m_normal);
    contact.m_position(3) = distance - radiusSum;
    return 1;
}

// Keeps the contact of a sphere and a capsule up to date.
void hkSphereCapsuleAgent::processCollision(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                            const hkCollisionInput& input, hkProcessResult& result)
{
    HK_TIMER_BEGIN("SphereCapsule");
    hkProcessPoint& point = result.m_points->expandOne();
    if (getContact(bodyA, bodyB, input, point.m_contact)) {
        if (m_contactId == 0xffff) {
            m_contactId = m_manager->addContactPoint(bodyA, bodyB, input, point);
        }
        if (m_contactId != 0xffff) {
            point.m_contactId = m_contactId;
        } else {
            result.m_points->popBack();
        }
    } else {
        result.m_points->popBack();
        if (m_contactId != 0xffff) {
            m_manager->removeContactPoint(m_contactId);
            m_contactId = 0xffff;
        }
    }
    HK_TIMER_END();
}

// Gives the contact of a sphere and a capsule to a collector.
void hkSphereCapsuleAgent::getClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                            const hkCollisionInput& input, hkPointCollector& collector)
{
    HK_TIMER_BEGIN("SphereCapsule");
    hkBodyContactPoint point;
    point.m_bodyA = &bodyA;
    point.m_bodyB = &bodyB;
    int found = getClosestContact(bodyA, bodyB, input, point.m_contact);
    if (found) {
        collector.addPoint(point);
    }
    HK_TIMER_END();
}

// Gives the contact of a sphere and a capsule to a collector. The name is invented.
void hkSphereCapsuleAgent::findClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                             const hkCollisionInput& input, hkPointCollector& collector)
{
    HK_TIMER_BEGIN("SphereCapsule");
    hkBodyContactPoint point;
    point.m_bodyA = &bodyA;
    point.m_bodyB = &bodyB;
    int found = getClosestContact(bodyA, bodyB, input, point.m_contact);
    if (found) {
        collector.addPoint(point);
    }
    HK_TIMER_END();
}

// Tells a collector if a sphere and a capsule penetrate each other. The name is invented.
void hkSphereCapsuleAgent::findPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                            const hkCollisionInput& input, hkPenetrationCollector& collector)
{
    HK_TIMER_BEGIN("SphereCapsule");
    const hkSphereShape* sphere = static_cast<const hkSphereShape*>(bodyA.m_shape);
    const hkCapsuleShape* capsule = static_cast<const hkCapsuleShape*>(bodyB.m_shape);
    const hkVector4& center = bodyA.m_motion->m_transform.m_translation;
    const hkTransform& transform = bodyB.m_motion->m_transform;
    hkVector4 ends[2];
    ends[0].setTransformed(transform, capsule->m_vertexA);
    ends[1].setTransformed(transform, capsule->m_vertexB);
    hkVector4 closest;
    hkClosestPointOnSegment(center, ends[0], ends[1], closest);
    hkVector4 difference;
    difference.setSub(closest, center);
    hkReal radiusSum = capsule->m_radius + sphere->m_radius;
    if (difference.lengthSquared3() < radiusSum * radiusSum) {
        collector.addPair(bodyA, bodyB);
    }
    HK_TIMER_END();
}

// Tells a collector if a sphere and a capsule penetrate each other.
void hkSphereCapsuleAgent::getPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                           const hkCollisionInput& input, hkPenetrationCollector& collector)
{
    findPenetrations(bodyA, bodyB, input, collector);
}

// Tells a dispatcher the functions for a sphere and a capsule. The name is invented.
void hkRegisterSphereCapsuleAgent(hkCollisionDispatcher* dispatcher)
{
    hkAgentFunctions functions;
    functions.m_create = hkFlippedAgent<hkSphereCapsuleAgent>::create;
    functions.m_findPenetrations = hkFlippedAgent<hkSphereCapsuleAgent>::findPenetrations;
    functions.m_findClosestPoints = hkFlippedAgent<hkSphereCapsuleAgent>::findClosestPoints;
    functions.m_findCastContacts = hkFlippedAgent<hkSphereCapsuleAgent>::findCastContacts;
    dispatcher->registerAgent(functions, HK_SHAPE_CAPSULE, HK_SHAPE_SPHERE);
    functions.m_create = hkSphereCapsuleAgent::create;
    functions.m_findPenetrations = hkSphereCapsuleAgent::findPenetrations;
    functions.m_findClosestPoints = hkSphereCapsuleAgent::findClosestPoints;
    functions.m_findCastContacts = hkSphereCapsuleAgent::findCastContacts;
    dispatcher->registerAgent(functions, HK_SHAPE_SPHERE, HK_SHAPE_CAPSULE);
}
