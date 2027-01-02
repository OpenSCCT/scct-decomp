// mopp_agent.cpp -- the contacts with a collection of shapes whose tree is a program
//
// "TtMopp" is a timer text in retail. The names of the classes and their members are invented.
#include "mopp_agent.h"
#include "flipped_agent.h"
#include "mopp_code.h"

// Notes the manager.
hkMoppAgent::hkMoppAgent(hkContactManager* manager)
    : hkBvTreeAgent(manager)
{
}

// Makes the agent for two trees. The larger tree is searched for the parts of the other one.
hkCollisionAgent* hkMoppAgent::createForTwo(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                            const hkCollisionInput&, hkContactManager* manager)
{
    const hkMoppCode* codeA = static_cast<const hkMoppBvTreeShape*>(bodyA.m_shape)->m_code;
    const hkMoppCode* codeB = static_cast<const hkMoppBvTreeShape*>(bodyB.m_shape)->m_code;
    if (codeA->getProgramSize() < codeB->getProgramSize()) {
        return new hkMoppAgent(manager);
    }
    return new hkFlippedCastAgent<hkMoppAgent>(manager);
}

// Tells a dispatcher the functions for such shapes. The name is invented.
void hkRegisterMoppAgent(hkCollisionDispatcher* dispatcher)
{
    hkAgentFunctions functions;
    functions.m_create = hkFlippedCastAgent<hkBvTreeAgent>::create;
    functions.m_findPenetrations = hkFlippedAgent<hkMoppAgent>::findPenetrations;
    functions.m_findClosestPoints = hkFlippedAgent<hkMoppAgent>::findClosestPoints;
    functions.m_findCastContacts = hkFlippedAgent<hkMoppAgent>::findCastContacts;
    dispatcher->registerAgent(functions, HK_SHAPE_MOPP, HK_SHAPE_ANY);
    functions.m_create = hkBvTreeAgent::create;
    functions.m_findPenetrations = hkMoppAgent::findPenetrations;
    functions.m_findClosestPoints = hkMoppAgent::findClosestPoints;
    functions.m_findCastContacts = hkMoppAgent::findCastContacts;
    dispatcher->registerAgent(functions, HK_SHAPE_ANY, HK_SHAPE_MOPP);
    functions.m_create = hkMoppAgent::createForTwo;
    functions.m_findPenetrations = hkMoppAgent::findPenetrations;
    functions.m_findClosestPoints = hkMoppAgent::findClosestPoints;
    functions.m_findCastContacts = hkMoppAgent::findCastContacts;
    dispatcher->registerAgent(functions, HK_SHAPE_MOPP, HK_SHAPE_MOPP);
}
