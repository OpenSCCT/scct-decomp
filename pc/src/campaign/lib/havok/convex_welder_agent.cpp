// convex_welder_agent.cpp -- the contacts of a hkConvexWelderShape
//
// The names of the classes and their members are invented.
#include "collision_dispatcher.h"
#include "flipped_agent.h"

// The contacts of a hkConvexWelderShape: those of the shape it welds.
class hkConvexWelderAgent : public hkCollisionAgent {
public:
    HK_COUNTED_ALLOCATION(HK_USE_AGENT)

    hkConvexWelderAgent(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB, const hkCollisionInput& input,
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

// Makes an agent.
hkCollisionAgent* hkConvexWelderAgent::create(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                              const hkCollisionInput& input, hkContactManager* manager)
{
    return new hkConvexWelderAgent(bodyA, bodyB, input, manager);
}

// Deletes the agent of the part and the agent.
void hkConvexWelderAgent::cleanup()
{
    m_childAgent->cleanup();
    delete this;
}

// Leaves the collision to the agent of the part.
void hkConvexWelderAgent::processCollision(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                           const hkCollisionInput& input, hkProcessResult& result)
{
    const hkConvexWelderShape* shape = static_cast<const hkConvexWelderShape*>(bodyA.m_shape);
    hkCollisionBody child(bodyA.m_motion, &bodyA);
    const hkShape* childShape = shape->m_compoundShape;
    child.m_shapeKey = bodyA.m_shapeKey;
    child.m_shape = childShape;
    m_childAgent->processCollision(child, bodyB, input, result);
}

// Leaves the cast to the agent of the part.
void hkConvexWelderAgent::linearCast(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                     const hkLinearCastInput& input, hkPointCollector& collector,
                                     hkPointCollector* startCollector)
{
    const hkConvexWelderShape* shape = static_cast<const hkConvexWelderShape*>(bodyA.m_shape);
    hkCollisionBody child(bodyA.m_motion, &bodyA);
    const hkShape* childShape = shape->m_compoundShape;
    child.m_shapeKey = bodyA.m_shapeKey;
    child.m_shape = childShape;
    m_childAgent->linearCast(child, bodyB, input, collector, startCollector);
}

// Lets the dispatcher find the function for the part.
void hkConvexWelderAgent::findCastContacts(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                           const hkLinearCastInput& input, hkPointCollector& collector,
                                           hkPointCollector* startCollector)
{
    const hkConvexWelderShape* shape = static_cast<const hkConvexWelderShape*>(bodyA.m_shape);
    hkCollisionBody child(bodyA.m_motion, &bodyA);
    const hkShape* childShape = shape->m_compoundShape;
    child.m_shapeKey = bodyA.m_shapeKey;
    child.m_shape = childShape;
    input.m_dispatcher->getCastFunction(childShape->getType(), bodyB.m_shape->getType())(
        child, bodyB, input, collector, startCollector);
}

// Leaves the closest points to the agent of the part.
void hkConvexWelderAgent::getClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                           const hkCollisionInput& input, hkPointCollector& collector)
{
    const hkConvexWelderShape* shape = static_cast<const hkConvexWelderShape*>(bodyA.m_shape);
    hkCollisionBody child(bodyA.m_motion, &bodyA);
    const hkShape* childShape = shape->m_compoundShape;
    child.m_shapeKey = bodyA.m_shapeKey;
    child.m_shape = childShape;
    m_childAgent->getClosestPoints(child, bodyB, input, collector);
}

// Lets the dispatcher find the function for the part.
void hkConvexWelderAgent::findClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                            const hkCollisionInput& input, hkPointCollector& collector)
{
    const hkConvexWelderShape* shape = static_cast<const hkConvexWelderShape*>(bodyA.m_shape);
    hkCollisionBody child(bodyA.m_motion, &bodyA);
    const hkShape* childShape = shape->m_compoundShape;
    child.m_shapeKey = bodyA.m_shapeKey;
    child.m_shape = childShape;
    input.m_dispatcher->getClosestPointFunction(childShape->getType(), bodyB.m_shape->getType())(
        child, bodyB, input, collector);
}

// Leaves the penetrations to the agent of the part.
void hkConvexWelderAgent::getPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                          const hkCollisionInput& input, hkPenetrationCollector& collector)
{
    const hkConvexWelderShape* shape = static_cast<const hkConvexWelderShape*>(bodyA.m_shape);
    hkCollisionBody child(bodyA.m_motion, &bodyA);
    const hkShape* childShape = shape->m_compoundShape;
    child.m_shapeKey = bodyA.m_shapeKey;
    child.m_shape = childShape;
    m_childAgent->getPenetrations(child, bodyB, input, collector);
}

// Lets the dispatcher find the function for the part.
void hkConvexWelderAgent::findPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                           const hkCollisionInput& input, hkPenetrationCollector& collector)
{
    const hkConvexWelderShape* shape = static_cast<const hkConvexWelderShape*>(bodyA.m_shape);
    hkCollisionBody child(bodyA.m_motion, &bodyA);
    const hkShape* childShape = shape->m_compoundShape;
    child.m_shapeKey = bodyA.m_shapeKey;
    child.m_shape = childShape;
    input.m_dispatcher->getPenetrationFunction(childShape->getType(), bodyB.m_shape->getType())(
        child, bodyB, input, collector);
}

// Hands the change of the filter on to the agent of the part.
void hkConvexWelderAgent::updateFilter(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                       const hkCollisionInput& input)
{
    const hkConvexWelderShape* shape = static_cast<const hkConvexWelderShape*>(bodyA.m_shape);
    hkCollisionBody child(bodyA.m_motion, &bodyA);
    const hkShape* childShape = shape->m_compoundShape;
    child.m_shapeKey = bodyA.m_shapeKey;
    child.m_shape = childShape;
    m_childAgent->updateFilter(child, bodyB, input);
}

// Tells a dispatcher the functions for welded shapes. The name is invented.
void hkRegisterConvexWelderAgent(hkCollisionDispatcher* dispatcher)
{
    hkAgentFunctions functions;
    functions.m_create = hkFlippedCastAgent<hkConvexWelderAgent>::create;
    functions.m_findPenetrations = hkFlippedAgent<hkConvexWelderAgent>::findPenetrations;
    functions.m_findClosestPoints = hkFlippedAgent<hkConvexWelderAgent>::findClosestPoints;
    functions.m_findCastContacts = hkFlippedAgent<hkConvexWelderAgent>::findCastContacts;
    dispatcher->registerAgent(functions, HK_SHAPE_ANY, HK_SHAPE_CONVEX_WELDER);
    functions.m_create = hkConvexWelderAgent::create;
    functions.m_findPenetrations = hkConvexWelderAgent::findPenetrations;
    functions.m_findClosestPoints = hkConvexWelderAgent::findClosestPoints;
    functions.m_findCastContacts = hkConvexWelderAgent::findCastContacts;
    dispatcher->registerAgent(functions, HK_SHAPE_CONVEX_WELDER, HK_SHAPE_ANY);
}
