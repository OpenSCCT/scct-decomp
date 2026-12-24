// sphere_box_agent.cpp -- contacts of a sphere and a box. The timers of these functions are called TtSphereBox.
#include "collision_dispatcher.h"
#include "flipped_agent.h"

// Finds the contact of a sphere and a box. The name follows the timers.
class hkSphereBoxAgent : public hkCollisionAgent {
public:
    HK_COUNTED_ALLOCATION(HK_USE_AGENT)

    hkSphereBoxAgent(hkContactManager* manager) : hkCollisionAgent(manager) { m_contactId = 0xffff; }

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
    static hkBool getClosestContact(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                    const hkCollisionInput& input, hkContactPoint& contact);
    static void findPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                 const hkCollisionInput& input, hkPenetrationCollector& collector);
    static void findClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                  const hkCollisionInput& input, hkPointCollector& collector);

    // The number of the contact; 0xffff without one.
    unsigned short m_contactId;
};

// Forgets the contact and deletes the agent.
void hkSphereBoxAgent::cleanup()
{
    if (m_contactId != 0xffff) {
        m_manager->removeContactPoint(m_contactId);
    }
    delete this;
}

// Makes an agent.
hkCollisionAgent* hkSphereBoxAgent::create(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                           const hkCollisionInput& input, hkContactManager* manager)
{
    return new hkSphereBoxAgent(manager);
}

// Makes an agent for a box and a sphere.
template<> hkCollisionAgent* hkFlippedAgent<hkSphereBoxAgent>::create(const hkCollisionBody& bodyA,
                                                                      const hkCollisionBody& bodyB,
                                                                      const hkCollisionInput& input,
                                                                      hkContactManager* manager)
{
    return new hkFlippedAgent<hkSphereBoxAgent>(manager);
}

// The contact of a sphere and a box that are nearer than the tolerance. The name is invented.
__forceinline hkBool hkSphereBoxAgent::getContact(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                                  const hkCollisionInput& input, hkContactPoint& contact)
{
    const hkVector4& center = bodyA.m_motion->m_transform.m_translation;
    hkVector4 local;
    local.setInverseTransformed(bodyB.m_motion->m_transform, center);
    const hkBoxShape* box = static_cast<const hkBoxShape*>(bodyB.m_shape);
    const hkSphereShape* sphere = static_cast<const hkSphereShape*>(bodyA.m_shape);
    hkVector4 absolute;
    absolute.x = fabsf(local.x);
    absolute.y = fabsf(local.y);
    absolute.z = fabsf(local.z);
    absolute.w = fabsf(local.w);
    hkVector4 nearest;
    nearest.setMin(absolute, box->m_halfExtents);
    hkVector4 difference;
    difference.setSub(nearest, absolute);
    hkVector4 zero;
    zero.setZero();
    hkReal distance;
    bool outside = (difference.getLessMask(zero) & 0xe) != 0;
    if (outside) {
        hkReal length = (hkReal)sqrt(difference.dot3(difference));
        difference.setMul(1.0f / length);
        distance = length - (box->m_radius + sphere->m_radius);
        if (distance > input.m_tolerance) {
            return false;
        }
        difference.flipSigns3(local);
        hkVector4 outward;
        outward.setNeg(difference);
        contact.m_normal.setRotatedInline(bodyB.m_motion->m_transform.m_rotation, outward);
    } else {
        // The center lies in the box: the contact is on the nearest side.
        hkReal depthX = absolute.x - box->m_halfExtents.x;
        hkReal depthY = absolute.y - box->m_halfExtents.y;
        hkReal depthZ = absolute.z - box->m_halfExtents.z;
        int axis;
        if (depthX > depthY) {
            if (depthX > depthZ) {
                axis = 0;
                distance = depthX;
                contact.m_normal = bodyB.m_motion->m_transform.m_rotation.m_column0;
            } else {
                axis = 2;
                distance = depthZ;
                contact.m_normal = bodyB.m_motion->m_transform.m_rotation.m_column2;
            }
        } else {
            if (depthY > depthZ) {
                axis = 1;
                distance = depthY;
                contact.m_normal = bodyB.m_motion->m_transform.m_rotation.m_column1;
            } else {
                axis = 2;
                distance = depthZ;
                contact.m_normal = bodyB.m_motion->m_transform.m_rotation.m_column2;
            }
        }
        if (local(axis) < 0.0f) {
            contact.m_normal.setNeg(contact.m_normal);
        }
        distance = distance - box->m_radius - sphere->m_radius;
    }
    hkReal radius = sphere->m_radius;
    contact.m_position = center;
    contact.m_position.addMul(-distance - radius, contact.m_normal);
    contact.m_position(3) = distance;
    return true;
}

// The same as getContact, written once more. The name is invented.
__forceinline hkBool hkSphereBoxAgent::getClosestContact(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                                         const hkCollisionInput& input, hkContactPoint& contact)
{
    const hkVector4& center = bodyA.m_motion->m_transform.m_translation;
    hkVector4 local;
    local.setInverseTransformed(bodyB.m_motion->m_transform, center);
    const hkBoxShape* box = static_cast<const hkBoxShape*>(bodyB.m_shape);
    const hkSphereShape* sphere = static_cast<const hkSphereShape*>(bodyA.m_shape);
    hkVector4 absolute;
    absolute.x = fabsf(local.x);
    absolute.y = fabsf(local.y);
    absolute.z = fabsf(local.z);
    absolute.w = fabsf(local.w);
    hkVector4 nearest;
    nearest.setMin(absolute, box->m_halfExtents);
    hkVector4 difference;
    difference.setSub(nearest, absolute);
    hkVector4 zero;
    zero.setZero();
    hkReal distance;
    if ((difference.getLessMask(zero) & 0xe) != 0) {
        hkReal length = difference.length3();
        difference.setMul(1.0f / length);
        distance = length - (box->m_radius + sphere->m_radius);
        if (distance > input.m_tolerance) {
            return false;
        }
        difference.flipSigns3(local);
        hkVector4 outward;
        outward.setNeg(difference);
        contact.m_normal.setRotatedInline(bodyB.m_motion->m_transform.m_rotation, outward);
    } else {
        // The center lies in the box: the contact is on the nearest side.
        hkReal depthX = absolute.x - box->m_halfExtents.x;
        hkReal depthY = absolute.y - box->m_halfExtents.y;
        hkReal depthZ = absolute.z - box->m_halfExtents.z;
        int axis;
        if (depthX > depthY) {
            if (depthX > depthZ) {
                axis = 0;
                distance = depthX;
                contact.m_normal = bodyB.m_motion->m_transform.m_rotation.m_column0;
            } else {
                axis = 2;
                distance = depthZ;
                contact.m_normal = bodyB.m_motion->m_transform.m_rotation.m_column2;
            }
        } else {
            if (depthY > depthZ) {
                axis = 1;
                distance = depthY;
                contact.m_normal = bodyB.m_motion->m_transform.m_rotation.m_column1;
            } else {
                axis = 2;
                distance = depthZ;
                contact.m_normal = bodyB.m_motion->m_transform.m_rotation.m_column2;
            }
        }
        if (local(axis) < 0.0f) {
            contact.m_normal.setNeg(contact.m_normal);
        }
        distance = distance - box->m_radius - sphere->m_radius;
    }
    hkReal radius = sphere->m_radius;
    contact.m_position = center;
    contact.m_position.addMul(-distance - radius, contact.m_normal);
    contact.m_position(3) = distance;
    return true;
}

// Keeps the contact of a sphere and a box up to date.
void hkSphereBoxAgent::processCollision(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                        const hkCollisionInput& input, hkProcessResult& result)
{
    HK_TIMER_BEGIN("SphereBox");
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

// Gives the contact of a sphere and a box to a collector.
void hkSphereBoxAgent::getClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                        const hkCollisionInput& input, hkPointCollector& collector)
{
    HK_TIMER_BEGIN("SphereBox");
    hkBodyContactPoint point(bodyA, bodyB);
    if (getClosestContact(bodyA, bodyB, input, point.m_contact)) {
        collector.addPoint(point);
    }
    HK_TIMER_END();
}

// The same without an agent. The name is invented.
void hkSphereBoxAgent::findClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                         const hkCollisionInput& input, hkPointCollector& collector)
{
    HK_TIMER_BEGIN("SphereBox");
    hkBodyContactPoint point(bodyA, bodyB);
    if (getClosestContact(bodyA, bodyB, input, point.m_contact)) {
        collector.addPoint(point);
    }
    HK_TIMER_END();
}

// Tells a collector if a sphere and a box penetrate each other. The name is invented.
void hkSphereBoxAgent::findPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                        const hkCollisionInput& input, hkPenetrationCollector& collector)
{
    HK_TIMER_BEGIN("SphereBox");
    const hkSphereShape* sphere = static_cast<const hkSphereShape*>(bodyA.m_shape);
    const hkBoxShape* box = static_cast<const hkBoxShape*>(bodyB.m_shape);
    const hkVector4& center = bodyA.m_motion->m_transform.m_translation;
    hkVector4 local;
    local.setInverseTransformed(bodyB.m_motion->m_transform, center);
    hkVector4 nearest;
    nearest.setAbs(local);
    nearest.setMin(nearest, box->m_halfExtents);
    nearest.flipSigns3(local);
    hkVector4 world;
    world.setTransformed(bodyB.m_motion->m_transform, nearest);
    hkVector4 difference;
    difference.setSub(world, center);
    hkReal radiusSum = box->m_radius + sphere->m_radius;
    if (difference.lengthSquared3() < radiusSum * radiusSum) {
        collector.addPair(bodyA, bodyB);
    }
    HK_TIMER_END();
}

// Tells a collector if a sphere and a box penetrate each other.
void hkSphereBoxAgent::getPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                       const hkCollisionInput& input, hkPenetrationCollector& collector)
{
    findPenetrations(bodyA, bodyB, input, collector);
}

// Tells a dispatcher the functions for a sphere and a box. The name is invented.
void hkRegisterSphereBoxAgent(hkCollisionDispatcher* dispatcher)
{
    hkAgentFunctions functions;
    functions.m_create = hkFlippedAgent<hkSphereBoxAgent>::create;
    functions.m_findPenetrations = hkFlippedAgent<hkSphereBoxAgent>::findPenetrations;
    functions.m_findClosestPoints = hkFlippedAgent<hkSphereBoxAgent>::findClosestPoints;
    functions.m_findCastContacts = hkFlippedAgent<hkSphereBoxAgent>::findCastContacts;
    dispatcher->registerAgent(functions, HK_SHAPE_BOX, HK_SHAPE_SPHERE);
    functions.m_create = hkSphereBoxAgent::create;
    functions.m_findPenetrations = hkSphereBoxAgent::findPenetrations;
    functions.m_findClosestPoints = hkSphereBoxAgent::findClosestPoints;
    functions.m_findCastContacts = hkSphereBoxAgent::findCastContacts;
    dispatcher->registerAgent(functions, HK_SHAPE_SPHERE, HK_SHAPE_BOX);
}
