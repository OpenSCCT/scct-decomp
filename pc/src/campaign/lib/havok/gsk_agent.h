// gsk_agent.h -- the contacts of two convex shapes
//
// "TtGsk" is a timer text in retail. The names of the classes and their members are invented.
#ifndef CAMPAIGN_LIB_HAVOK_GSK_AGENT_H
#define CAMPAIGN_LIB_HAVOK_GSK_AGENT_H

#include "collision.h"
#include "gsk_machine.h"
#include "gsk_manifold.h"

// The contacts of two convex shapes: up to four points, one of which is found anew each time.
class hkGskAgent : public hkCollisionAgent {
public:
    HK_COUNTED_ALLOCATION(HK_USE_AGENT)

    hkGskAgent(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB, hkContactManager* manager);

    virtual void getPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                 const hkCollisionInput& input, hkPenetrationCollector& collector);
    virtual void getClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                  const hkCollisionInput& input, hkPointCollector& collector);
    virtual void processCollision(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                  const hkCollisionInput& input, hkProcessResult& result);
    virtual void cleanup();
    // The nearest points of the two shapes. Returns false when they are too far from each other.
    virtual hkBool getContact(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                              const hkCollisionInput& input, hkGskContact& contact);

    static hkCollisionAgent* create(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                    const hkCollisionInput& input, hkContactManager* manager);
    static void findPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                 const hkCollisionInput& input, hkPenetrationCollector& collector);
    static void findClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                  const hkCollisionInput& input, hkPointCollector& collector);

    // What getContact does; the other functions have it inside.
    hkBool searchContact(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB, const hkCollisionInput& input,
                         hkGskContact& contact);
    // The same without an agent.
    static hkBool findContact(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                              const hkTransform& transform, const hkCollisionInput& input, hkGskCache& cache,
                              hkGskContact& contact);

    hkGskCache m_cache;
    int m_numPoints;
    // A direction that parted the shapes, with the distance along it, or a negative number.
    hkVector4 m_separatingAxis;
    hkManifoldPoint m_points[4];
};

#endif // CAMPAIGN_LIB_HAVOK_GSK_AGENT_H
