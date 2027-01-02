// bv_tree_agent.cpp -- the contacts with a collection of shapes that has a tree of boxes
//
// The names of the classes and their members are invented.
#include "bv_tree_agent.h"
#include "flipped_agent.h"
#include "hk_stack_array.h"
#include "null_agent.h"
#include "sort.h"

// Notes the manager. The box is one that no body has.
hkBvTreeAgent::hkBvTreeAgent(hkContactManager* manager)
    : hkCollisionAgent(manager)
{
    m_box.m_max.set(FLT_MAX, FLT_MAX, FLT_MAX, FLT_MAX);
    m_box.m_min.set(FLT_MAX, FLT_MAX, FLT_MAX, FLT_MAX);
}

// Makes an agent.
hkCollisionAgent* hkBvTreeAgent::create(const hkCollisionBody&, const hkCollisionBody&, const hkCollisionInput&,
                                        hkContactManager* manager)
{
    return new hkBvTreeAgent(manager);
}

// Deletes the agents of the shapes and the agent.
void hkBvTreeAgent::cleanup()
{
    hkKeyedAgent* agent = m_agents.begin();
    hkKeyedAgent* end = m_agents.end();
    for (; agent != end; agent++) {
        if (agent->m_agent != 0) {
            agent->m_agent->cleanup();
        }
    }
    delete this;
}

// Makes the agent for two bodies, as the dispatcher of the input has it.
hkCollisionAgent* hkBvTreeAgent::createChildAgent(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                                  const hkCollisionInput& input, hkContactManager* manager)
{
    return input.m_dispatcher->createAgent(bodyA, bodyB, input, manager);
}

// The box of the first body where the second one lies, for as far as the input reaches.
void getRelativeBox(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                    const hkCollisionInput& input, hkAabb& box)
{
    hkTransform relative;
    relative.setMulInverseMul(bodyB.m_motion->m_transform, bodyA.m_motion->m_transform);
    bodyA.m_shape->getAabb(relative, input.m_tolerance, box);
}

// Brings the agents to the shapes with the given numbers. Both are sorted.
template<class CHILD> __forceinline void updateSortedAgents(hkArray<hkKeyedAgent>& agents,
                                                            const hkArray<unsigned int>& keys,
                                             const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                             const hkCollisionInput& input, hkContactManager* manager,
                                             CHILD& child, hkCreateAgentFunction createAgent)
{
    const hkKeyedAgent* agent = agents.begin();
    const hkKeyedAgent* agentsEnd = agents.end();
    const unsigned int* keysEnd = keys.end();
    const unsigned int* key = keys.begin();
    hkStackArray<hkKeyedAgent> merged(keys.getSize());
    merged.setSize(keys.getSize());
    hkKeyedAgent* next = merged.begin();
    while (agent != agentsEnd) {
        if (key == keysEnd) {
            for (; agent != agentsEnd; agent++) {
                if (agent->m_agent != 0) {
                    agent->m_agent->cleanup();
                }
            }
            break;
        }
        if (*key == agent->m_shapeKey) {
            *next = *agent;
            next++;
            agent++;
            key++;
        } else if (*key < agent->m_shapeKey) {
            const hkCollisionBody& childBody = child.set(bodyB, input, *key);
            const hkShapeCollection* collection = child.m_collection;
            if (input.m_shapeFilter->isCollisionEnabled(input, bodyA, childBody, *collection, *key)) {
                next->m_agent = createAgent(bodyA, childBody, input, manager);
            } else {
                next->m_agent = hkNullAgent::getInstance();
            }
            next->m_shapeKey = *key;
            next++;
            key++;
        } else {
            if (agent->m_agent != 0) {
                agent->m_agent->cleanup();
            }
            agent++;
        }
    }
    while (key != keysEnd) {
        const hkCollisionBody& childBody = child.set(bodyB, input, *key);
        const hkShapeCollection* collection = child.m_collection;
        if (input.m_shapeFilter->isCollisionEnabled(input, bodyA, childBody, *collection, *key)) {
            next->m_agent = createAgent(bodyA, childBody, input, manager);
        } else {
            next->m_agent = hkNullAgent::getInstance();
        }
        next->m_shapeKey = *key;
        next++;
        key++;
    }
    agents = merged;
}

// Retail also has it as a function of its own.
template void updateSortedAgents(hkArray<hkKeyedAgent>& agents, const hkArray<unsigned int>& keys,
                                 const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                 const hkCollisionInput& input, hkContactManager* manager, hkCollectionChild& child,
                                 hkCreateAgentFunction createAgent);

// The box of the first body where the second one lies, for all of its way.
void getCastBox(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                const hkLinearCastInput& input, hkAabb& box)
{
    hkTransform relative;
    relative.setMulInverseMul(bodyB.m_motion->m_transform, bodyA.m_motion->m_transform);
    bodyA.m_shape->getAabb(relative, input.m_tolerance, box);
    hkVector4 path;
    path.setInverseRotated(bodyB.m_motion->m_transform.m_rotation, input.m_path);
    hkVector4 zero;
    zero.setZero();
    hkVector4 smallest;
    smallest.setMin(zero, path);
    hkVector4 largest;
    largest.setMax(zero, path);
    box.m_min.add(smallest);
    box.m_max.add(largest);
}

// Lets the agent of each shape near the other body do its part.
void hkBvTreeAgent::processCollision(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                     const hkCollisionInput& input, hkProcessResult& result)
{
    HK_TIMER_LIST_BEGIN("BvTree");
    updateAgents(bodyA, bodyB, input, createChildAgent);
    hkKeyedAgent* agent = m_agents.begin();
    hkKeyedAgent* end = m_agents.end();
    hkCollisionBody child;
    child.m_parent = &bodyB;
    child.m_motion = bodyB.m_motion;
    HK_TIMER_SPLIT("NarrowPhase");
    const hkShapeCollection* collection = static_cast<const hkBvTreeShape*>(bodyB.m_shape)->m_collection;
    for (; agent != end; agent++) {
        hkShapeBuffer buffer;
        const hkShape* childShape = collection->getChildShape(agent->m_shapeKey, buffer);
        child.setShape(childShape, agent->m_shapeKey);
        agent->m_agent->processCollision(bodyA, child, input, result);
    }
    HK_TIMER_LIST_END();
}

// Lets the agent of each shape near the other body do its part.
void hkBvTreeAgent::getClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                     const hkCollisionInput& input, hkPointCollector& collector)
{
    HK_TIMER_LIST_BEGIN("BvTree");
    updateAgents(bodyA, bodyB, input, createChildAgent);
    HK_TIMER_SPLIT("NarrowPhase");
    hkKeyedAgent* agent = m_agents.begin();
    hkKeyedAgent* end = m_agents.end();
    hkCollisionBody child;
    child.m_parent = &bodyB;
    child.m_motion = bodyB.m_motion;
    const hkShapeCollection* collection = static_cast<const hkBvTreeShape*>(bodyB.m_shape)->m_collection;
    for (; agent != end; agent++) {
        hkShapeBuffer buffer;
        const hkShape* childShape = collection->getChildShape(agent->m_shapeKey, buffer);
        child.setShape(childShape, agent->m_shapeKey);
        agent->m_agent->getClosestPoints(bodyA, child, input, collector);
    }
    HK_TIMER_LIST_END();
}

// Finds the shapes near the first body and goes through them.
void hkBvTreeAgent::findClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                      const hkCollisionInput& input, hkPointCollector& collector)
{
    HK_TIMER_LIST_BEGIN("BvTree");
    hkAabb box;
    getRelativeBox(bodyA, bodyB, input, box);
    const hkBvTreeShape* shape = static_cast<const hkBvTreeShape*>(bodyB.m_shape);
    hkInlineArray<unsigned int, 128> keys;
    shape->getKeysInBox(box, keys);
    HK_TIMER_SPLIT("NarrowPhase");
    int typeA = bodyA.m_shape->getType();
    const unsigned int* key = keys.begin();
    const unsigned int* end = keys.end();
    const hkShapeCollection* collection = shape->m_collection;
    hkCollisionBody child;
    child.m_parent = &bodyB;
    child.m_motion = bodyB.m_motion;
    for (; key != end; key++) {
        if (input.m_shapeFilter->isCollisionEnabled(input, bodyA, bodyB, *collection, *key)) {
            hkShapeBuffer buffer;
            const hkShape* childShape = collection->getChildShape(*key, buffer);
            child.setShape(childShape, *key);
            int typeB = child.m_shape->getType();
            input.m_dispatcher->getClosestPointFunction(typeA, typeB)(bodyA, child, input, collector);
        }
    }
    HK_TIMER_LIST_END();
}

// Lets the agent of each shape near the other body do its part.
void hkBvTreeAgent::linearCast(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                               const hkLinearCastInput& input, hkPointCollector& collector,
                               hkPointCollector* startCollector)
{
    HK_TIMER_LIST_BEGIN("BvTree");
    updateCastAgents(bodyA, bodyB, input, createChildAgent);
    HK_TIMER_SPLIT("NarrowPhase");
    hkKeyedAgent* agent = m_agents.begin();
    hkKeyedAgent* end = m_agents.end();
    hkCollisionBody child;
    child.m_parent = &bodyB;
    child.m_motion = bodyB.m_motion;
    const hkShapeCollection* collection = static_cast<const hkBvTreeShape*>(bodyB.m_shape)->m_collection;
    for (; agent != end; agent++) {
        hkShapeBuffer buffer;
        const hkShape* childShape = collection->getChildShape(agent->m_shapeKey, buffer);
        child.setShape(childShape, agent->m_shapeKey);
        agent->m_agent->linearCast(bodyA, child, input, collector, startCollector);
    }
    HK_TIMER_LIST_END();
}

// Finds the shapes near the first body and goes through them.
void hkBvTreeAgent::findCastContacts(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                     const hkLinearCastInput& input, hkPointCollector& collector,
                                     hkPointCollector* startCollector)
{
    HK_TIMER_LIST_BEGIN("BvTree");
    hkAabb box;
    getCastBox(bodyA, bodyB, input, box);
    const hkBvTreeShape* shape = static_cast<const hkBvTreeShape*>(bodyB.m_shape);
    hkInlineArray<unsigned int, 128> keys;
    shape->getKeysInBox(box, keys);
    HK_TIMER_SPLIT("NarrowPhase");
    int typeA = bodyA.m_shape->getType();
    const unsigned int* key = keys.begin();
    const unsigned int* end = keys.end();
    const hkShapeCollection* collection = shape->m_collection;
    hkCollisionBody child;
    child.m_parent = &bodyB;
    child.m_motion = bodyB.m_motion;
    for (; key != end; key++) {
        if (input.m_shapeFilter->isCollisionEnabled(input, bodyA, bodyB, *collection, *key)) {
            hkShapeBuffer buffer;
            const hkShape* childShape = collection->getChildShape(*key, buffer);
            child.setShape(childShape, *key);
            int typeB = child.m_shape->getType();
            input.m_dispatcher->getCastFunction(typeA, typeB)(bodyA, child, input, collector, startCollector);
        }
    }
    HK_TIMER_LIST_END();
}

// Lets the agent of each shape look at the filter again.
void hkBvTreeAgent::updateFilter(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                 const hkCollisionInput& input)
{
    const hkBvTreeShape* shape = static_cast<const hkBvTreeShape*>(bodyB.m_shape);
    const hkShapeCollection* collection = shape->m_collection;
    for (int i = 0; i < m_agents.getSize(); i++) {
        hkShapeBuffer buffer;
        const hkShape* childShape = collection->getChildShape(m_agents[i].m_shapeKey, buffer);
        hkCollisionBody child;
        child.m_parent = &bodyB;
        child.m_motion = bodyB.m_motion;
        child.setShape(childShape, m_agents[i].m_shapeKey);
        if (input.m_shapeFilter->isCollisionEnabled(input, bodyA, bodyB, *collection, m_agents[i].m_shapeKey)) {
            if (m_agents[i].m_agent == hkNullAgent::getInstance()) {
                m_agents[i].m_agent = input.m_dispatcher->createAgent(bodyA, child, input, m_manager);
            } else {
                m_agents[i].m_agent->updateFilter(bodyA, child, input);
            }
        } else if (m_agents[i].m_agent != hkNullAgent::getInstance()) {
            m_agents[i].m_agent->cleanup();
            m_agents[i].m_agent = hkNullAgent::getInstance();
        }
    }
}

// Makes a turned agent. It keeps nothing of the bodies.
template<> hkCollisionAgent* hkFlippedCastAgent<hkBvTreeAgent>::create(const hkCollisionBody&, const hkCollisionBody&,
                                                                       const hkCollisionInput&,
                                                                       hkContactManager* manager)
{
    return new hkFlippedCastAgent<hkBvTreeAgent>(manager);
}

// Tells a dispatcher the functions for such shapes. The name is invented.
void hkRegisterBvTreeAgent(hkCollisionDispatcher* dispatcher)
{
    hkAgentFunctions functions;
    functions.m_create = hkFlippedCastAgent<hkBvTreeAgent>::create;
    functions.m_findPenetrations = hkFlippedAgent<hkBvTreeAgent>::findPenetrations;
    functions.m_findClosestPoints = hkFlippedAgent<hkBvTreeAgent>::findClosestPoints;
    functions.m_findCastContacts = hkFlippedAgent<hkBvTreeAgent>::findCastContacts;
    dispatcher->registerAgent(functions, HK_SHAPE_BV_TREE, HK_SHAPE_ANY);
    functions.m_create = hkBvTreeAgent::create;
    functions.m_findPenetrations = hkBvTreeAgent::findPenetrations;
    functions.m_findClosestPoints = hkBvTreeAgent::findClosestPoints;
    functions.m_findCastContacts = hkBvTreeAgent::findCastContacts;
    dispatcher->registerAgent(functions, HK_SHAPE_ANY, HK_SHAPE_BV_TREE);
}

// Retail has the helpers of the arrays and of the sorting as functions of their own.
template hkKeyedAgent* hkArray<hkKeyedAgent>::begin();
template hkKeyedAgent* hkArray<hkKeyedAgent>::end();
template void hkArray<hkKeyedAgent>::setSize(int numElements);
template hkKeyedAgent* hkArray<hkKeyedAgent>::insertAt(int i, int numElements);
template void hkArray<hkKeyedAgent>::removeAtInOrder(int index);
template void hkArray<hkKeyedAgent>::copy(hkKeyedAgent* to, const hkKeyedAgent* from, int numElements);
template void hkArray<hkKeyedAgent>::copyBackwards(hkKeyedAgent* to, const hkKeyedAgent* from, int numElements);
template hkArray<hkKeyedAgent>& hkArray<hkKeyedAgent>::operator=(const hkArray<hkKeyedAgent>& other);
template class hkArray<unsigned int>;
template class hkStackArray<hkKeyedAgent>;
template class hkLess<unsigned int>;
template hkKeyedAgent* hkAllocateStack<hkKeyedAgent>(int numElements);
template void hkDeallocateStack<hkKeyedAgent>(hkKeyedAgent* p, int numElements);
template hkKeyedAgent* hkAllocateChunk<hkKeyedAgent>(int numElements, int use);
template void hkSort(unsigned int* elements, int numElements);
template void hkSort(unsigned int* elements, int numElements, hkLess<unsigned int> less);
