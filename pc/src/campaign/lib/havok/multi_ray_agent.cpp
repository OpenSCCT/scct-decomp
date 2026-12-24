// multi_ray_agent.cpp -- the contacts of a bundle of rays and a convex shape
//
// The names of the classes and their members are invented.
#include "collision_dispatcher.h"
#include "flipped_agent.h"
#include "hk_inline_array.h"

// The contacts of a hkMultiRayShape and a convex shape: one for each ray. It finds no penetrations.
class hkMultiRayConvexAgent : public hkCollisionAgent {
public:
    HK_COUNTED_ALLOCATION(HK_USE_AGENT)

    hkMultiRayConvexAgent(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB, const hkCollisionInput& input,
                          hkContactManager* manager);

    virtual void getPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                 const hkCollisionInput& input, hkPenetrationCollector& collector)
    {
    }
    virtual void getClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                  const hkCollisionInput& input, hkPointCollector& collector);
    virtual void processCollision(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                  const hkCollisionInput& input, hkProcessResult& result);
    virtual void cleanup();

    static hkCollisionAgent* create(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                    const hkCollisionInput& input, hkContactManager* manager);
    static void findPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                 const hkCollisionInput& input, hkPenetrationCollector& collector)
    {
    }
    static void findClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                  const hkCollisionInput& input, hkPointCollector& collector);

    struct Contact {
        hkBool m_isValid;
        unsigned short m_contactId;
    };

    // For each ray.
    hkInlineArray<Contact, 4> m_contacts;
};

// Makes room for the contacts of all rays.
hkMultiRayConvexAgent::hkMultiRayConvexAgent(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                             const hkCollisionInput& input, hkContactManager* manager)
    : hkCollisionAgent(manager)
{
    const hkMultiRayShape* shape = static_cast<const hkMultiRayShape*>(bodyA.m_shape);
    int numRays = shape->m_rays.getSize();
    m_contacts.setSize(numRays);
    for (int i = 0; i < numRays; i++) {
        m_contacts[i].m_isValid = false;
    }
}

// Makes an agent.
hkCollisionAgent* hkMultiRayConvexAgent::create(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                                const hkCollisionInput& input, hkContactManager* manager)
{
    return new hkMultiRayConvexAgent(bodyA, bodyB, input, manager);
}

// Forgets the contacts and deletes the agent.
void hkMultiRayConvexAgent::cleanup()
{
    int numRays = m_contacts.getSize();
    for (int i = 0; i < numRays; i++) {
        if (m_contacts[i].m_isValid) {
            m_manager->removeContactPoint(m_contacts[i].m_contactId);
        }
    }
    delete this;
}

// Tells a dispatcher the functions for bundles of rays with convex shapes. The name is invented.
void hkRegisterMultiRayConvexAgent(hkCollisionDispatcher* dispatcher)
{
    hkAgentFunctions functions;
    functions.m_create = hkFlippedCastAgent<hkMultiRayConvexAgent>::create;
    functions.m_findPenetrations = hkFlippedAgent<hkMultiRayConvexAgent>::findPenetrations;
    functions.m_findClosestPoints = hkFlippedAgent<hkMultiRayConvexAgent>::findClosestPoints;
    functions.m_findCastContacts = hkFlippedAgent<hkMultiRayConvexAgent>::findCastContacts;
    dispatcher->registerAgent(functions, HK_SHAPE_CONVEX, HK_SHAPE_MULTI_RAY);
    functions.m_create = hkMultiRayConvexAgent::create;
    functions.m_findPenetrations = hkMultiRayConvexAgent::findPenetrations;
    functions.m_findClosestPoints = hkMultiRayConvexAgent::findClosestPoints;
    functions.m_findCastContacts = hkMultiRayConvexAgent::findCastContacts;
    dispatcher->registerAgent(functions, HK_SHAPE_MULTI_RAY, HK_SHAPE_CONVEX);
}
