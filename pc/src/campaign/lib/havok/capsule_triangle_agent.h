// capsule_triangle_agent.h -- the contacts of a capsule and a triangle
//
// The names of the classes and their members are invented.
#ifndef CAMPAIGN_LIB_HAVOK_CAPSULE_TRIANGLE_AGENT_H
#define CAMPAIGN_LIB_HAVOK_CAPSULE_TRIANGLE_AGENT_H

#include "collision.h"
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

    // Finds the three points of a capsule on a triangle (0x51bb10).
    static void findManifold(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                             const hkCollisionInput& input, const hkTriangleEdgeCache& cache, int kind,
                             hkProcessPoint* points);

    // For each contact; 0xffff without one.
    unsigned short m_contactIds[3];
    hkTriangleEdgeCache m_cache;
};

#endif // CAMPAIGN_LIB_HAVOK_CAPSULE_TRIANGLE_AGENT_H
