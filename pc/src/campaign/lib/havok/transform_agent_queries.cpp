// transform_agent_queries.cpp -- what the agent of a hkTransformShape asks the agent of its part
//
// The names of the class and its members are invented.
#include "collision_dispatcher.h"

// The contacts of a hkTransformShape: those of its part in the right place.
// VIEW: the class of transform_agent.cpp, to be joined with a header of its own
class hkTransformAgent : public hkCollisionAgent {
public:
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

// FAKEMATCH: bodyA.m_motion->m_transform, which retail reads from the body again after the two centers.
__forceinline const hkTransform& getTransform(const hkCollisionBody& body)
{
    return (*reinterpret_cast<const hkMotionState* const volatile*>(&body.m_motion))->m_transform;
}

// Leaves the collision to the agent of the part.
void hkTransformAgent::processCollision(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                        const hkCollisionInput& input, hkProcessResult& result)
{
    const hkTransformShape* shape = static_cast<const hkTransformShape*>(bodyA.m_shape);
    hkMotionState motion;
    motion.m_centerBefore = bodyA.m_motion->m_centerBefore;
    motion.m_centerAfter = bodyA.m_motion->m_centerAfter;
    motion.m_transform.setMul(getTransform(bodyA), shape->m_transform);
    hkCollisionBody child;
    child.m_parent = &bodyA;
    child.m_motion = &motion;
    child.setShape(shape->m_childShape);
    m_childAgent->processCollision(child, bodyB, input, result);
}

// Leaves the cast to the agent of the part.
void hkTransformAgent::linearCast(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                  const hkLinearCastInput& input, hkPointCollector& collector,
                                  hkPointCollector* startCollector)
{
    const hkTransformShape* shape = static_cast<const hkTransformShape*>(bodyA.m_shape);
    hkMotionState motion;
    motion.m_centerBefore = bodyA.m_motion->m_centerBefore;
    motion.m_centerAfter = bodyA.m_motion->m_centerAfter;
    motion.m_transform.setMul(getTransform(bodyA), shape->m_transform);
    hkCollisionBody child;
    child.m_parent = &bodyA;
    child.m_motion = &motion;
    child.setShape(shape->m_childShape);
    m_childAgent->linearCast(child, bodyB, input, collector, startCollector);
}

// Lets the dispatcher find the function for the part.
void hkTransformAgent::findCastContacts(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                        const hkLinearCastInput& input, hkPointCollector& collector,
                                        hkPointCollector* startCollector)
{
    const hkTransformShape* shape = static_cast<const hkTransformShape*>(bodyA.m_shape);
    hkMotionState motion;
    motion.m_centerBefore = bodyA.m_motion->m_centerBefore;
    motion.m_centerAfter = bodyA.m_motion->m_centerAfter;
    motion.m_transform.setMul(getTransform(bodyA), shape->m_transform);
    hkCollisionBody child;
    child.m_parent = &bodyA;
    child.m_motion = &motion;
    child.setShape(shape->m_childShape);
    int typeA = child.m_shape->getType();
    int typeB = bodyB.m_shape->getType();
    input.m_dispatcher->getCastFunction(typeA, typeB)(
        child, bodyB, input, collector, startCollector);
}

// Leaves the closest points to the agent of the part.
void hkTransformAgent::getClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                        const hkCollisionInput& input, hkPointCollector& collector)
{
    const hkTransformShape* shape = static_cast<const hkTransformShape*>(bodyA.m_shape);
    hkMotionState motion;
    motion.m_centerBefore = bodyA.m_motion->m_centerBefore;
    motion.m_centerAfter = bodyA.m_motion->m_centerAfter;
    motion.m_transform.setMul(getTransform(bodyA), shape->m_transform);
    hkCollisionBody child;
    child.m_parent = &bodyA;
    child.m_motion = &motion;
    child.setShape(shape->m_childShape);
    m_childAgent->getClosestPoints(child, bodyB, input, collector);
}

// Lets the dispatcher find the function for the part.
void hkTransformAgent::findClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                         const hkCollisionInput& input, hkPointCollector& collector)
{
    const hkTransformShape* shape = static_cast<const hkTransformShape*>(bodyA.m_shape);
    hkMotionState motion;
    motion.m_centerBefore = bodyA.m_motion->m_centerBefore;
    motion.m_centerAfter = bodyA.m_motion->m_centerAfter;
    motion.m_transform.setMul(getTransform(bodyA), shape->m_transform);
    hkCollisionBody child;
    child.m_parent = &bodyA;
    child.m_motion = &motion;
    child.setShape(shape->m_childShape);
    int typeA = child.m_shape->getType();
    int typeB = bodyB.m_shape->getType();
    input.m_dispatcher->getClosestPointFunction(typeA, typeB)(
        child, bodyB, input, collector);
}

// Leaves the penetrations to the agent of the part.
void hkTransformAgent::getPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                       const hkCollisionInput& input, hkPenetrationCollector& collector)
{
    const hkTransformShape* shape = static_cast<const hkTransformShape*>(bodyA.m_shape);
    hkMotionState motion;
    motion.m_centerBefore = bodyA.m_motion->m_centerBefore;
    motion.m_centerAfter = bodyA.m_motion->m_centerAfter;
    motion.m_transform.setMul(getTransform(bodyA), shape->m_transform);
    hkCollisionBody child;
    child.m_parent = &bodyA;
    child.m_motion = &motion;
    child.setShape(shape->m_childShape);
    m_childAgent->getPenetrations(child, bodyB, input, collector);
}

// Lets the dispatcher find the function for the part.
void hkTransformAgent::findPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                        const hkCollisionInput& input, hkPenetrationCollector& collector)
{
    const hkTransformShape* shape = static_cast<const hkTransformShape*>(bodyA.m_shape);
    hkMotionState motion;
    motion.m_centerBefore = bodyA.m_motion->m_centerBefore;
    motion.m_centerAfter = bodyA.m_motion->m_centerAfter;
    motion.m_transform.setMul(getTransform(bodyA), shape->m_transform);
    hkCollisionBody child;
    child.m_parent = &bodyA;
    child.m_motion = &motion;
    child.setShape(shape->m_childShape);
    int typeA = child.m_shape->getType();
    int typeB = bodyB.m_shape->getType();
    input.m_dispatcher->getPenetrationFunction(typeA, typeB)(
        child, bodyB, input, collector);
}


// Hands the change of the filter on to the agent of the part.
void hkTransformAgent::updateFilter(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                    const hkCollisionInput& input)
{
    const hkTransformShape* shape = static_cast<const hkTransformShape*>(bodyA.m_shape);
    hkMotionState motion;
    motion.m_centerBefore = bodyA.m_motion->m_centerBefore;
    motion.m_centerAfter = bodyA.m_motion->m_centerAfter;
    motion.m_transform.setMul(getTransform(bodyA), shape->m_transform);
    hkCollisionBody child;
    child.m_parent = &bodyA;
    child.m_motion = &motion;
    child.setShape(shape->m_childShape);
    m_childAgent->updateFilter(child, bodyB, input);
}
