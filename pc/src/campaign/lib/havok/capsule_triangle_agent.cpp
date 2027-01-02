// capsule_triangle_agent.cpp -- the contacts of a capsule and a triangle
//
// The names of the classes and their members are invented.
#include "capsule_triangle_agent.h"
#include "collision_dispatcher.h"
#include "flipped_agent.h"

// Forgets the contacts and deletes the agent.
void hkCapsuleTriangleAgent::cleanup()
{
    for (int i = 0; i < 3; i++) {
        if (m_contactIds[i] != 0xffff) {
            m_manager->removeContactPoint(m_contactIds[i]);
        }
    }
    delete this;
}

// Makes an agent.
hkCollisionAgent* hkCapsuleTriangleAgent::create(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                                 const hkCollisionInput& input, hkContactManager* manager)
{
    return new hkCapsuleTriangleAgent(bodyA, bodyB, input, manager);
}

// Tells a dispatcher the functions for capsules with triangles. The name is invented.
void hkRegisterCapsuleTriangleAgent(hkCollisionDispatcher* dispatcher)
{
    hkAgentFunctions functions;
    functions.m_create = hkFlippedAgent<hkCapsuleTriangleAgent>::create;
    functions.m_findPenetrations = hkFlippedAgent<hkCapsuleTriangleAgent>::findPenetrations;
    functions.m_findClosestPoints = hkFlippedAgent<hkCapsuleTriangleAgent>::findClosestPoints;
    functions.m_findCastContacts = hkFlippedAgent<hkCapsuleTriangleAgent>::findCastContacts;
    dispatcher->registerAgent(functions, HK_SHAPE_TRIANGLE, HK_SHAPE_CAPSULE);
    functions.m_create = hkCapsuleTriangleAgent::create;
    functions.m_findPenetrations = hkCapsuleTriangleAgent::findPenetrations;
    functions.m_findClosestPoints = hkCapsuleTriangleAgent::findClosestPoints;
    functions.m_findCastContacts = hkCapsuleTriangleAgent::findCastContacts;
    dispatcher->registerAgent(functions, HK_SHAPE_CAPSULE, HK_SHAPE_TRIANGLE);
}
