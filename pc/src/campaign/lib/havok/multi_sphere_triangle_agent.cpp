// multi_sphere_triangle_agent.cpp -- the contacts of a group of spheres and a triangle
//
// The names of the classes and their members are invented.
#include "collision_dispatcher.h"
#include "flipped_agent.h"
#include "triangle_distance.h"

// The contacts of a hkMultiSphereShape and a triangle: one for each sphere.
class hkMultiSphereTriangleAgent : public hkCollisionAgent {
public:
    HK_COUNTED_ALLOCATION(HK_USE_AGENT)

    hkMultiSphereTriangleAgent(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB, const hkCollisionInput& input,
                               hkContactManager* manager)
        : hkCollisionAgent(manager)
    {
        for (int i = 0; i < 8; i++) {
            m_contactIds[i] = 0xffff;
        }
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
    static void findPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                 const hkCollisionInput& input, hkPenetrationCollector& collector);
    static void findClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                  const hkCollisionInput& input, hkPointCollector& collector);

    hkTriangleDistanceCache m_cache;
    // For each sphere; 0xffff without a contact.
    unsigned short m_contactIds[8];
};

// Forgets the contacts and deletes the agent.
void hkMultiSphereTriangleAgent::cleanup()
{
    for (int i = 0; i < 8; i++) {
        if (m_contactIds[i] != 0xffff) {
            m_manager->removeContactPoint(m_contactIds[i]);
        }
    }
    delete this;
}

// Makes an agent.
hkCollisionAgent* hkMultiSphereTriangleAgent::create(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                                     const hkCollisionInput& input, hkContactManager* manager)
{
    return new hkMultiSphereTriangleAgent(bodyA, bodyB, input, manager);
}

// Tells a dispatcher the functions for groups of spheres with triangles. The name is invented.
void hkRegisterMultiSphereTriangleAgent(hkCollisionDispatcher* dispatcher)
{
    hkAgentFunctions functions;
    functions.m_create = hkFlippedAgent<hkMultiSphereTriangleAgent>::create;
    functions.m_findPenetrations = hkFlippedAgent<hkMultiSphereTriangleAgent>::findPenetrations;
    functions.m_findClosestPoints = hkFlippedAgent<hkMultiSphereTriangleAgent>::findClosestPoints;
    functions.m_findCastContacts = hkFlippedAgent<hkMultiSphereTriangleAgent>::findCastContacts;
    dispatcher->registerAgent(functions, HK_SHAPE_TRIANGLE, HK_SHAPE_MULTI_SPHERE);
    functions.m_create = hkMultiSphereTriangleAgent::create;
    functions.m_findPenetrations = hkMultiSphereTriangleAgent::findPenetrations;
    functions.m_findClosestPoints = hkMultiSphereTriangleAgent::findClosestPoints;
    functions.m_findCastContacts = hkMultiSphereTriangleAgent::findCastContacts;
    dispatcher->registerAgent(functions, HK_SHAPE_MULTI_SPHERE, HK_SHAPE_TRIANGLE);
}
