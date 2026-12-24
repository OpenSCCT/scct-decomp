// height_field_agent.cpp -- the contacts of a height field
//
// The names of the classes and their members are invented.
#include "collision_dispatcher.h"
#include "flipped_agent.h"

// The contacts of a shape made of spheres and a height field: one for each sphere.
class hkHeightFieldAgent : public hkCollisionAgent {
public:
    HK_COUNTED_ALLOCATION(HK_USE_AGENT)

    hkHeightFieldAgent(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB, const hkCollisionInput& input,
                       hkContactManager* manager);

    virtual void getPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                 const hkCollisionInput& input, hkPenetrationCollector& collector)
    {
        findPenetrations(bodyA, bodyB, input, collector);
    }
    virtual void getClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                  const hkCollisionInput& input, hkPointCollector& collector)
    {
        findClosestPoints(bodyA, bodyB, input, collector);
    }
    virtual void linearCast(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                            const hkLinearCastInput& input, hkPointCollector& collector,
                            hkPointCollector* startCollector)
    {
        findCastContacts(bodyA, bodyB, input, collector, startCollector);
    }
    virtual void processCollision(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                  const hkCollisionInput& input, hkProcessResult& result);
    virtual void cleanup();

    static hkCollisionAgent* create(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                    const hkCollisionInput& input, hkContactManager* manager);
    static void findPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                 const hkCollisionInput& input, hkPenetrationCollector& collector);
    static void findClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                  const hkCollisionInput& input, hkPointCollector& collector);
    static void findCastContacts(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                 const hkLinearCastInput& input, hkPointCollector& collector,
                                 hkPointCollector* startCollector);

    // For each sphere; 0xffff without a contact.
    hkArray<unsigned short> m_contactIds;
};

// Makes room for the contacts of all spheres.
hkHeightFieldAgent::hkHeightFieldAgent(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                       const hkCollisionInput& input, hkContactManager* manager)
    : hkCollisionAgent(manager)
{
    if (manager) {
        hkSphereRepShape::SpheresInfo info;
        static_cast<const hkSphereRepShape*>(bodyA.m_shape)->getSpheresInfo(info);
        m_contactIds.setSize(info.m_numSpheres, 0xffff);
    }
}

// Makes an agent.
hkCollisionAgent* hkHeightFieldAgent::create(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                             const hkCollisionInput& input, hkContactManager* manager)
{
    return new hkHeightFieldAgent(bodyA, bodyB, input, manager);
}

// Forgets the contacts and deletes the agent.
void hkHeightFieldAgent::cleanup()
{
    if (m_manager) {
        for (int i = 0; i < m_contactIds.getSize(); i++) {
            if (m_contactIds[i] != 0xffff) {
                m_manager->removeContactPoint(m_contactIds[i]);
            }
        }
    }
    delete this;
}

// Tells a dispatcher the functions for shapes made of spheres with height fields. The name is invented.
void hkRegisterHeightFieldAgent(hkCollisionDispatcher* dispatcher)
{
    hkAgentFunctions functions;
    functions.m_create = hkFlippedCastAgent<hkHeightFieldAgent>::create;
    functions.m_findPenetrations = hkFlippedAgent<hkHeightFieldAgent>::findPenetrations;
    functions.m_findClosestPoints = hkFlippedAgent<hkHeightFieldAgent>::findClosestPoints;
    functions.m_findCastContacts = hkFlippedAgent<hkHeightFieldAgent>::findCastContacts;
    dispatcher->registerAgent(functions, HK_SHAPE_HEIGHT_FIELD, HK_SHAPE_SPHERE_REP);
    functions.m_create = hkHeightFieldAgent::create;
    functions.m_findPenetrations = hkHeightFieldAgent::findPenetrations;
    functions.m_findClosestPoints = hkHeightFieldAgent::findClosestPoints;
    functions.m_findCastContacts = hkHeightFieldAgent::findCastContacts;
    dispatcher->registerAgent(functions, HK_SHAPE_SPHERE_REP, HK_SHAPE_HEIGHT_FIELD);
}
