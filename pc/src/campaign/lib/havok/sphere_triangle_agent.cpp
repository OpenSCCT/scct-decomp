// sphere_triangle_agent.cpp -- contacts of a sphere and a triangle. The timers of these functions are called
// TtSphereTriangle.
#include "collision_dispatcher.h"
#include "flipped_agent.h"
#include "triangle_distance.h"

// Finds the contact of a sphere and a triangle. The name follows the timers.
class hkSphereTriangleAgent : public hkCollisionAgent {
public:
    HK_COUNTED_ALLOCATION(HK_USE_AGENT)

    hkSphereTriangleAgent(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB, const hkCollisionInput& input,
                          hkContactManager* manager)
        : hkCollisionAgent(manager)
    {
        m_contactId = 0xffff;
        const hkTriangleShape* triangle = static_cast<const hkTriangleShape*>(bodyB.m_shape);
        hkSetTriangleDistanceCache(&triangle->m_vertexA, m_cache);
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
    static int getContact(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB, const hkCollisionInput& input,
                          const hkTriangleDistanceCache& cache, hkContactPoint& contact);
    static int getClosestContact(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                 const hkCollisionInput& input, const hkTriangleDistanceCache& cache,
                                 hkContactPoint& contact);
    static void findPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                 const hkCollisionInput& input, hkPenetrationCollector& collector);
    static void findClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                  const hkCollisionInput& input, hkPointCollector& collector);

    // The number of the contact; 0xffff without one.
    unsigned short m_contactId;
    hkTriangleDistanceCache m_cache;
};

// Forgets the contact and deletes the agent.
void hkSphereTriangleAgent::cleanup()
{
    if (m_contactId != 0xffff) {
        m_manager->removeContactPoint(m_contactId);
    }
    delete this;
}

// Makes an agent.
hkCollisionAgent* hkSphereTriangleAgent::create(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                                const hkCollisionInput& input, hkContactManager* manager)
{
    return new hkSphereTriangleAgent(bodyA, bodyB, input, manager);
}

// The contact of a sphere and a triangle that are nearer than the tolerance: 0 without one, 1 when the point lies on
// an edge or a corner, otherwise 2. The name is invented.
__forceinline int hkSphereTriangleAgent::getContact(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                                    const hkCollisionInput& input, const hkTriangleDistanceCache& cache,
                                                    hkContactPoint& contact)
{
    const hkSphereShape* sphere = static_cast<const hkSphereShape*>(bodyA.m_shape);
    const hkTriangleShape* triangle = static_cast<const hkTriangleShape*>(bodyB.m_shape);
    const hkMotionState* motionA = bodyA.m_motion;
    const hkVector4& center = motionA->m_transform.m_translation;
    const hkMotionState* motionB = bodyB.m_motion;
    const hkTransform& transform = motionB->m_transform;
    const hkVector4& vertexA = triangle->m_vertexA;
    const hkVector4& vertexB = triangle->m_vertexB;
    const hkVector4& vertexC = triangle->m_vertexC;
    hkVector4 corners[3];
    hkVector4* corner = corners;
    corner[0].setTransformed(transform, vertexA);
    corner[1].setTransformed(transform, vertexB);
    corner[2].setTransformed(transform, vertexC);
    hkTrianglePoint closest;
    int region = hkClosestPointOnTriangle(center, corners, cache, closest);
    hkReal radiusSum = sphere->m_radius + triangle->m_radius;
    if (radiusSum + input.m_tolerance > closest.m_distance) {
        contact.m_position.setAddMul(center, closest.m_normal, triangle->m_radius - closest.m_distance);
        contact.m_normal = closest.m_normal;
        contact.m_position(3) = closest.m_distance - radiusSum;
        if (region != 0) {
            return 2;
        }
        return 1;
    }
    return 0;
}

// The same as getContact, written once more. The name is invented.
__forceinline int hkSphereTriangleAgent::getClosestContact(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                                    const hkCollisionInput& input, const hkTriangleDistanceCache& cache,
                                                    hkContactPoint& contact)
{
    const hkSphereShape* sphere = static_cast<const hkSphereShape*>(bodyA.m_shape);
    const hkTriangleShape* triangle = static_cast<const hkTriangleShape*>(bodyB.m_shape);
    const hkVector4& center = bodyA.m_motion->m_transform.m_translation;
    const hkTransform& transform = bodyB.m_motion->m_transform;
    const hkVector4& vertexA = triangle->m_vertexA;
    const hkVector4& vertexB = triangle->m_vertexB;
    const hkVector4& vertexC = triangle->m_vertexC;
    hkVector4 corners[3];
    hkVector4* corner = corners;
    corner[0].setTransformed(transform, vertexA);
    corner[1].setTransformed(transform, vertexB);
    corner[2].setTransformed(transform, vertexC);
    hkTrianglePoint closest;
    int region = hkClosestPointOnTriangle(center, corners, cache, closest);
    hkReal radiusSum = sphere->m_radius + triangle->m_radius;
    if (radiusSum + input.m_tolerance > closest.m_distance) {
        contact.m_position.setAddMul(center, closest.m_normal, triangle->m_radius - closest.m_distance);
        contact.m_normal = closest.m_normal;
        contact.m_position(3) = closest.m_distance - radiusSum;
        if (region != 0) {
            return 2;
        }
        return 1;
    }
    return 0;
}

// Keeps the contact of a sphere and a triangle up to date.
void hkSphereTriangleAgent::processCollision(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                             const hkCollisionInput& input, hkProcessResult& result)
{
    HK_TIMER_BEGIN("SphereTriangle");
    hkProcessPoint& point = result.m_points->expandOne();
    if (getContact(bodyA, bodyB, input, m_cache, point.m_contact)) {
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

// Gives the contact of a sphere and a triangle to a collector.
void hkSphereTriangleAgent::getClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                             const hkCollisionInput& input, hkPointCollector& collector)
{
    HK_TIMER_BEGIN("SphereTriangle");
    hkBodyContactPoint point;
    point.m_bodyA = &bodyA;
    point.m_bodyB = &bodyB;
    if (getClosestContact(bodyA, bodyB, input, m_cache, point.m_contact)) {
        collector.addPoint(point);
    }
    HK_TIMER_END();
}

// The same without an agent. The name is invented.
void hkSphereTriangleAgent::findClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                              const hkCollisionInput& input, hkPointCollector& collector)
{
    HK_TIMER_BEGIN("SphereTriangle");
    hkTriangleDistanceCache cache;
    hkSetTriangleDistanceCache(&static_cast<const hkTriangleShape*>(bodyB.m_shape)->m_vertexA, cache);
    hkBodyContactPoint point;
    point.m_bodyA = &bodyA;
    point.m_bodyB = &bodyB;
    if (getClosestContact(bodyA, bodyB, input, cache, point.m_contact)) {
        collector.addPoint(point);
    }
    HK_TIMER_END();
}

// Tells a collector if a sphere and a triangle penetrate each other.
void hkSphereTriangleAgent::getPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                            const hkCollisionInput& input, hkPenetrationCollector& collector)
{
    HK_TIMER_BEGIN("SphereTriangle");
    const hkSphereShape* sphere = static_cast<const hkSphereShape*>(bodyA.m_shape);
    const hkTriangleShape* triangle = static_cast<const hkTriangleShape*>(bodyB.m_shape);
    hkVector4 center;
    center.setInverseTransformedInline(bodyB.m_motion->m_transform, bodyA.m_motion->m_transform.m_translation);
    hkTrianglePoint closest;
    hkClosestPointOnTriangle(center, &triangle->m_vertexA, m_cache, closest);
    if (closest.m_distance < triangle->m_radius + sphere->m_radius) {
        collector.addPair(bodyA, bodyB);
    }
    HK_TIMER_END();
}

// The same without an agent. The name is invented.
void hkSphereTriangleAgent::findPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                             const hkCollisionInput& input, hkPenetrationCollector& collector)
{
    HK_TIMER_BEGIN("SphereTriangle");
    const hkSphereShape* sphere = static_cast<const hkSphereShape*>(bodyA.m_shape);
    const hkTriangleShape* triangle = static_cast<const hkTriangleShape*>(bodyB.m_shape);
    hkTriangleDistanceCache cache;
    hkSetTriangleDistanceCache(&triangle->m_vertexA, cache);
    hkVector4 center;
    center.setInverseTransformedInline(bodyB.m_motion->m_transform, bodyA.m_motion->m_transform.m_translation);
    hkTrianglePoint closest;
    hkClosestPointOnTriangle(center, &triangle->m_vertexA, cache, closest);
    if (closest.m_distance < triangle->m_radius + sphere->m_radius) {
        collector.addPair(bodyA, bodyB);
    }
    HK_TIMER_END();
}

// Tells a dispatcher the functions for a sphere and a triangle. The name is invented.
void hkRegisterSphereTriangleAgent(hkCollisionDispatcher* dispatcher)
{
    hkAgentFunctions functions;
    functions.m_create = hkFlippedAgent<hkSphereTriangleAgent>::create;
    functions.m_findPenetrations = hkFlippedAgent<hkSphereTriangleAgent>::findPenetrations;
    functions.m_findClosestPoints = hkFlippedAgent<hkSphereTriangleAgent>::findClosestPoints;
    functions.m_findCastContacts = hkFlippedAgent<hkSphereTriangleAgent>::findCastContacts;
    dispatcher->registerAgent(functions, HK_SHAPE_TRIANGLE, HK_SHAPE_SPHERE);
    functions.m_create = hkSphereTriangleAgent::create;
    functions.m_findPenetrations = hkSphereTriangleAgent::findPenetrations;
    functions.m_findClosestPoints = hkSphereTriangleAgent::findClosestPoints;
    functions.m_findCastContacts = hkSphereTriangleAgent::findCastContacts;
    dispatcher->registerAgent(functions, HK_SHAPE_SPHERE, HK_SHAPE_TRIANGLE);
}
