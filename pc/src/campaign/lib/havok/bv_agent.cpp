// bv_agent.cpp -- the contacts of a hkBvShape
//
// The names of the classes and their members are invented.
#include "collision_dispatcher.h"
#include "flipped_agent.h"
#include "point_collectors.h"

// The contacts of a hkBvShape: those of its part while the bounding shape touches the other body.
class hkBvAgent : public hkCollisionAgent {
public:
    HK_COUNTED_ALLOCATION(HK_USE_AGENT)

    hkBvAgent(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB, const hkCollisionInput& input,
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

    hkCollisionAgent* m_boundingAgent;

    // The agent for the part, 0 while the bounding shape touches nothing.
    hkCollisionAgent* m_childAgent;
};

// Makes the agent of the bounding shape.
hkBvAgent::hkBvAgent(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                     const hkCollisionInput& input, hkContactManager* manager)
    : hkCollisionAgent(manager)
{
    const hkBvShape* shape = static_cast<const hkBvShape*>(bodyA.m_shape);
    hkCollisionBody child;
    child.m_parent = &bodyA;
    child.m_motion = bodyA.m_motion;
    child.setShape(shape->m_boundingShape);
    m_boundingAgent = input.m_dispatcher->createAgent(child, bodyB, input, manager);
    m_childAgent = 0;
}

// Makes an agent.
hkCollisionAgent* hkBvAgent::create(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                    const hkCollisionInput& input, hkContactManager* manager)
{
    return new hkBvAgent(bodyA, bodyB, input, manager);
}

// Deletes the agents of the two shapes and the agent.
void hkBvAgent::cleanup()
{
    m_boundingAgent->cleanup();
    if (m_childAgent != 0) {
        m_childAgent->cleanup();
        m_childAgent = 0;
    }
    delete this;
}

// Lets the agent of the part work while the bounding shape touches the other body.
void hkBvAgent::processCollision(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                 const hkCollisionInput& input, hkProcessResult& result)
{
    HK_TIMER_LIST_BEGIN("hkBvAgent");
    const hkBvShape* shape = static_cast<const hkBvShape*>(bodyA.m_shape);
    hkCollisionBody child;
    child.m_parent = &bodyA;
    child.m_motion = bodyA.m_motion;
    child.setShape(shape->m_boundingShape);
    hkFlagPenetrationCollector bounding;
    m_boundingAgent->getPenetrations(child, bodyB, input, bounding);
    if (bounding.m_earlyOut) {
        HK_TIMER_SPLIT("child");
        child.setShape(shape->m_childShape);
        if (m_childAgent == 0) {
            m_childAgent = input.m_dispatcher->createAgent(child, bodyB, input, m_manager);
        }
        m_childAgent->processCollision(child, bodyB, input, result);
    } else if (m_childAgent != 0) {
        m_childAgent->cleanup();
        m_childAgent = 0;
    }
    HK_TIMER_LIST_END();
}

// Lets the agent of the part work while the bounding shape touches the other body.
void hkBvAgent::getClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                 const hkCollisionInput& input, hkPointCollector& collector)
{
    HK_TIMER_LIST_BEGIN("hkBvAgent");
    const hkBvShape* shape = static_cast<const hkBvShape*>(bodyA.m_shape);
    hkCollisionBody child;
    child.m_parent = &bodyA;
    child.m_motion = bodyA.m_motion;
    child.setShape(shape->m_boundingShape);
    {
        hkFlagPenetrationCollector bounding;
        m_boundingAgent->getPenetrations(child, bodyB, input, bounding);
        if (bounding.m_earlyOut) {
            HK_TIMER_SPLIT("child");
            child.setShape(shape->m_childShape);
            if (m_childAgent == 0) {
                m_childAgent = input.m_dispatcher->createAgent(child, bodyB, input, m_manager);
            }
            m_childAgent->getClosestPoints(child, bodyB, input, collector);
        } else if (m_childAgent != 0) {
            m_childAgent->cleanup();
            m_childAgent = 0;
        }
    }
    HK_TIMER_LIST_END();
}

// Lets the agent of the part work while the bounding shape touches the other body.
void hkBvAgent::linearCast(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                           const hkLinearCastInput& input, hkPointCollector& collector,
                           hkPointCollector* startCollector)
{
    HK_TIMER_LIST_BEGIN("hkBvAgent");
    const hkBvShape* shape = static_cast<const hkBvShape*>(bodyA.m_shape);
    hkCollisionBody child;
    child.m_parent = &bodyA;
    child.m_motion = bodyA.m_motion;
    child.setShape(shape->m_boundingShape);
    hkClosestPointCollector bounding;
    m_boundingAgent->linearCast(child, bodyB, input, bounding, &bounding);
    if (bounding.m_hasHit) {
        HK_TIMER_SPLIT("child");
        child.setShape(shape->m_childShape);
        if (m_childAgent == 0) {
            m_childAgent = input.m_dispatcher->createAgent(child, bodyB, input, m_manager);
        }
        m_childAgent->linearCast(child, bodyB, input, collector, startCollector);
    } else if (m_childAgent != 0) {
        m_childAgent->cleanup();
        m_childAgent = 0;
    }
    HK_TIMER_LIST_END();
}

// Leaves the penetrations to the agent of the bounding shape.
void hkBvAgent::getPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                const hkCollisionInput& input, hkPenetrationCollector& collector)
{
    HK_TIMER_BEGIN("hkBvAgent");
    const hkBvShape* shape = static_cast<const hkBvShape*>(bodyA.m_shape);
    hkCollisionBody child;
    child.m_parent = &bodyA;
    child.m_motion = bodyA.m_motion;
    child.setShape(shape->m_boundingShape);
    m_boundingAgent->getPenetrations(child, bodyB, input, collector);
    HK_TIMER_END();
}

// Hands the change of the filter on to the two agents.
void hkBvAgent::updateFilter(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                             const hkCollisionInput& input)
{
    const hkBvShape* shape = static_cast<const hkBvShape*>(bodyA.m_shape);
    hkCollisionBody child;
    child.m_parent = &bodyA;
    child.m_motion = bodyA.m_motion;
    child.setShape(shape->m_boundingShape);
    m_boundingAgent->updateFilter(child, bodyB, input);
    if (m_childAgent != 0) {
        child.setShape(shape->m_childShape);
        m_childAgent->updateFilter(child, bodyB, input);
    }
}

// Lets the dispatcher find the function for the bounding shape.
void hkBvAgent::findPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                 const hkCollisionInput& input, hkPenetrationCollector& collector)
{
    HK_TIMER_BEGIN("hkBvAgent");
    const hkBvShape* shape = static_cast<const hkBvShape*>(bodyA.m_shape);
    hkCollisionBody child;
    child.m_parent = &bodyA;
    child.m_motion = bodyA.m_motion;
    child.setShape(shape->m_boundingShape);
    int typeA = child.m_shape->getType();
    int typeB = bodyB.m_shape->getType();
    input.m_dispatcher->getPenetrationFunction(typeA, typeB)(child, bodyB, input, collector);
    HK_TIMER_END();
}

// Asks the function for the part if the bounding shape touches the other body.
void hkBvAgent::findClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                  const hkCollisionInput& input, hkPointCollector& collector)
{
    HK_TIMER_LIST_BEGIN("hkBvAgent");
    {
        const hkBvShape* shape = static_cast<const hkBvShape*>(bodyA.m_shape);
        hkCollisionBody child;
        child.m_parent = &bodyA;
        child.m_motion = bodyA.m_motion;
        child.setShape(shape->m_boundingShape);
        int typeA = child.m_shape->getType();
        int typeB = bodyB.m_shape->getType();
        hkPenetrationFunction find = input.m_dispatcher->getPenetrationFunction(typeA, typeB);
        hkFlagPenetrationCollector bounding;
        find(child, bodyB, input, bounding);
        if (bounding.m_earlyOut) {
            HK_TIMER_SPLIT("child");
            child.setShape(shape->m_childShape);
            input.m_dispatcher->getClosestPointFunction(child.m_shape->getType(), typeB)(child, bodyB, input, collector);
        }
    }
    HK_TIMER_LIST_END();
}

// Asks the function for the part if the bounding shape touches the other body.
void hkBvAgent::findCastContacts(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                 const hkLinearCastInput& input, hkPointCollector& collector,
                                 hkPointCollector* startCollector)
{
    HK_TIMER_LIST_BEGIN("hkBvAgent");
    {
        const hkBvShape* shape = static_cast<const hkBvShape*>(bodyA.m_shape);
        hkCollisionBody child;
        child.m_parent = &bodyA;
        child.m_motion = bodyA.m_motion;
        child.setShape(shape->m_boundingShape);
        int typeA = child.m_shape->getType();
        int typeB = bodyB.m_shape->getType();
        hkCastFunction find = input.m_dispatcher->getCastFunction(typeA, typeB);
        hkClosestPointCollector bounding;
        find(child, bodyB, input, bounding, &bounding);
        if (bounding.m_hasHit) {
            HK_TIMER_SPLIT("child");
            child.setShape(shape->m_childShape);
            input.m_dispatcher->getCastFunction(child.m_shape->getType(), typeB)(child, bodyB, input, collector, startCollector);
        }
    }
    HK_TIMER_LIST_END();
}

// Tells a dispatcher the functions for shapes with a bounding shape. The name is invented.
void hkRegisterBvAgent(hkCollisionDispatcher* dispatcher)
{
    hkAgentFunctions functions;
    functions.m_create = hkFlippedCastAgent<hkBvAgent>::create;
    functions.m_findPenetrations = hkFlippedAgent<hkBvAgent>::findPenetrations;
    functions.m_findClosestPoints = hkFlippedAgent<hkBvAgent>::findClosestPoints;
    functions.m_findCastContacts = hkFlippedAgent<hkBvAgent>::findCastContacts;
    dispatcher->registerAgent(functions, HK_SHAPE_ANY, HK_SHAPE_BV);
    functions.m_create = hkBvAgent::create;
    functions.m_findPenetrations = hkBvAgent::findPenetrations;
    functions.m_findClosestPoints = hkBvAgent::findClosestPoints;
    functions.m_findCastContacts = hkBvAgent::findCastContacts;
    dispatcher->registerAgent(functions, HK_SHAPE_BV, HK_SHAPE_ANY);
}
