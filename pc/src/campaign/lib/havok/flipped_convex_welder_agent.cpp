// flipped_convex_welder_agent.cpp -- how the agent of a hkConvexWelderShape starts, and its searches with the bodies exchanged
//
// The names of the classes and their members are invented.
#include "collision_dispatcher.h"
#include "flipped_agent.h"

// VIEW: hkConvexWelderAgent with the functions that retail has inside those of the exchanged agents, to be joined with
// convex_welder_agent.cpp
//
// The contacts of a hkConvexWelderShape: those of the shape it welds.
class hkConvexWelderAgent : public hkCollisionAgent {
public:
    HK_COUNTED_ALLOCATION(HK_USE_AGENT)

    hkConvexWelderAgent(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB, const hkCollisionInput& input,
                        hkContactManager* manager);

    __forceinline virtual void getPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                 const hkCollisionInput& input, hkPenetrationCollector& collector)
    {
        const hkConvexWelderShape* shape = static_cast<const hkConvexWelderShape*>(bodyA.m_shape);
        hkCollisionBody child(bodyA.m_motion, &bodyA);
        child.setShape(shape->m_compoundShape);
        m_childAgent->getPenetrations(child, bodyB, input, collector);
    }
    __forceinline virtual void getClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                  const hkCollisionInput& input, hkPointCollector& collector)
    {
        const hkConvexWelderShape* shape = static_cast<const hkConvexWelderShape*>(bodyA.m_shape);
        hkCollisionBody child(bodyA.m_motion, &bodyA);
        child.setShape(shape->m_compoundShape);
        m_childAgent->getClosestPoints(child, bodyB, input, collector);
    }
    __forceinline virtual void linearCast(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                            const hkLinearCastInput& input, hkPointCollector& collector,
                            hkPointCollector* startCollector)
    {
        const hkConvexWelderShape* shape = static_cast<const hkConvexWelderShape*>(bodyA.m_shape);
        hkCollisionBody child(bodyA.m_motion, &bodyA);
        child.setShape(shape->m_compoundShape);
        m_childAgent->linearCast(child, bodyB, input, collector, startCollector);
    }
    virtual void processCollision(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                  const hkCollisionInput& input, hkProcessResult& result);
    virtual void cleanup();
    virtual void updateFilter(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                              const hkCollisionInput& input);

    static hkCollisionAgent* create(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                    const hkCollisionInput& input, hkContactManager* manager);
    static void findPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                 const hkCollisionInput& input, hkPenetrationCollector& collector);
    static void findClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                  const hkCollisionInput& input, hkPointCollector& collector);
    static void findCastContacts(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                 const hkLinearCastInput& input, hkPointCollector& collector,
                                 hkPointCollector* startCollector);

    // The agent for the part of the first shape.
    hkCollisionAgent* m_childAgent;
};

// Makes the agent of the part.
hkConvexWelderAgent::hkConvexWelderAgent(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                         const hkCollisionInput& input, hkContactManager* manager)
    : hkCollisionAgent(manager)
{
    const hkConvexWelderShape* shape = static_cast<const hkConvexWelderShape*>(bodyA.m_shape);
    hkCollisionBody child;
    child.m_parent = &bodyA;
    child.m_motion = bodyA.m_motion;
    child.setShape(shape->m_compoundShape);
    m_childAgent = input.m_dispatcher->createAgent(child, bodyB, input, manager);
}

// Finds the penetrations with the bodies exchanged.
template void hkFlippedAgent<hkConvexWelderAgent>::getPenetrations(const hkCollisionBody& bodyA,
                                                                  const hkCollisionBody& bodyB,
                                                                  const hkCollisionInput& input,
                                                                  hkPenetrationCollector& collector);
// Finds the closest points with the bodies exchanged.
template void hkFlippedAgent<hkConvexWelderAgent>::getClosestPoints(const hkCollisionBody& bodyA,
                                                                   const hkCollisionBody& bodyB,
                                                                   const hkCollisionInput& input,
                                                                   hkPointCollector& collector);
// Casts the second body against the first.
template void hkFlippedCastAgent<hkConvexWelderAgent>::linearCast(const hkCollisionBody& bodyA,
                                                                 const hkCollisionBody& bodyB,
                                                                 const hkLinearCastInput& input,
                                                                 hkPointCollector& collector,
                                                                 hkPointCollector* startCollector);
