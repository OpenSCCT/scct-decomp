// capsule_welder_agent.cpp -- the contacts of a capsule with a hkConvexWelderShape
//
// The names of the classes and their members are invented.
#include "bv_tree_agent.h"
#include "capsule_triangle_agent.h"
#include "hk_stack_array.h"
#include "null_agent.h"

// The points of a capsule on one triangle of the welded shape.
struct hkCapsuleTriangleContacts {
    hkProcessPoint m_points[3];
    hkCapsuleTriangleAgent* m_agent;
    bool m_isDropped[3];
    bool m_isDone[3];
    unsigned int m_shapeKey;
};

// The contacts of a capsule with the parts of a welded shape. The points at the inner edges are dropped.
class hkCapsuleWelderAgent : public hkBvTreeAgent {
public:
    explicit hkCapsuleWelderAgent(hkContactManager* manager) : hkBvTreeAgent(manager) {}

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
template<> hkCollisionAgent* hkFlippedCastAgent<hkCapsuleWelderAgent>::create(
    const hkCollisionBody&, const hkCollisionBody&, const hkCollisionInput&, hkContactManager* manager)
{
    return new hkFlippedCastAgent(manager);
}

// Makes an agent.
hkCollisionAgent* hkCapsuleWelderAgent::create(const hkCollisionBody&, const hkCollisionBody&, const hkCollisionInput&,
                                               hkContactManager* manager)
{
    return new hkCapsuleWelderAgent(manager);
}

// Finds the penetrations with the parts of the welded shape.
void hkCapsuleWelderAgent::getPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                           const hkCollisionInput& input,
                                           hkPenetrationCollector& collector)
{
    const hkConvexWelderShape* shape = static_cast<const hkConvexWelderShape*>(bodyB.m_shape);
    hkCollisionBody child(bodyB.m_motion, &bodyB);
    child.setShape(shape->m_compoundShape);
    hkBvTreeAgent::getPenetrations(bodyA, child, input, collector);
}

// The same without an agent.
void hkCapsuleWelderAgent::findPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                            const hkCollisionInput& input,
                                            hkPenetrationCollector& collector)
{
    const hkConvexWelderShape* shape = static_cast<const hkConvexWelderShape*>(bodyB.m_shape);
    hkCollisionBody child(bodyB.m_motion, &bodyB);
    child.setShape(shape->m_compoundShape);
    hkBvTreeAgent::findPenetrations(bodyA, child, input, collector);
}

// Finds the closest points to the parts of the welded shape.
void hkCapsuleWelderAgent::getClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                            const hkCollisionInput& input,
                                            hkPointCollector& collector)
{
    const hkConvexWelderShape* shape = static_cast<const hkConvexWelderShape*>(bodyB.m_shape);
    hkCollisionBody child(bodyB.m_motion, &bodyB);
    child.setShape(shape->m_compoundShape);
    hkBvTreeAgent::getClosestPoints(bodyA, child, input, collector);
}

// The same without an agent.
void hkCapsuleWelderAgent::findClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                             const hkCollisionInput& input,
                                             hkPointCollector& collector)
{
    const hkConvexWelderShape* shape = static_cast<const hkConvexWelderShape*>(bodyB.m_shape);
    hkCollisionBody child(bodyB.m_motion, &bodyB);
    child.setShape(shape->m_compoundShape);
    hkBvTreeAgent::findClosestPoints(bodyA, child, input, collector);
}

// Casts the first shape at the parts of the welded shape.
void hkCapsuleWelderAgent::linearCast(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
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
void hkCapsuleWelderAgent::findCastContacts(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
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
void hkCapsuleWelderAgent::updateFilter(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                        const hkCollisionInput& input)
{
    const hkConvexWelderShape* shape = static_cast<const hkConvexWelderShape*>(bodyB.m_shape);
    hkCollisionBody child(bodyB.m_motion, &bodyB);
    child.setShape(shape->m_compoundShape);
    hkBvTreeAgent::updateFilter(bodyA, child, input);
}

// Whether a point tells more than another one: it lies deep, on another plane or behind that plane.
static hkBool hkIsIndependentPoint(const hkContactPoint& point, const hkContactPoint& other,
                                   const hkCollisionSettings& settings)
{
    if (other.m_position(3) < -0.1f) {
        return true;
    }
    hkReal cosine = point.m_normal.dot3(other.m_normal);
    if (cosine < settings.m_maxWeldCosine) {
        hkVector4 offset;
        offset.setSub(other.m_position, point.m_position);
        if (offset.dot3(point.m_normal) <= settings.m_pointTolerance) {
            return false;
        }
    }
    return true;
}

// Collects the points on all triangles first. A point that another one makes needless is dropped.
void hkCapsuleWelderAgent::processCollision(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                            const hkCollisionInput& input, hkProcessResult& result)
{
    const hkConvexWelderShape* shape = static_cast<const hkConvexWelderShape*>(bodyB.m_shape);
    hkCollisionBody treeBody(bodyB.m_motion, &bodyB);
    treeBody.setShape(shape->m_compoundShape);
    updateAgents(bodyA, treeBody, input, createChildAgent);

    hkStackArray<hkCapsuleTriangleContacts> contacts(m_agents.getSize());
    const hkBvTreeShape* tree = static_cast<const hkBvTreeShape*>(treeBody.m_shape);
    {
        hkCollisionBody child;
        child.m_parent = &bodyB;
        child.m_motion = bodyB.m_motion;
        for (int i = 0; i < m_agents.getSize(); i++) {
            hkKeyedAgent& entry = m_agents[i];
            if (entry.m_agent != hkNullAgent::getInstance()) {
                hkShapeBuffer buffer;
                const hkShape* childShape = tree->m_collection->getChildShape(entry.m_shapeKey, buffer);
                child.setShape(childShape, entry.m_shapeKey);
                const hkShape* shapeA = bodyA.m_shape;
                int childType = childShape->getType();
                if (input.m_dispatcher->getCreateFunction(shapeA->getType(), childType)
                    == hkCapsuleTriangleAgent::create) {
                    contacts.expandOne();
                    int last = contacts.getSize() - 1;
                    hkCapsuleTriangleAgent* agent = static_cast<hkCapsuleTriangleAgent*>(entry.m_agent);
                    contacts[last].m_agent = agent;
                    contacts[last].m_isDropped[0] = false;
                    contacts[last].m_isDropped[1] = false;
                    contacts[last].m_isDropped[2] = false;
                    contacts[last].m_isDone[0] = false;
                    contacts[last].m_isDone[1] = false;
                    contacts[last].m_isDone[2] = false;
                    contacts[last].m_shapeKey = entry.m_shapeKey;
                    hkCapsuleTriangleAgent::findManifold(bodyA, child, input, agent->m_cache, 1,
                                                         contacts[last].m_points);
                } else {
                    entry.m_agent->processCollision(bodyA, child, input, result);
                }
            }
        }
    }

    int numContacts = contacts.getSize();
    for (int j = 0; j < numContacts; j++) {
        for (int k = 0; k < 3; k++) {
            if (contacts[j].m_isDropped[k] == true) {
                continue;
            }
            // The nearest point whose turn has not come.
            hkReal distance = hkMath::fabs(contacts[j].m_points[k].m_contact.m_position(3));
            int nearest = j;
            int nearestPoint = k;
            for (int l = 0; l < numContacts; l++) {
                for (int o = 0; o < 3; o++) {
                    if (contacts[l].m_isDone[o] != true
                        && hkMath::fabs(contacts[l].m_points[o].m_contact.m_position(3)) < distance) {
                        distance = hkMath::fabs(contacts[l].m_points[o].m_contact.m_position(3));
                        nearest = l;
                        nearestPoint = o;
                    }
                }
            }
            contacts[nearest].m_isDone[nearestPoint] = true;
            const hkContactPoint& point = contacts[nearest].m_points[nearestPoint].m_contact;
            for (int m = 0; m < numContacts; m++) {
                for (int n = 0; n < 3; n++) {
                    if (contacts[m].m_isDone[n] != true
                        && !hkIsIndependentPoint(point, contacts[m].m_points[n].m_contact, *input.m_settings)) {
                        contacts[m].m_isDropped[n] = true;
                    }
                }
            }
        }
    }

    for (int p = 0; p < contacts.getSize(); p++) {
        for (int q = 0; q < 3; q++) {
            if (!contacts[p].m_isDropped[q]
                && contacts[p].m_points[q].m_contact.m_position(3) < input.m_tolerance) {
                if (contacts[p].m_agent->m_contactIds[q] == 0xffff) {
                    hkCollisionBody contactBody;
                    contactBody.m_parent = &bodyB;
                    contactBody.m_motion = bodyB.m_motion;
                    hkShapeBuffer buffer;
                    const hkShape* childShape = tree->m_collection->getChildShape(contacts[p].m_shapeKey, buffer);
                    contactBody.setShape(childShape, contacts[p].m_shapeKey);
                    contacts[p].m_agent->m_contactIds[q] =
                        m_manager->addContactPoint(bodyA, contactBody, input, contacts[p].m_points[q]);
                }
                if (contacts[p].m_agent->m_contactIds[q] != 0xffff) {
                    hkProcessPoint* point = result.m_points->expandBy(1);
                    point->m_contact.m_position = contacts[p].m_points[q].m_contact.m_position;
                    point->m_contact.m_normal = contacts[p].m_points[q].m_contact.m_normal;
                    point->m_contactId = contacts[p].m_agent->m_contactIds[q];
                }
            } else {
                if (contacts[p].m_agent->m_contactIds[q] != 0xffff) {
                    m_manager->removeContactPoint(contacts[p].m_agent->m_contactIds[q]);
                    contacts[p].m_agent->m_contactIds[q] = 0xffff;
                }
            }
        }
    }
}

// Tells a dispatcher the functions for such shapes. The name is invented.
void hkRegisterCapsuleWelderAgent(hkCollisionDispatcher* dispatcher)
{
    hkAgentFunctions functions;
    functions.m_create = hkCapsuleWelderAgent::create;
    functions.m_findPenetrations = hkCapsuleWelderAgent::findPenetrations;
    functions.m_findClosestPoints = hkCapsuleWelderAgent::findClosestPoints;
    functions.m_findCastContacts = hkCapsuleWelderAgent::findCastContacts;
    dispatcher->registerAgent(functions, HK_SHAPE_CAPSULE, HK_SHAPE_CONVEX_WELDER);
    functions.m_create = hkFlippedCastAgent<hkCapsuleWelderAgent>::create;
    functions.m_findPenetrations = hkFlippedAgent<hkCapsuleWelderAgent>::findPenetrations;
    functions.m_findClosestPoints = hkFlippedAgent<hkCapsuleWelderAgent>::findClosestPoints;
    functions.m_findCastContacts = hkFlippedAgent<hkCapsuleWelderAgent>::findCastContacts;
    dispatcher->registerAgent(functions, HK_SHAPE_CONVEX_WELDER, HK_SHAPE_CAPSULE);
}
