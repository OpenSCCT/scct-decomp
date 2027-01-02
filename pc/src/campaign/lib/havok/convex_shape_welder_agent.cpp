// convex_shape_welder_agent.cpp -- the contacts of a convex shape with a hkConvexWelderShape
//
// The names of the classes and their members are invented.
#include "bv_tree_agent.h"

// The contacts of a convex shape with the parts of a welded shape. The points at the inner edges are dropped.
class hkAnyWelderAgent : public hkBvTreeAgent {
public:
    explicit hkAnyWelderAgent(hkContactManager* manager) : hkBvTreeAgent(manager) {}

    virtual void getPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                 const hkCollisionInput& input, hkPenetrationCollector& collector);
    virtual void getClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                  const hkCollisionInput& input, hkPointCollector& collector);
    virtual void linearCast(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                            const hkLinearCastInput& input, hkPointCollector& collector,
                            hkPointCollector* startCollector);
    virtual void processCollision(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                  const hkCollisionInput& input, hkProcessResult& result);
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
};

// Makes an agent for the two shapes in the other order.
template<> hkCollisionAgent* hkFlippedCastAgent<hkAnyWelderAgent>::create(
    const hkCollisionBody&, const hkCollisionBody&, const hkCollisionInput&, hkContactManager* manager)
{
    return new hkFlippedCastAgent(manager);
}

// Makes an agent.
hkCollisionAgent* hkAnyWelderAgent::create(const hkCollisionBody&, const hkCollisionBody&, const hkCollisionInput&,
                                           hkContactManager* manager)
{
    return new hkAnyWelderAgent(manager);
}

// Finds the penetrations with the parts of the welded shape.
void hkAnyWelderAgent::getPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                       const hkCollisionInput& input,
                                       hkPenetrationCollector& collector)
{
    const hkConvexWelderShape* shape = static_cast<const hkConvexWelderShape*>(bodyB.m_shape);
    hkCollisionBody child(bodyB.m_motion, &bodyB);
    child.setShape(shape->m_compoundShape);
    hkBvTreeAgent::getPenetrations(bodyA, child, input, collector);
}

// The same without an agent.
void hkAnyWelderAgent::findPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                        const hkCollisionInput& input,
                                        hkPenetrationCollector& collector)
{
    const hkConvexWelderShape* shape = static_cast<const hkConvexWelderShape*>(bodyB.m_shape);
    hkCollisionBody child(bodyB.m_motion, &bodyB);
    child.setShape(shape->m_compoundShape);
    hkBvTreeAgent::findPenetrations(bodyA, child, input, collector);
}

// Finds the closest points to the parts of the welded shape.
void hkAnyWelderAgent::getClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                        const hkCollisionInput& input,
                                        hkPointCollector& collector)
{
    const hkConvexWelderShape* shape = static_cast<const hkConvexWelderShape*>(bodyB.m_shape);
    hkCollisionBody child(bodyB.m_motion, &bodyB);
    child.setShape(shape->m_compoundShape);
    hkBvTreeAgent::getClosestPoints(bodyA, child, input, collector);
}

// The same without an agent.
void hkAnyWelderAgent::findClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                         const hkCollisionInput& input,
                                         hkPointCollector& collector)
{
    const hkConvexWelderShape* shape = static_cast<const hkConvexWelderShape*>(bodyB.m_shape);
    hkCollisionBody child(bodyB.m_motion, &bodyB);
    child.setShape(shape->m_compoundShape);
    hkBvTreeAgent::findClosestPoints(bodyA, child, input, collector);
}

// Casts the first shape at the parts of the welded shape.
void hkAnyWelderAgent::linearCast(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                  const hkLinearCastInput& input,
                                  hkPointCollector& collector,
                                  hkPointCollector* startCollector)
{
    const hkConvexWelderShape* shape = static_cast<const hkConvexWelderShape*>(bodyB.m_shape);
    hkCollisionBody child(bodyB.m_motion, &bodyB);
    child.setShape(shape->m_compoundShape);
    hkBvTreeAgent::linearCast(bodyA, child, input, collector, startCollector);
}

// The same without an agent.
void hkAnyWelderAgent::findCastContacts(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                        const hkLinearCastInput& input,
                                        hkPointCollector& collector,
                                        hkPointCollector* startCollector)
{
    const hkConvexWelderShape* shape = static_cast<const hkConvexWelderShape*>(bodyB.m_shape);
    hkCollisionBody child(bodyB.m_motion, &bodyB);
    child.setShape(shape->m_compoundShape);
    hkBvTreeAgent::findCastContacts(bodyA, child, input, collector, startCollector);
}

// Hands the change of the filter on to the agents.
void hkAnyWelderAgent::updateFilter(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                    const hkCollisionInput& input)
{
    const hkConvexWelderShape* shape = static_cast<const hkConvexWelderShape*>(bodyB.m_shape);
    hkCollisionBody child(bodyB.m_motion, &bodyB);
    child.setShape(shape->m_compoundShape);
    hkBvTreeAgent::updateFilter(bodyA, child, input);
}

// Tells a dispatcher the functions for such shapes. The name is invented.
void hkRegisterAnyWelderAgent(hkCollisionDispatcher* dispatcher)
{
    hkAgentFunctions functions;
    functions.m_create = hkAnyWelderAgent::create;
    functions.m_findPenetrations = hkAnyWelderAgent::findPenetrations;
    functions.m_findClosestPoints = hkAnyWelderAgent::findClosestPoints;
    functions.m_findCastContacts = hkAnyWelderAgent::findCastContacts;
    dispatcher->registerAgent(functions, HK_SHAPE_CONVEX, HK_SHAPE_CONVEX_WELDER);
    functions.m_create = hkFlippedCastAgent<hkAnyWelderAgent>::create;
    functions.m_findPenetrations = hkFlippedAgent<hkAnyWelderAgent>::findPenetrations;
    functions.m_findClosestPoints = hkFlippedAgent<hkAnyWelderAgent>::findClosestPoints;
    functions.m_findCastContacts = hkFlippedAgent<hkAnyWelderAgent>::findCastContacts;
    dispatcher->registerAgent(functions, HK_SHAPE_CONVEX_WELDER, HK_SHAPE_CONVEX);
}
