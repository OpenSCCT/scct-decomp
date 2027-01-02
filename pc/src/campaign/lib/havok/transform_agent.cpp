// tmp_x -- the contacts of a shape in another place
//
// The names of the classes and their members are invented.
#include "collision_dispatcher.h"
#include "flipped_agent.h"

// The contacts of a hkTransformShape: those of its part in the right place.
class hkTransformAgent : public hkCollisionAgent {
public:
    HK_COUNTED_ALLOCATION(HK_USE_AGENT)

    hkTransformAgent(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB, const hkCollisionInput& input,
                     hkContactManager* manager);

    virtual void getPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                 const hkCollisionInput& input, hkPenetrationCollector& collector);
    virtual void getClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                  const hkCollisionInput& input, hkPointCollector& collector);
    virtual void linearCast(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                            const hkLinearCastInput& input, hkPointCollector& collector,
                            hkPointCollector* startCollector);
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
__forceinline hkTransformAgent::hkTransformAgent(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                   const hkCollisionInput& input, hkContactManager* manager)
    : hkCollisionAgent(manager)
{
    const hkTransformShape* shape = static_cast<const hkTransformShape*>(bodyA.m_shape);
    const hkShape* childShape = shape->m_childShape;
    hkMotionState motion(*bodyA.m_motion);
    motion.m_transform.setMul(bodyA.m_motion->m_transform, shape->m_transform);
    hkCollisionBody child(&motion, &bodyA);
    child.setShape(childShape);
    m_childAgent = input.m_dispatcher->createAgent(child, bodyB, input, manager);
}

// Makes an agent.
hkCollisionAgent* hkTransformAgent::create(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                           const hkCollisionInput& input, hkContactManager* manager)
{
    return new hkTransformAgent(bodyA, bodyB, input, manager);
}

// Deletes the agent of the part and the agent.
void hkTransformAgent::cleanup()
{
    m_childAgent->cleanup();
    delete this;
}

// Hands the change of the filter on to the agent of the part.
void hkTransformAgent::updateFilter(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                    const hkCollisionInput& input)
{
    const hkTransformShape* shape = static_cast<const hkTransformShape*>(bodyA.m_shape);
    hkMotionState motion;
    motion.m_centerBefore = bodyA.m_motion->m_centerBefore;
    motion.m_centerAfter = bodyA.m_motion->m_centerAfter;
    motion.m_transform.setMul(bodyA.m_motion->m_transform, shape->m_transform);
    hkCollisionBody child;
    child.m_parent = &bodyA;
    child.m_motion = &motion;
    child.setShape(shape->m_childShape);
    m_childAgent->updateFilter(child, bodyB, input);
}

// Tells a dispatcher the functions for shapes in another place. The name is invented.
void hkRegisterTransformAgent(hkCollisionDispatcher* dispatcher)
{
    hkAgentFunctions functions;
    functions.m_create = hkFlippedCastAgent<hkTransformAgent>::create;
    functions.m_findPenetrations = hkFlippedAgent<hkTransformAgent>::findPenetrations;
    functions.m_findClosestPoints = hkFlippedAgent<hkTransformAgent>::findClosestPoints;
    functions.m_findCastContacts = hkFlippedAgent<hkTransformAgent>::findCastContacts;
    dispatcher->registerAgent(functions, HK_SHAPE_ANY, HK_SHAPE_TRANSFORM);
    functions.m_create = hkTransformAgent::create;
    functions.m_findPenetrations = hkTransformAgent::findPenetrations;
    functions.m_findClosestPoints = hkTransformAgent::findClosestPoints;
    functions.m_findCastContacts = hkTransformAgent::findCastContacts;
    dispatcher->registerAgent(functions, HK_SHAPE_TRANSFORM, HK_SHAPE_ANY);
}
