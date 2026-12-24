// shape_collection_agent.cpp -- the contacts of a shape made of numbered shapes
//
// The names of the classes and their members are invented.
#include "collision_dispatcher.h"
#include "flipped_agent.h"
#include "shape_collection_agent.h"

// Makes an agent.
hkCollisionAgent* hkShapeCollectionAgent::create(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                                 const hkCollisionInput& input, hkContactManager* manager)
{
    return new hkShapeCollectionAgent(bodyA, bodyB, input, manager);
}

// Deletes the agents of the shapes and the agent.
void hkShapeCollectionAgent::cleanup()
{
    for (int i = 0; i < m_agents.getSize(); i++) {
        m_agents[i].m_agent->cleanup();
    }
    delete this;
}

// Lets the agent of each shape do its part.
void hkShapeCollectionAgent::processCollision(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                              const hkCollisionInput& input, hkProcessResult& result)
{
    HK_TIMER_BEGIN("ShapeCollection");
    const hkShapeCollection* shape = static_cast<const hkShapeCollection*>(bodyA.m_shape);
    hkCollisionBody child;
    child.m_parent = &bodyA;
    child.m_motion = bodyA.m_motion;
    Entry* entry = m_agents.begin();
    for (int i = m_agents.getSize() - 1; i >= 0; i--) {
        hkShapeBuffer buffer;
        int key = entry->m_shapeKey;
        child.m_shape = shape->getChildShape(key, buffer);
        child.m_shapeKey = key;
        entry->m_agent->processCollision(child, bodyB, input, result);
        entry++;
    }
    HK_TIMER_END();
}

// Lets the agent of each shape do its part.
void hkShapeCollectionAgent::getClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                              const hkCollisionInput& input, hkPointCollector& collector)
{
    HK_TIMER_BEGIN("ShapeCollection");
    const hkShapeCollection* shape = static_cast<const hkShapeCollection*>(bodyA.m_shape);
    hkCollisionBody child;
    child.m_parent = &bodyA;
    child.m_motion = bodyA.m_motion;
    Entry* entry = m_agents.begin();
    for (int i = m_agents.getSize() - 1; i >= 0; i--) {
        hkShapeBuffer buffer;
        int key = entry->m_shapeKey;
        child.m_shape = shape->getChildShape(key, buffer);
        child.m_shapeKey = key;
        entry->m_agent->getClosestPoints(child, bodyB, input, collector);
        entry++;
    }
    HK_TIMER_END();
}

// Lets an agent do its part for each shape. Retail does not go on to the next agent here.
void hkShapeCollectionAgent::linearCast(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                        const hkLinearCastInput& input, hkPointCollector& collector,
                                        hkPointCollector* startCollector)
{
    HK_TIMER_BEGIN("ShapeCollection");
    const hkShapeCollection* shape = static_cast<const hkShapeCollection*>(bodyA.m_shape);
    hkCollisionBody child;
    child.m_parent = &bodyA;
    child.m_motion = bodyA.m_motion;
    Entry* entry = m_agents.begin();
    for (int i = m_agents.getSize() - 1; i >= 0; i--) {
        hkShapeBuffer buffer;
        int key = entry->m_shapeKey;
        child.m_shape = shape->getChildShape(key, buffer);
        child.m_shapeKey = key;
        entry->m_agent->linearCast(child, bodyB, input, collector, startCollector);
    }
    HK_TIMER_END();
}

// Asks the agents of the shapes until one has found enough.
void hkShapeCollectionAgent::getPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                             const hkCollisionInput& input, hkPenetrationCollector& collector)
{
    HK_TIMER_BEGIN("ShapeCollection");
    const hkShapeCollection* shape = static_cast<const hkShapeCollection*>(bodyA.m_shape);
    hkCollisionBody child;
    child.m_parent = &bodyA;
    child.m_motion = bodyA.m_motion;
    Entry* entry = m_agents.begin();
    for (int i = m_agents.getSize() - 1; i >= 0; i--) {
        hkShapeBuffer buffer;
        int key = entry->m_shapeKey;
        child.m_shape = shape->getChildShape(key, buffer);
        child.m_shapeKey = key;
        entry->m_agent->getPenetrations(child, bodyB, input, collector);
        if (collector.m_earlyOut) {
            break;
        }
        entry++;
    }
    HK_TIMER_END();
}

// Lets the dispatcher find the function for each shape the filter allows.
void hkShapeCollectionAgent::findPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                              const hkCollisionInput& input, hkPenetrationCollector& collector)
{
    HK_TIMER_BEGIN("ShapeCollection");
    const hkShapeCollection* shape = static_cast<const hkShapeCollection*>(bodyA.m_shape);
    hkCollisionBody child;
    child.m_parent = &bodyA;
    child.m_motion = bodyA.m_motion;
    int typeB = bodyB.m_shape->getType();
    for (int key = shape->getFirstKey(); key != -1; key = shape->getNextKey(key)) {
        if (input.m_shapeFilter->isCollisionEnabled(input, bodyB, bodyA, *shape, key)) {
            hkShapeBuffer buffer;
            child.m_shape = shape->getChildShape(key, buffer);
            child.m_shapeKey = key;
            input.m_dispatcher->getPenetrationFunction(child.m_shape->getType(), typeB)(
                child, bodyB, input, collector);
            if (collector.m_earlyOut) {
                break;
            }
        }
    }
    HK_TIMER_END();
}

// Lets the dispatcher find the function for each shape the filter allows.
void hkShapeCollectionAgent::findClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                               const hkCollisionInput& input, hkPointCollector& collector)
{
    HK_TIMER_BEGIN("ShapeCollection");
    const hkShapeCollection* shape = static_cast<const hkShapeCollection*>(bodyA.m_shape);
    hkCollisionBody child;
    child.m_parent = &bodyA;
    child.m_motion = bodyA.m_motion;
    int typeB = bodyB.m_shape->getType();
    for (int key = shape->getFirstKey(); key != -1; key = shape->getNextKey(key)) {
        if (input.m_shapeFilter->isCollisionEnabled(input, bodyB, bodyA, *shape, key)) {
            hkShapeBuffer buffer;
            child.m_shape = shape->getChildShape(key, buffer);
            child.m_shapeKey = key;
            input.m_dispatcher->getClosestPointFunction(child.m_shape->getType(), typeB)(
                child, bodyB, input, collector);
        }
    }
    HK_TIMER_END();
}

// Lets the dispatcher find the function for each shape the filter allows.
void hkShapeCollectionAgent::findCastContacts(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                              const hkLinearCastInput& input, hkPointCollector& collector,
                                              hkPointCollector* startCollector)
{
    HK_TIMER_BEGIN("ShapeCollection");
    const hkShapeCollection* shape = static_cast<const hkShapeCollection*>(bodyA.m_shape);
    hkCollisionBody child;
    child.m_parent = &bodyA;
    child.m_motion = bodyA.m_motion;
    int typeB = bodyB.m_shape->getType();
    for (int key = shape->getFirstKey(); key != -1; key = shape->getNextKey(key)) {
        if (input.m_shapeFilter->isCollisionEnabled(input, bodyB, bodyA, *shape, key)) {
            hkShapeBuffer buffer;
            child.m_shape = shape->getChildShape(key, buffer);
            child.m_shapeKey = key;
            input.m_dispatcher->getCastFunction(child.m_shape->getType(), typeB)(
                child, bodyB, input, collector, startCollector);
        }
    }
    HK_TIMER_END();
}

// Makes an agent for each shape the filter allows.
hkShapeCollectionAgent::hkShapeCollectionAgent(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                               const hkCollisionInput& input, hkContactManager* manager)
    : hkCollisionAgent(manager)
{
    const hkShapeCollection* shape = static_cast<const hkShapeCollection*>(bodyA.m_shape);
    hkCollisionBody child;
    child.m_parent = &bodyA;
    child.m_motion = bodyA.m_motion;
    int numShapes = shape->getNumChildShapes();
    m_agents.reserveDoubling(numShapes);
    int key = shape->getFirstKey();
    for (int i = 0; i < numShapes; i++) {
        hkShapeBuffer buffer;
        child.m_shape = shape->getChildShape(key, buffer);
        child.m_shapeKey = key;
        if (input.m_shapeFilter->isCollisionEnabled(input, bodyB, bodyA, *shape, key)) {
            hkCollisionAgent* agent = input.m_dispatcher->createAgent(child, bodyB, input, manager);
            if (agent != 0) {
                Entry& entry = m_agents.expandOne();
                entry.m_agent = agent;
                entry.m_shapeKey = key;
            }
        }
        key = shape->getNextKey(key);
    }
}

// Makes agents for the shapes the filter allows now and deletes those of the others.
void hkShapeCollectionAgent::updateFilter(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                          const hkCollisionInput& input)
{
    const hkShapeCollection* shape = static_cast<const hkShapeCollection*>(bodyA.m_shape);
    hkCollisionBody child;
    child.m_motion = bodyA.m_motion;
    child.m_parent = &bodyA;
    int numShapes = shape->getNumChildShapes();
    int key = shape->getFirstKey();
    for (int i = 0; i < numShapes; i++) {
        hkShapeBuffer buffer;
        child.m_shape = shape->getChildShape(key, buffer);
        child.m_shapeKey = key;
        int found = findAgent(key);
        if (input.m_shapeFilter->isCollisionEnabled(input, bodyB, bodyA, *shape, key)) {
            if (found == -1) {
                m_agents.expandOne();
                m_agents.back().m_shapeKey = key;
                m_agents.back().m_agent = input.m_dispatcher->createAgent(child, bodyB, input, m_manager);
            } else {
                m_agents[found].m_agent->updateFilter(child, bodyB, input);
            }
        } else if (found != -1) {
            m_agents[found].m_agent->cleanup();
            m_agents.removeAt(found);
        }
        key = shape->getNextKey(key);
    }
}

// Tells a dispatcher the functions for collections of shapes. The name is invented.
void hkRegisterShapeCollectionAgent(hkCollisionDispatcher* dispatcher)
{
    hkAgentFunctions functions;
    functions.m_create = hkFlippedCastAgent<hkShapeCollectionAgent>::create;
    functions.m_findPenetrations = hkFlippedAgent<hkShapeCollectionAgent>::findPenetrations;
    functions.m_findClosestPoints = hkFlippedAgent<hkShapeCollectionAgent>::findClosestPoints;
    functions.m_findCastContacts = hkFlippedAgent<hkShapeCollectionAgent>::findCastContacts;
    dispatcher->registerAgent(functions, HK_SHAPE_ANY, HK_SHAPE_COLLECTION);
    functions.m_create = hkShapeCollectionAgent::create;
    functions.m_findPenetrations = hkShapeCollectionAgent::findPenetrations;
    functions.m_findClosestPoints = hkShapeCollectionAgent::findClosestPoints;
    functions.m_findCastContacts = hkShapeCollectionAgent::findCastContacts;
    dispatcher->registerAgent(functions, HK_SHAPE_COLLECTION, HK_SHAPE_ANY);
}
