// multi_sphere_agent.cpp -- the contacts of a hkMultiSphereShape
//
// The names of the classes and their members are invented.
#include "collision_dispatcher.h"
#include "flipped_agent.h"
#include "hk_inline_array.h"

// The contacts of a hkMultiSphereShape: an agent for each sphere that can touch.
class hkMultiSphereAgent : public hkCollisionAgent {
public:
    HK_COUNTED_ALLOCATION(HK_USE_AGENT)

    hkMultiSphereAgent(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB, const hkCollisionInput& input,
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

    static hkCollisionAgent* create(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                    const hkCollisionInput& input, hkContactManager* manager);
    static void findPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                 const hkCollisionInput& input, hkPenetrationCollector& collector);
    static void findClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                  const hkCollisionInput& input, hkPointCollector& collector);
    static void findCastContacts(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                 const hkLinearCastInput& input, hkPointCollector& collector,
                                 hkPointCollector* startCollector);

    struct Entry {
        int m_shapeKey;
        hkCollisionAgent* m_agent;
    };

    hkInlineArray<Entry, 4> m_agents;
};

// Makes an agent for each sphere.
hkMultiSphereAgent::hkMultiSphereAgent(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                       const hkCollisionInput& input, hkContactManager* manager)
    : hkCollisionAgent(manager)
{
    const hkMultiSphereShape* shape = static_cast<const hkMultiSphereShape*>(bodyA.m_shape);
    int numSpheres = shape->m_numSpheres;
    m_agents.reserveDoubling(numSpheres);
    hkSphereShape sphere(0.0f);
    hkMotionState motion(*bodyA.m_motion);
    hkCollisionBody child;
    child.m_parent = &bodyA;
    child.m_motion = &motion;
    const hkVector4* position = shape->m_spheres;
    for (int i = 0; i < numSpheres; i++) {
        hkVector4 rotated;
        const hkRotation& rotation = motion.m_transform.m_rotation;
        hkReal dx = position->x;
        hkReal dy = position->y;
        hkReal dz = position->z;
        rotated.x = dx * rotation.m_column0.x + dy * rotation.m_column1.x + dz * rotation.m_column2.x;
        rotated.y = dx * rotation.m_column0.y + dy * rotation.m_column1.y + dz * rotation.m_column2.y;
        rotated.z = dx * rotation.m_column0.z + dy * rotation.m_column1.z + dz * rotation.m_column2.z;
        motion.m_transform.m_translation.setAdd3(bodyA.m_motion->m_transform.m_translation, rotated);
        sphere.m_radius = position->w;
        child.m_shape = &sphere;
        child.m_shapeKey = i;
        hkCollisionAgent* agent = input.m_dispatcher->createAgent(child, bodyB, input, manager);
        if (agent != 0) {
            Entry& entry = m_agents.expandOne();
            entry.m_agent = agent;
            entry.m_shapeKey = i;
        }
        position++;
    }
}

// Makes an agent.
hkCollisionAgent* hkMultiSphereAgent::create(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                             const hkCollisionInput& input, hkContactManager* manager)
{
    return new hkMultiSphereAgent(bodyA, bodyB, input, manager);
}

// Lets the agent of each sphere do its part.
void hkMultiSphereAgent::processCollision(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                          const hkCollisionInput& input, hkProcessResult& result)
{
    const hkMultiSphereShape* shape = static_cast<const hkMultiSphereShape*>(bodyA.m_shape);
    hkMotionState motion(*bodyA.m_motion);
    hkSphereShape sphere(0.0f);
    hkCollisionBody child;
    child.m_parent = &bodyA;
    child.m_motion = &motion;
    const Entry* entry = m_agents.begin();
    for (int i = m_agents.getSize() - 1; i >= 0; i--) {
        const hkVector4& position = shape->m_spheres[entry->m_shapeKey];
        hkVector4 rotated;
        rotated.setRotatedInline(motion.m_transform.m_rotation, position);
        motion.m_transform.m_translation.setAdd3(bodyA.m_motion->m_transform.m_translation, rotated);
        sphere.m_radius = position.w;
        child.m_shape = &sphere;
        child.m_shapeKey = i;
        entry->m_agent->processCollision(child, bodyB, input, result);
        entry++;
    }
}

// Lets the agent of each sphere do its part.
void hkMultiSphereAgent::getClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                          const hkCollisionInput& input, hkPointCollector& collector)
{
    const hkMultiSphereShape* shape = static_cast<const hkMultiSphereShape*>(bodyA.m_shape);
    hkMotionState motion(*bodyA.m_motion);
    hkSphereShape sphere(0.0f);
    hkCollisionBody child;
    child.m_parent = &bodyA;
    child.m_motion = &motion;
    const Entry* entry = m_agents.begin();
    for (int i = m_agents.getSize() - 1; i >= 0; i--) {
        const hkVector4& position = shape->m_spheres[entry->m_shapeKey];
        hkVector4 rotated;
        rotated.setRotatedInline(motion.m_transform.m_rotation, position);
        motion.m_transform.m_translation.setAdd3(bodyA.m_motion->m_transform.m_translation, rotated);
        sphere.m_radius = position.w;
        child.m_shape = &sphere;
        child.m_shapeKey = i;
        entry->m_agent->getClosestPoints(child, bodyB, input, collector);
        entry++;
    }
}

// Lets an agent do its part for each sphere. Retail does not go on to the next agent here.
void hkMultiSphereAgent::linearCast(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                    const hkLinearCastInput& input, hkPointCollector& collector,
                                    hkPointCollector* startCollector)
{
    const hkMultiSphereShape* shape = static_cast<const hkMultiSphereShape*>(bodyA.m_shape);
    hkMotionState motion(*bodyA.m_motion);
    hkSphereShape sphere(0.0f);
    hkCollisionBody child;
    child.m_parent = &bodyA;
    child.m_motion = &motion;
    const Entry* entry = m_agents.begin();
    for (int i = m_agents.getSize() - 1; i >= 0; i--) {
        const hkVector4& position = shape->m_spheres[i];
        hkVector4 rotated;
        rotated.setRotatedInline(motion.m_transform.m_rotation, position);
        motion.m_transform.m_translation.setAdd3(bodyA.m_motion->m_transform.m_translation, rotated);
        sphere.m_radius = position.w;
        child.m_shape = &sphere;
        child.m_shapeKey = i;
        entry->m_agent->linearCast(child, bodyB, input, collector, startCollector);
    }
}

// Asks the agents of the spheres until one has found enough.
void hkMultiSphereAgent::getPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                         const hkCollisionInput& input, hkPenetrationCollector& collector)
{
    const hkMultiSphereShape* shape = static_cast<const hkMultiSphereShape*>(bodyA.m_shape);
    hkMotionState motion(*bodyA.m_motion);
    hkSphereShape sphere(0.0f);
    hkCollisionBody child;
    child.m_parent = &bodyA;
    child.m_motion = &motion;
    const Entry* entry = m_agents.begin();
    for (int i = m_agents.getSize() - 1; i >= 0; i--) {
        const hkVector4& position = shape->m_spheres[entry->m_shapeKey];
        hkVector4 rotated;
        rotated.setRotatedInline(motion.m_transform.m_rotation, position);
        motion.m_transform.m_translation.setAdd3(bodyA.m_motion->m_transform.m_translation, rotated);
        sphere.m_radius = position.w;
        child.m_shape = &sphere;
        child.m_shapeKey = i;
        entry->m_agent->getPenetrations(child, bodyB, input, collector);
        if (collector.m_earlyOut) {
            break;
        }
        entry++;
    }
}

// Deletes the agents of the spheres and the agent.
void hkMultiSphereAgent::cleanup()
{
    for (int i = 0; i < m_agents.getSize(); i++) {
        m_agents[i].m_agent->cleanup();
    }
    delete this;
}

// Lets the dispatcher find the function for each sphere.
void hkMultiSphereAgent::findPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                          const hkCollisionInput& input, hkPenetrationCollector& collector)
{
    const hkMultiSphereShape* shape = static_cast<const hkMultiSphereShape*>(bodyA.m_shape);
    hkMotionState motion(*bodyA.m_motion);
    hkSphereShape sphere(0.0f);
    hkCollisionBody child;
    child.m_parent = &bodyA;
    child.m_motion = &motion;
    int typeB = bodyB.m_shape->getType();
    for (int i = 0; i < shape->m_numSpheres; i++) {
        const hkVector4& position = shape->m_spheres[i];
        hkVector4 rotated;
        const hkRotation& rotation = motion.m_transform.m_rotation;
        hkReal dx = position.x;
        hkReal dy = position.y;
        hkReal dz = position.z;
        rotated.x = dx * rotation.m_column0.x + dy * rotation.m_column1.x + dz * rotation.m_column2.x;
        rotated.y = dx * rotation.m_column0.y + dy * rotation.m_column1.y + dz * rotation.m_column2.y;
        rotated.z = dx * rotation.m_column0.z + dy * rotation.m_column1.z + dz * rotation.m_column2.z;
        motion.m_transform.m_translation.setAdd3(bodyA.m_motion->m_transform.m_translation, rotated);
        sphere.m_radius = position.w;
        child.m_shape = &sphere;
        child.m_shapeKey = i;
        input.m_dispatcher->getPenetrationFunction(sphere.getType(), typeB)(child, bodyB, input, collector);
        if (collector.m_earlyOut) {
            break;
        }
    }
}

// Lets the dispatcher find the function for each sphere.
void hkMultiSphereAgent::findClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                           const hkCollisionInput& input, hkPointCollector& collector)
{
    const hkMultiSphereShape* shape = static_cast<const hkMultiSphereShape*>(bodyA.m_shape);
    hkMotionState motion(*bodyA.m_motion);
    hkSphereShape sphere(0.0f);
    hkCollisionBody child;
    child.m_parent = &bodyA;
    child.m_motion = &motion;
    int typeB = bodyB.m_shape->getType();
    for (int i = 0; i < shape->m_numSpheres; i++) {
        const hkVector4& position = shape->m_spheres[i];
        hkVector4 rotated;
        const hkRotation& rotation = motion.m_transform.m_rotation;
        hkReal dx = position.x;
        hkReal dy = position.y;
        hkReal dz = position.z;
        rotated.x = dx * rotation.m_column0.x + dy * rotation.m_column1.x + dz * rotation.m_column2.x;
        rotated.y = dx * rotation.m_column0.y + dy * rotation.m_column1.y + dz * rotation.m_column2.y;
        rotated.z = dx * rotation.m_column0.z + dy * rotation.m_column1.z + dz * rotation.m_column2.z;
        motion.m_transform.m_translation.setAdd3(bodyA.m_motion->m_transform.m_translation, rotated);
        sphere.m_radius = position.w;
        child.m_shape = &sphere;
        child.m_shapeKey = i;
        input.m_dispatcher->getClosestPointFunction(sphere.getType(), typeB)(child, bodyB, input, collector);
    }
}

// Lets the dispatcher find the function for each sphere.
void hkMultiSphereAgent::findCastContacts(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                          const hkLinearCastInput& input, hkPointCollector& collector,
                                          hkPointCollector* startCollector)
{
    const hkMultiSphereShape* shape = static_cast<const hkMultiSphereShape*>(bodyA.m_shape);
    hkMotionState motion(*bodyA.m_motion);
    hkSphereShape sphere(0.0f);
    hkCollisionBody child;
    child.m_parent = &bodyA;
    child.m_motion = &motion;
    int typeB = bodyB.m_shape->getType();
    for (int i = 0; i < shape->m_numSpheres; i++) {
        const hkVector4& position = shape->m_spheres[i];
        hkVector4 rotated;
        const hkRotation& rotation = motion.m_transform.m_rotation;
        hkReal dx = position.x;
        hkReal dy = position.y;
        hkReal dz = position.z;
        rotated.x = dx * rotation.m_column0.x + dy * rotation.m_column1.x + dz * rotation.m_column2.x;
        rotated.y = dx * rotation.m_column0.y + dy * rotation.m_column1.y + dz * rotation.m_column2.y;
        rotated.z = dx * rotation.m_column0.z + dy * rotation.m_column1.z + dz * rotation.m_column2.z;
        motion.m_transform.m_translation.setAdd3(bodyA.m_motion->m_transform.m_translation, rotated);
        sphere.m_radius = position.w;
        child.m_shape = &sphere;
        child.m_shapeKey = i;
        input.m_dispatcher->getCastFunction(sphere.getType(), typeB)(child, bodyB, input, collector, startCollector);
    }
}

// Tells a dispatcher the functions for several spheres. The name is invented.
void hkRegisterMultiSphereAgent(hkCollisionDispatcher* dispatcher)
{
    hkAgentFunctions functions;
    functions.m_create = hkFlippedCastAgent<hkMultiSphereAgent>::create;
    functions.m_findPenetrations = hkFlippedAgent<hkMultiSphereAgent>::findPenetrations;
    functions.m_findClosestPoints = hkFlippedAgent<hkMultiSphereAgent>::findClosestPoints;
    functions.m_findCastContacts = hkFlippedAgent<hkMultiSphereAgent>::findCastContacts;
    dispatcher->registerAgent(functions, HK_SHAPE_ANY, HK_SHAPE_MULTI_SPHERE);
    functions.m_create = hkMultiSphereAgent::create;
    functions.m_findPenetrations = hkMultiSphereAgent::findPenetrations;
    functions.m_findClosestPoints = hkMultiSphereAgent::findClosestPoints;
    functions.m_findCastContacts = hkMultiSphereAgent::findCastContacts;
    dispatcher->registerAgent(functions, HK_SHAPE_MULTI_SPHERE, HK_SHAPE_ANY);
}
