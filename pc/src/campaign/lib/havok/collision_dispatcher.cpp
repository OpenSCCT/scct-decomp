// collision_dispatcher.cpp -- how hkCollisionDispatcher fills the tables that decide which agent serves a pair
#include "collision_dispatcher_views.h"
#include "hk_error.h"
#include "hk_streams.h"
#include "text_string.h"

// Stands for the penetration test of a pair of types that has no agent. It does nothing. The name is invented.
void findNoPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                               const hkCollisionInput& input, hkPenetrationCollector& collector)
{
}

// Stands for the closest points of a pair of types that has no agent. It does nothing. The name is invented.
void findNoClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                const hkCollisionInput& input, hkPointCollector& collector)
{
}

// Stands for the linear cast of a pair of types that has no agent. It does nothing. The name is invented.
void findNoCastContacts(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                               const hkLinearCastInput& input, hkPointCollector& collector,
                               hkPointCollector* startCollector)
{
}

// Leaves every pair of types without an agent of its own. The name is invented.
void hkCollisionDispatcher::resetFunctions()
{
    for (int typeA = 0; typeA < NUM_TYPES; ++typeA) {
        for (int typeB = 0; typeB < NUM_TYPES; ++typeB) {
            m_createFunctions[typeA][typeB] = m_defaultCreate;
            m_penetrationFunctions[typeA][typeB] = findNoPenetrations;
            m_closestPointFunctions[typeA][typeB] = findNoClosestPoints;
            m_castFunctions[typeA][typeB] = findNoCastContacts;
            m_origins[typeA][typeB].m_distance = LOWEST_PRIORITY;
        }
    }
}

// Switches the warning about agents that take the place of better ones. The name is invented.
void hkCollisionDispatcher::setWarns(hkBool warns)
{
    m_warns = warns;
}

// Gives a factory to the pairs of bodies of two qualities, in both orders. The name is invented.
void hkCollisionDispatcher::setContactManagerFactory(hkContactManagerFactory* factory, int qualityA, int qualityB)
{
    factory->addReference();
    m_contactManagerFactories[qualityB][qualityA]->removeReference();
    m_contactManagerFactories[qualityB][qualityA] = factory;
    factory->addReference();
    m_contactManagerFactories[qualityA][qualityB]->removeReference();
    m_contactManagerFactories[qualityA][qualityB] = factory;
}

// Enters the functions of an agent for two types and for all types that are linked to them. The name is invented.
void hkCollisionDispatcher::registerAgentForLinks(const hkAgentFunctions& functions, int typeA, int typeB, int originA,
                                                  int originB, int distance)
{
    m_hasAgents = true;
    for (int i = 0; i < m_typeLinks.getSize(); ++i) {
        const TypeLink& link = m_typeLinks[i];
        if (link.m_baseType == typeA || link.m_baseType == typeB) {
            if (link.m_baseType == typeA) {
                registerAgentForLinks(functions, link.m_type, typeB, originA, originB, distance + 1);
            } else {
                registerAgentForLinks(functions, typeA, link.m_type, originA, originB, distance + 1);
            }
        }
    }

    int beginA = typeA;
    int beginB = typeB;
    int endA = typeA + 1;
    int endB = typeB + 1;
    int priority = distance;
    if (typeA == TYPE_ANY) {
        beginA = 1;
        endA = NUM_TYPES;
        ++priority;
    }
    if (typeB == TYPE_ANY) {
        beginB = 1;
        endB = NUM_TYPES;
        ++priority;
    }
    for (int a = beginA; a < endA; ++a) {
        for (int b = beginB; b < endB; ++b) {
            m_createFunctions[a][b] = functions.m_create;
            m_penetrationFunctions[a][b] = functions.m_findPenetrations;
            m_closestPointFunctions[a][b] = functions.m_findClosestPoints;
            m_castFunctions[a][b] = functions.m_findCastContacts;
            if (m_warns && priority > m_origins[a][b].m_distance) {
                const char* oldA = hkGetShapeTypeName(m_origins[a][b].m_typeA);
                const char* oldB = hkGetShapeTypeName(m_origins[a][b].m_typeB);
                const char* newA = hkGetShapeTypeName(typeA);
                const char* newB = hkGetShapeTypeName(typeB);
                char text[1024];
                hkString::snprintf(text, 1000,
                                   "Agent handling types <%s-%s> would override more specialized agent <%s-%s>\n"
                                   "Maybe the order of registering your collision agent is wrong, make sure you "
                                   "register your alternate type agents first",
                                   newA, newB, oldA, oldB);
            }
            m_origins[a][b].m_distance = (char)priority;
            m_origins[a][b].m_typeA = (char)originA;
            m_origins[a][b].m_typeB = (char)originB;
        }
    }
}

// Writes the tables to the stream of the error handler. The name is invented.
void hkCollisionDispatcher::print() const
{
    for (int typeA = 0; typeA < NUM_TYPES; ++typeA) {
        hkErrorHandlerInstance->getStream()->printf("\nEntries for %s\n", hkGetShapeTypeName(typeA));
        for (int typeB = 1; typeB < NUM_TYPES; ++typeB) {
            const Origin& origin = m_origins[typeA][typeB];
            if (origin.m_distance < LOWEST_PRIORITY) {
                const char* name = hkGetShapeTypeName(typeB);
                const char* originA = hkGetShapeTypeName(origin.m_typeA);
                const char* originB = hkGetShapeTypeName(origin.m_typeB);
                hkErrorHandlerInstance->getStream()->printf("\tvs %30s   <%i:%s-%s>\n", name, origin.m_distance, originA,
                                                            originB);
            }
        }
    }
}

// Enters the functions of an agent for two types. An older entry for the same types goes away.
void hkCollisionDispatcher::registerAgent(const hkAgentFunctions& functions, int typeA, int typeB)
{
    for (int i = 0; i < m_registrations.getSize(); ++i) {
        const Registration& old = m_registrations[i];
        if (old.m_typeA == typeA && old.m_typeB == typeB) {
            m_registrations.removeAtInOrder(i);
            --i;
        }
    }
    Registration& registration = m_registrations.expandOne();
    registration.m_typeA = typeA;
    registration.m_typeB = typeB;
    registration.m_functions = functions;
    registration.m_warns = m_warns;
    registerAgentForLinks(functions, typeA, typeB, typeA, typeB, 0);
}

// Makes a type also count as a more general one. Agents that came before are entered again. The name is invented.
void hkCollisionDispatcher::registerTypeLink(int type, int baseType)
{
    if (m_hasAgents) {
        resetFunctions();
        hkBool warns = m_warns;
        for (int i = 0; i < m_registrations.getSize(); ++i) {
            const Registration& registration = m_registrations[i];
            m_warns = registration.m_warns;
            registerAgent(registration.m_functions, registration.m_typeA, registration.m_typeB);
        }
        m_warns = warns;
    }
    for (int j = 0; j < m_typeLinks.getSize(); ++j) {
        const TypeLink& link = m_typeLinks[j];
        if (link.m_type == type && link.m_baseType == baseType) {
            m_typeLinks.removeAtInOrder(j);
            --j;
        }
    }
    addTypeMask(type, baseType, 0);
    TypeLink& newLink = m_typeLinks.expandOne();
    newLink.m_type = type;
    newLink.m_baseType = baseType;
}

// Makes a dispatcher that gives every pair the same agent and the same factory.
hkCollisionDispatcher::hkCollisionDispatcher(hkCreateAgentFunction create, hkContactManagerFactory* factory)
    : m_defaultCreate(create)
{
    m_hasAgents = false;
    m_warns = true;
    for (int qualityA = 0; qualityA < NUM_QUALITIES; ++qualityA) {
        for (int qualityB = 0; qualityB < NUM_QUALITIES; ++qualityB) {
            m_contactManagerFactories[qualityA][qualityB] = factory;
            if (factory) {
                factory->addReference();
            }
        }
    }
    for (int type = 0; type < NUM_TYPES; ++type) {
        m_typeMasks[type] = 1 << type;
    }
    resetFunctions();
}

// Gives the factories back.
hkCollisionDispatcher::~hkCollisionDispatcher()
{
    for (int qualityA = 0; qualityA < NUM_QUALITIES; ++qualityA) {
        for (int qualityB = 0; qualityB < NUM_QUALITIES; ++qualityB) {
            if (m_contactManagerFactories[qualityA][qualityB]) {
                m_contactManagerFactories[qualityA][qualityB]->removeReference();
            }
        }
    }
}
