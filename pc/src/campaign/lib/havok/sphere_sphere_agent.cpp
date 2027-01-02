// sphere_sphere_agent.cpp -- contacts of two spheres. The timers of these functions are called TtSphereSphere.
#include "collision_dispatcher.h"

// Finds the contact of two spheres. The name follows the timers.
class hkSphereSphereAgent : public hkCollisionAgent {
public:
    HK_COUNTED_ALLOCATION(HK_USE_AGENT)

    hkSphereSphereAgent(hkContactManager* manager) : hkCollisionAgent(manager) { m_contactId = 0xffff; }

    virtual void getPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                 const hkCollisionInput& input, hkPenetrationCollector& collector);
    virtual void getClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                  const hkCollisionInput& input, hkPointCollector& collector);
    virtual void processCollision(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                  const hkCollisionInput& input, hkProcessResult& result);
    virtual void cleanup();

    static hkCollisionAgent* create(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                    const hkCollisionInput& input, hkContactManager* manager);
    static hkBool getContact(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                             const hkCollisionInput& input, hkContactPoint& contact);
    static void findPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                 const hkCollisionInput& input, hkPenetrationCollector& collector);
    static void findClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                  const hkCollisionInput& input, hkPointCollector& collector);

    // The number of the contact; 0xffff without one.
    unsigned short m_contactId;
};

// Forgets the contact and deletes the agent.
void hkSphereSphereAgent::cleanup()
{
    if (m_contactId != 0xffff) {
        m_manager->removeContactPoint(m_contactId);
        m_contactId = 0xffff;
    }
    delete this;
}

// Makes an agent.
hkCollisionAgent* hkSphereSphereAgent::create(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                              const hkCollisionInput& input, hkContactManager* manager)
{
    return new hkSphereSphereAgent(manager);
}

// The contact of two spheres that are nearer than the tolerance. The name is invented.
__forceinline hkBool hkSphereSphereAgent::getContact(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                                    const hkCollisionInput& input, hkContactPoint& contact)
{
    const hkSphereShape* sphereA = static_cast<const hkSphereShape*>(bodyA.m_shape);
    const hkSphereShape* sphereB = static_cast<const hkSphereShape*>(bodyB.m_shape);
    const hkVector4& centerA = bodyA.m_motion->m_transform.m_translation;
    const hkVector4& centerB = bodyB.m_motion->m_transform.m_translation;
    hkVector4 difference;
    difference.setSub(centerA, centerB);
    hkReal distanceSquared = difference.lengthSquared3();
    hkReal limit = sphereA->m_radius + (sphereB->m_radius + input.m_tolerance);
    if (distanceSquared < limit * limit) {
        hkReal distance;
        if (distanceSquared > 0.0f) {
            hkReal inverse = 1.0f / (hkReal)sqrt(distanceSquared);
            contact.m_normal.setMul(inverse, difference);
            distance = inverse * distanceSquared;
        } else {
            contact.m_normal = hkIdentityTransform.m_rotation.m_column0;
            distance = 0.0f;
        }
        hkReal radiusA = sphereA->m_radius;
        hkReal radiusB = sphereB->m_radius;
        contact.m_position.setAddMul(centerB, contact.m_normal, sphereB->m_radius);
        contact.m_position(3) = distance - (radiusA + radiusB);
        return true;
    }
    return false;
}

// Gives the contact of two spheres to a collector.
void hkSphereSphereAgent::getClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                           const hkCollisionInput& input, hkPointCollector& collector)
{
    HK_TIMER_BEGIN("SphereSphere");
    hkBodyContactPoint point(bodyA, bodyB);
    if (getContact(bodyA, bodyB, input, point.m_contact)) {
        collector.addPoint(point);
    }
    HK_TIMER_END();
}

// The same without an agent. The name is invented.
void hkSphereSphereAgent::findClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                            const hkCollisionInput& input, hkPointCollector& collector)
{
    HK_TIMER_BEGIN("SphereSphere");
    hkBodyContactPoint point(bodyA, bodyB);
    if (getContact(bodyA, bodyB, input, point.m_contact)) {
        collector.addPoint(point);
    }
    HK_TIMER_END();
}

// Tells a collector if two spheres penetrate each other.
void hkSphereSphereAgent::getPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                          const hkCollisionInput& input, hkPenetrationCollector& collector)
{
    HK_TIMER_BEGIN("SphereSphere");
    const hkSphereShape* sphereA = static_cast<const hkSphereShape*>(bodyA.m_shape);
    const hkSphereShape* sphereB = static_cast<const hkSphereShape*>(bodyB.m_shape);
    hkVector4 difference;
    difference.setSub(bodyB.m_motion->m_transform.m_translation, bodyA.m_motion->m_transform.m_translation);
    hkReal limit = sphereB->m_radius + sphereA->m_radius;
    if (difference.lengthSquared3() < limit * limit) {
        collector.addPair(bodyA, bodyB);
    }
    HK_TIMER_END();
}

// The same without an agent. The name is invented.
void hkSphereSphereAgent::findPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                           const hkCollisionInput& input, hkPenetrationCollector& collector)
{
    HK_TIMER_BEGIN("SphereSphere");
    const hkSphereShape* sphereA = static_cast<const hkSphereShape*>(bodyA.m_shape);
    const hkSphereShape* sphereB = static_cast<const hkSphereShape*>(bodyB.m_shape);
    hkVector4 difference;
    difference.setSub(bodyB.m_motion->m_transform.m_translation, bodyA.m_motion->m_transform.m_translation);
    hkReal limit = sphereB->m_radius + sphereA->m_radius;
    if (difference.lengthSquared3() < limit * limit) {
        collector.addPair(bodyA, bodyB);
    }
    HK_TIMER_END();
}

// Tells a dispatcher the functions for two spheres. The name is invented.
void hkRegisterSphereSphereAgent(hkCollisionDispatcher* dispatcher)
{
    hkAgentFunctions functions;
    functions.m_create = hkSphereSphereAgent::create;
    functions.m_findPenetrations = hkSphereSphereAgent::findPenetrations;
    functions.m_findClosestPoints = hkSphereSphereAgent::findClosestPoints;
    functions.m_findCastContacts = hkSphereSphereAgent::findCastContacts;
    dispatcher->registerAgent(functions, HK_SHAPE_SPHERE, HK_SHAPE_SPHERE);
}

// Keeps the contact of two spheres up to date.
void hkSphereSphereAgent::processCollision(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                           const hkCollisionInput& input, hkProcessResult& result)
{
    HK_TIMER_BEGIN("SphereSphere");
    const hkSphereShape* sphereA = static_cast<const hkSphereShape*>(bodyA.m_shape);
    const hkSphereShape* sphereB = static_cast<const hkSphereShape*>(bodyB.m_shape);
    const hkVector4& centerA = bodyA.m_motion->m_transform.m_translation;
    const hkVector4& centerB = bodyB.m_motion->m_transform.m_translation;
    hkVector4 difference;
    difference.setSub(centerA, centerB);
    hkReal distanceSquared = difference.lengthSquared3();
    hkReal limit = sphereA->m_radius + (sphereB->m_radius + input.m_tolerance);
    if (distanceSquared < limit * limit) {
        hkProcessPoint& point = result.m_points->expandOne();
        hkReal distance;
        if (distanceSquared > 0.0f) {
            hkReal inverse = 1.0f / (hkReal)sqrt(distanceSquared);
            point.m_contact.m_normal.setMul(inverse, difference);
            distance = inverse * distanceSquared - (sphereA->m_radius + sphereB->m_radius);
        } else {
            point.m_contact.m_normal = hkIdentityTransform.m_rotation.m_column0;
            distance = -(sphereA->m_radius + sphereB->m_radius);
        }
        hkReal radius = sphereB->m_radius;
        point.m_contact.m_position = centerB;
        point.m_contact.m_position.addMul(radius + distance * 0.5f, point.m_contact.m_normal);
        point.m_contact.m_position(3) = distance;
        if (m_contactId == 0xffff) {
            m_contactId = m_manager->addContactPoint(bodyA, bodyB, input, point);
        }
        if (m_contactId != 0xffff) {
            point.m_contactId = m_contactId;
        } else {
            result.m_points->popBack();
        }
    } else if (m_contactId != 0xffff) {
        m_manager->removeContactPoint(m_contactId);
        m_contactId = 0xffff;
    }
    HK_TIMER_END();
}
