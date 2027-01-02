// phantom_callback_agent.cpp -- tells a hkPhantomCallbackShape what it touches
//
// The names of the classes and their members are invented.
#include "collision_dispatcher.h"
#include "flipped_agent.h"

// Tells a hkPhantomCallbackShape which bodies it touches.
class hkPhantomCallbackAgent : public hkCollisionAgent {
public:
    HK_COUNTED_ALLOCATION(HK_USE_AGENT)

    hkPhantomCallbackAgent(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB, hkContactManager* manager);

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

    static hkCollisionAgent* create(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                    const hkCollisionInput& input, hkContactManager* manager);
    static hkCollisionAgent* createNone(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                        const hkCollisionInput& input, hkContactManager* manager);
    static void findPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                 const hkCollisionInput& input, hkPenetrationCollector& collector);
    static void findClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                  const hkCollisionInput& input, hkPointCollector& collector);
    static void findCastContacts(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                 const hkLinearCastInput& input, hkPointCollector& collector,
                                 hkPointCollector* startCollector);

    // The bodies themselves, where the shapes are parts of others.
    const hkCollisionBody* m_rootA;
    const hkCollisionBody* m_rootB;

    // Set where the shape is a hkPhantomCallbackShape.
    const hkPhantomCallbackShape* m_shapeA;
    const hkPhantomCallbackShape* m_shapeB;
    int m_typeA;
    int m_typeB;
};

// Tells the shapes that the bodies part and deletes the agent.
void hkPhantomCallbackAgent::cleanup()
{
    if (m_typeA == HK_SHAPE_PHANTOM_CALLBACK) {
        m_shapeA->bodyLeft(m_rootA, m_rootB);
    }
    if (m_typeB == HK_SHAPE_PHANTOM_CALLBACK) {
        m_shapeB->bodyLeft(m_rootB, m_rootA);
    }
    delete this;
}

// Such shapes have no contacts.
void hkPhantomCallbackAgent::processCollision(const hkCollisionBody&, const hkCollisionBody&,
                                              const hkCollisionInput&, hkProcessResult&)
{
}

// Counts the pair as a penetration.
void hkPhantomCallbackAgent::getPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                             const hkCollisionInput&, hkPenetrationCollector& collector)
{
    collector.addPair(bodyA, bodyB);
}

// Counts the pair as a penetration.
void hkPhantomCallbackAgent::findPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                              const hkCollisionInput&, hkPenetrationCollector& collector)
{
    collector.addPair(bodyA, bodyB);
}

// Such shapes have no closest points.
void hkPhantomCallbackAgent::getClosestPoints(const hkCollisionBody&, const hkCollisionBody&,
                                              const hkCollisionInput&, hkPointCollector&)
{
}

// Such shapes have no closest points.
void hkPhantomCallbackAgent::findClosestPoints(const hkCollisionBody&, const hkCollisionBody&,
                                               const hkCollisionInput&, hkPointCollector&)
{
}

// A cast does not meet such shapes.
void hkPhantomCallbackAgent::linearCast(const hkCollisionBody&, const hkCollisionBody&,
                                        const hkLinearCastInput&, hkPointCollector&, hkPointCollector*)
{
}

// A cast does not meet such shapes.
void hkPhantomCallbackAgent::findCastContacts(const hkCollisionBody&, const hkCollisionBody&,
                                              const hkLinearCastInput&, hkPointCollector&, hkPointCollector*)
{
}

// Notes the two bodies.
hkPhantomCallbackAgent::hkPhantomCallbackAgent(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                               hkContactManager* manager)
    : hkCollisionAgent(manager)
{
    m_rootA = bodyA.getRoot();
    m_rootB = bodyB.getRoot();
    m_typeA = bodyA.m_shape->getType();
    m_typeB = bodyB.m_shape->getType();
}

// Makes an agent and tells the shapes that the bodies meet.
hkCollisionAgent* hkPhantomCallbackAgent::create(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                                 const hkCollisionInput& input, hkContactManager* manager)
{
    hkPhantomCallbackAgent* agent = new hkPhantomCallbackAgent(bodyA, bodyB, manager);
    if (agent->m_typeA == HK_SHAPE_PHANTOM_CALLBACK) {
        const hkPhantomCallbackShape* shape = static_cast<const hkPhantomCallbackShape*>(bodyA.m_shape);
        shape->bodyEntered(bodyA.getRoot(), bodyB.getRoot(), input);
        agent->m_shapeA = shape;
    }
    if (agent->m_typeB == HK_SHAPE_PHANTOM_CALLBACK) {
        const hkPhantomCallbackShape* shape = static_cast<const hkPhantomCallbackShape*>(bodyB.m_shape);
        shape->bodyEntered(bodyB.getRoot(), bodyA.getRoot(), input);
        agent->m_shapeB = shape;
    }
    return agent;
}

// The same without an agent, so that the shapes are not told when the bodies part.
hkCollisionAgent* hkPhantomCallbackAgent::createNone(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                                     const hkCollisionInput& input, hkContactManager*)
{
    if (bodyA.m_shape->getType() == HK_SHAPE_PHANTOM_CALLBACK) {
        const hkPhantomCallbackShape* shape = static_cast<const hkPhantomCallbackShape*>(bodyA.m_shape);
        shape->bodyEntered(bodyA.getRoot(), bodyB.getRoot(), input);
    }
    if (bodyB.m_shape->getType() == HK_SHAPE_PHANTOM_CALLBACK) {
        const hkPhantomCallbackShape* shape = static_cast<const hkPhantomCallbackShape*>(bodyB.m_shape);
        shape->bodyEntered(bodyB.getRoot(), bodyA.getRoot(), input);
    }
    return 0;
}

// Tells a dispatcher the functions for such shapes. The name is invented.
void hkRegisterPhantomCallbackAgent(hkCollisionDispatcher* dispatcher)
{
    hkAgentFunctions functions;
    functions.m_create = hkPhantomCallbackAgent::create;
    functions.m_findPenetrations = hkPhantomCallbackAgent::findPenetrations;
    functions.m_findClosestPoints = hkPhantomCallbackAgent::findClosestPoints;
    functions.m_findCastContacts = hkPhantomCallbackAgent::findCastContacts;
    dispatcher->registerAgent(functions, HK_SHAPE_PHANTOM_CALLBACK, HK_SHAPE_ANY);
    dispatcher->registerAgent(functions, HK_SHAPE_ANY, HK_SHAPE_PHANTOM_CALLBACK);
}
