// list_agent.cpp -- the contacts of a hkListShape
//
// The names of the classes and their members are invented.
#include "collision_dispatcher.h"
#include "flipped_agent.h"
#include "null_agent.h"
#include "shape_collection_agent.h"

// The contacts of a hkListShape: an agent for each of its shapes.
class hkListAgent : public hkCollisionAgent {
public:
    HK_COUNTED_ALLOCATION(HK_USE_AGENT)

    hkListAgent(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB, const hkCollisionInput& input,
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

    // In the order of the shapes.
    hkInlineArray<hkCollisionAgent*, 4> m_agents;
};

// Makes an agent for each shape the filter allows.
hkListAgent::hkListAgent(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                         const hkCollisionInput& input, hkContactManager* manager)
    : hkCollisionAgent(manager)
{
    const hkListShape* shape = static_cast<const hkListShape*>(bodyA.m_shape);
    hkCollisionBody child;
    child.m_parent = &bodyA;
    child.m_motion = bodyA.m_motion;
    int numShapes = shape->getNumChildShapes();
    m_agents.setSize(numShapes);
    for (int i = 0; i < m_agents.getSize(); i++) {
        child.m_shape = shape->m_children[i].m_shape;
        child.m_shapeKey = i;
        if (input.m_shapeFilter->isCollisionEnabled(input, bodyB, bodyA, *shape, i)) {
            m_agents[i] = input.m_dispatcher->createAgent(child, bodyB, input, manager);
        } else {
            m_agents[i] = hkNullAgent::getInstance();
        }
    }
}

// Makes an agent.
hkCollisionAgent* hkListAgent::create(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                      const hkCollisionInput& input, hkContactManager* manager)
{
    return new hkListAgent(bodyA, bodyB, input, manager);
}

// Lets the agent of each shape do its part.
void hkListAgent::processCollision(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                   const hkCollisionInput& input, hkProcessResult& result)
{
    const hkListShape* shape = static_cast<const hkListShape*>(bodyA.m_shape);
    hkCollisionBody child;
    child.m_parent = &bodyA;
    child.m_motion = bodyA.m_motion;
    hkCollisionAgent** agent = m_agents.begin();
    int numAgents = m_agents.getSize();
    for (int i = 0; i < numAgents; i++) {
        child.m_shape = shape->m_children[i].m_shape;
        child.m_shapeKey = i;
        (*agent)->processCollision(child, bodyB, input, result);
        agent++;
    }
}

// Lets the agent of each shape do its part.
void hkListAgent::getClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                   const hkCollisionInput& input, hkPointCollector& collector)
{
    const hkListShape* shape = static_cast<const hkListShape*>(bodyA.m_shape);
    hkCollisionBody child;
    child.m_parent = &bodyA;
    child.m_motion = bodyA.m_motion;
    hkCollisionAgent** agent = m_agents.begin();
    int numAgents = m_agents.getSize();
    for (int i = 0; i < numAgents; i++) {
        child.m_shape = shape->m_children[i].m_shape;
        child.m_shapeKey = i;
        (*agent)->getClosestPoints(child, bodyB, input, collector);
        agent++;
    }
}

// Lets the agent of each shape do its part.
void hkListAgent::linearCast(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                             const hkLinearCastInput& input, hkPointCollector& collector,
                             hkPointCollector* startCollector)
{
    const hkListShape* shape = static_cast<const hkListShape*>(bodyA.m_shape);
    hkCollisionBody child;
    child.m_parent = &bodyA;
    child.m_motion = bodyA.m_motion;
    hkCollisionAgent** agent = m_agents.begin();
    int numAgents = m_agents.getSize();
    for (int i = 0; i < numAgents; i++) {
        child.m_shape = shape->m_children[i].m_shape;
        child.m_shapeKey = i;
        (*agent)->linearCast(child, bodyB, input, collector, startCollector);
        agent++;
    }
}

// Asks the agents of the shapes until one has found enough.
void hkListAgent::getPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                  const hkCollisionInput& input, hkPenetrationCollector& collector)
{
    const hkListShape* shape = static_cast<const hkListShape*>(bodyA.m_shape);
    hkCollisionBody child;
    child.m_parent = &bodyA;
    child.m_motion = bodyA.m_motion;
    for (int i = 0; i < m_agents.getSize(); i++) {
        child.m_shape = shape->m_children[i].m_shape;
        child.m_shapeKey = i;
        m_agents[i]->getPenetrations(child, bodyB, input, collector);
        if (collector.m_earlyOut) {
            break;
        }
    }
}

// Deletes the agents of the shapes and the agent.
void hkListAgent::cleanup()
{
    for (int i = 0; i < m_agents.getSize(); i++) {
        m_agents[i]->cleanup();
    }
    delete this;
}

// Makes agents for the shapes the filter allows now and deletes those of the others.
void hkListAgent::updateFilter(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                               const hkCollisionInput& input)
{
    const hkListShape* shape = static_cast<const hkListShape*>(bodyA.m_shape);
    hkCollisionBody child;
    child.m_parent = &bodyA;
    child.m_motion = bodyA.m_motion;
    for (int i = 0; i < m_agents.getSize(); i++) {
        child.m_shape = shape->m_children[i].m_shape;
        child.m_shapeKey = i;
        if (input.m_shapeFilter->isCollisionEnabled(input, bodyB, bodyA, *shape, i)) {
            if (m_agents[i] == hkNullAgent::getInstance()) {
                m_agents[i] = input.m_dispatcher->createAgent(child, bodyB, input, m_manager);
            } else {
                m_agents[i]->updateFilter(child, bodyB, input);
            }
        } else {
            if (m_agents[i] != hkNullAgent::getInstance()) {
                m_agents[i]->cleanup();
                m_agents[i] = hkNullAgent::getInstance();
            }
        }
    }
}

// Tells a dispatcher the functions for lists of shapes. The name is invented.
void hkRegisterListAgent(hkCollisionDispatcher* dispatcher)
{
    hkAgentFunctions functions;
    functions.m_create = hkListAgent::create;
    functions.m_findPenetrations = hkShapeCollectionAgent::findPenetrations;
    functions.m_findClosestPoints = hkShapeCollectionAgent::findClosestPoints;
    functions.m_findCastContacts = hkShapeCollectionAgent::findCastContacts;
    dispatcher->registerAgent(functions, HK_SHAPE_LIST, HK_SHAPE_ANY);
    functions.m_create = hkFlippedCastAgent<hkListAgent>::create;
    functions.m_findPenetrations = hkFlippedAgent<hkShapeCollectionAgent>::findPenetrations;
    functions.m_findClosestPoints = hkFlippedAgent<hkShapeCollectionAgent>::findClosestPoints;
    functions.m_findCastContacts = hkFlippedAgent<hkShapeCollectionAgent>::findCastContacts;
    dispatcher->registerAgent(functions, HK_SHAPE_ANY, HK_SHAPE_LIST);
}
