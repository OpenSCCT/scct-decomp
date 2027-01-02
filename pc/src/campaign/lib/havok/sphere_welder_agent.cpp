// sphere_welder_agent.cpp -- the contacts of a sphere with a hkConvexWelderShape
//
// The names of the classes and their members are invented.
#include "bv_tree_agent.h"
#include "hk_stack_array.h"
#include "null_agent.h"
#include "sort.h"
#include "sphere_triangle_agent.h"

// The point of a sphere on one triangle of the welded shape.
struct hkSphereTriangleContact {
    // What hkSphereTriangleAgent::getClosestContact returns.
    enum Kind { NONE = 0, ON_EDGE = 1, ON_FACE = 2 };

    hkContactPoint m_contact;
    hkSphereTriangleAgent* m_agent;
    const hkShape* m_shape;
    unsigned int m_shapeKey;
    int m_kind;
};

// The contacts of a sphere with the parts of a welded shape. The points at the inner edges are dropped.
class hkSphereWelderAgent : public hkBvTreeAgent {
public:
    explicit hkSphereWelderAgent(hkContactManager* manager) : hkBvTreeAgent(manager) {}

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
template<> hkCollisionAgent* hkFlippedCastAgent<hkSphereWelderAgent>::create(
    const hkCollisionBody&, const hkCollisionBody&, const hkCollisionInput&, hkContactManager* manager)
{
    return new hkFlippedCastAgent(manager);
}

// Makes an agent.
hkCollisionAgent* hkSphereWelderAgent::create(const hkCollisionBody&, const hkCollisionBody&, const hkCollisionInput&,
                                              hkContactManager* manager)
{
    return new hkSphereWelderAgent(manager);
}

// Finds the penetrations with the parts of the welded shape.
void hkSphereWelderAgent::getPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                          const hkCollisionInput& input,
                                          hkPenetrationCollector& collector)
{
    const hkConvexWelderShape* shape = static_cast<const hkConvexWelderShape*>(bodyB.m_shape);
    hkCollisionBody child(bodyB.m_motion, &bodyB);
    child.setShape(shape->m_compoundShape);
    hkBvTreeAgent::getPenetrations(bodyA, child, input, collector);
}

// The same without an agent.
void hkSphereWelderAgent::findPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                           const hkCollisionInput& input,
                                           hkPenetrationCollector& collector)
{
    const hkConvexWelderShape* shape = static_cast<const hkConvexWelderShape*>(bodyB.m_shape);
    hkCollisionBody child(bodyB.m_motion, &bodyB);
    child.setShape(shape->m_compoundShape);
    hkBvTreeAgent::findPenetrations(bodyA, child, input, collector);
}

// Finds the closest points to the parts of the welded shape.
void hkSphereWelderAgent::getClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                           const hkCollisionInput& input,
                                           hkPointCollector& collector)
{
    const hkConvexWelderShape* shape = static_cast<const hkConvexWelderShape*>(bodyB.m_shape);
    hkCollisionBody child(bodyB.m_motion, &bodyB);
    child.setShape(shape->m_compoundShape);
    hkBvTreeAgent::getClosestPoints(bodyA, child, input, collector);
}

// The same without an agent.
void hkSphereWelderAgent::findClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                            const hkCollisionInput& input,
                                            hkPointCollector& collector)
{
    const hkConvexWelderShape* shape = static_cast<const hkConvexWelderShape*>(bodyB.m_shape);
    hkCollisionBody child(bodyB.m_motion, &bodyB);
    child.setShape(shape->m_compoundShape);
    hkBvTreeAgent::findClosestPoints(bodyA, child, input, collector);
}

// Casts the first shape at the parts of the welded shape.
void hkSphereWelderAgent::linearCast(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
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
void hkSphereWelderAgent::findCastContacts(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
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
void hkSphereWelderAgent::updateFilter(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                       const hkCollisionInput& input)
{
    const hkConvexWelderShape* shape = static_cast<const hkConvexWelderShape*>(bodyB.m_shape);
    hkCollisionBody child(bodyB.m_motion, &bodyB);
    child.setShape(shape->m_compoundShape);
    hkBvTreeAgent::updateFilter(bodyA, child, input);
}

// Whether a point tells more than another one: it lies deep or behind the plane of that one.
static hkBool hkIsIndependentPoint(const hkContactPoint& point, const hkContactPoint& other, hkReal tolerance)
{
    if (other.m_position(3) < -0.1f) {
        return true;
    }
    hkVector4 offset;
    offset.setSub(other.m_position, point.m_position);
    if (offset.dot3(point.m_normal) <= tolerance) {
        return false;
    }
    return true;
}

// Tells a dispatcher the functions for such shapes. The name is invented.
void hkRegisterSphereWelderAgent(hkCollisionDispatcher* dispatcher)
{
    hkAgentFunctions functions;
    functions.m_create = hkSphereWelderAgent::create;
    functions.m_findPenetrations = hkSphereWelderAgent::findPenetrations;
    functions.m_findClosestPoints = hkSphereWelderAgent::findClosestPoints;
    functions.m_findCastContacts = hkSphereWelderAgent::findCastContacts;
    dispatcher->registerAgent(functions, HK_SHAPE_SPHERE, HK_SHAPE_CONVEX_WELDER);
    functions.m_create = hkFlippedCastAgent<hkSphereWelderAgent>::create;
    functions.m_findPenetrations = hkFlippedAgent<hkSphereWelderAgent>::findPenetrations;
    functions.m_findClosestPoints = hkFlippedAgent<hkSphereWelderAgent>::findClosestPoints;
    functions.m_findCastContacts = hkFlippedAgent<hkSphereWelderAgent>::findCastContacts;
    dispatcher->registerAgent(functions, HK_SHAPE_CONVEX_WELDER, HK_SHAPE_SPHERE);
}
