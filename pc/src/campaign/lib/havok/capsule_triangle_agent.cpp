// capsule_triangle_agent.cpp -- the contacts of a capsule and a triangle
//
// The names of the classes and their members are invented.
#include "collision_dispatcher.h"
#include "flipped_agent.h"
#include "triangle_distance.h"

// The contacts of a capsule and a triangle: one for each end of the capsule and one between them.
class hkCapsuleTriangleAgent : public hkCollisionAgent {
public:
    HK_COUNTED_ALLOCATION(HK_USE_AGENT)

    hkCapsuleTriangleAgent(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB, const hkCollisionInput& input,
                           hkContactManager* manager)
        : hkCollisionAgent(manager)
    {
        m_contactIds[0] = 0xffff;
        m_contactIds[1] = 0xffff;
        m_contactIds[2] = 0xffff;
        const hkTriangleShape* triangle = static_cast<const hkTriangleShape*>(bodyB.m_shape);
        hkSetTriangleEdgeCache(&triangle->m_vertexA, m_cache);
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
    static void findPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                 const hkCollisionInput& input, hkPenetrationCollector& collector);
    static void findClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                  const hkCollisionInput& input, hkPointCollector& collector);

    // For each contact; 0xffff without one.
    unsigned short m_contactIds[3];
    hkTriangleEdgeCache m_cache;
};

// Forgets the contacts and deletes the agent.
void hkCapsuleTriangleAgent::cleanup()
{
    for (int i = 0; i < 3; i++) {
        if (m_contactIds[i] != 0xffff) {
            m_manager->removeContactPoint(m_contactIds[i]);
        }
    }
    delete this;
}

// Makes an agent.
hkCollisionAgent* hkCapsuleTriangleAgent::create(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                                 const hkCollisionInput& input, hkContactManager* manager)
{
    return new hkCapsuleTriangleAgent(bodyA, bodyB, input, manager);
}

// Tells a dispatcher the functions for capsules with triangles. The name is invented.
void hkRegisterCapsuleTriangleAgent(hkCollisionDispatcher* dispatcher)
{
    hkAgentFunctions functions;
    functions.m_create = hkFlippedAgent<hkCapsuleTriangleAgent>::create;
    functions.m_findPenetrations = hkFlippedAgent<hkCapsuleTriangleAgent>::findPenetrations;
    functions.m_findClosestPoints = hkFlippedAgent<hkCapsuleTriangleAgent>::findClosestPoints;
    functions.m_findCastContacts = hkFlippedAgent<hkCapsuleTriangleAgent>::findCastContacts;
    dispatcher->registerAgent(functions, HK_SHAPE_TRIANGLE, HK_SHAPE_CAPSULE);
    functions.m_create = hkCapsuleTriangleAgent::create;
    functions.m_findPenetrations = hkCapsuleTriangleAgent::findPenetrations;
    functions.m_findClosestPoints = hkCapsuleTriangleAgent::findClosestPoints;
    functions.m_findCastContacts = hkCapsuleTriangleAgent::findCastContacts;
    dispatcher->registerAgent(functions, HK_SHAPE_CAPSULE, HK_SHAPE_TRIANGLE);
}
