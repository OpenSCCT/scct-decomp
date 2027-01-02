// sphere_triangle_agent.h -- the contact of a sphere and a triangle
//
// The names of the classes and their members are invented.
#ifndef CAMPAIGN_LIB_HAVOK_SPHERE_TRIANGLE_AGENT_H
#define CAMPAIGN_LIB_HAVOK_SPHERE_TRIANGLE_AGENT_H

#include "collision.h"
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

#endif // CAMPAIGN_LIB_HAVOK_SPHERE_TRIANGLE_AGENT_H
