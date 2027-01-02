// collision_dispatcher_views.h -- hkCollisionDispatcher with the tables that decide which agent serves a pair
//
// The names are invented, except for the text of a warning that calls the entries agents and their keys types.
#ifndef CAMPAIGN_LIB_HAVOK_COLLISION_DISPATCHER_VIEWS_H
#define CAMPAIGN_LIB_HAVOK_COLLISION_DISPATCHER_VIEWS_H

#include "collision.h"
#include "hk_array.h"

typedef hkCollisionAgent* (*hkCreateAgentFunction)(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                                   const hkCollisionInput& input, hkContactManager* manager);
typedef void (*hkPenetrationFunction)(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                      const hkCollisionInput& input, hkPenetrationCollector& collector);
typedef void (*hkClosestPointFunction)(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                       const hkCollisionInput& input, hkPointCollector& collector);
typedef void (*hkCastFunction)(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                               const hkLinearCastInput& input, hkPointCollector& collector,
                               hkPointCollector* startCollector);

// The functions of one class of agents.
struct hkAgentFunctions {
    hkCreateAgentFunction m_create;
    hkPenetrationFunction m_findPenetrations;
    hkClosestPointFunction m_findClosestPoints;
    hkCastFunction m_findCastContacts;
};

// Makes the contact managers for pairs of bodies of certain qualities.
class hkContactManagerFactory : public hkCountedObject {
public:
    virtual hkContactManager* create(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                     const hkCollisionInput& input) = 0;
};

// The name of a type of shapes (0x53bc70), and the same number for everything else.
const char* hkGetShapeTypeName(int type);

// VIEW: all of hkCollisionDispatcher, to be joined with collision_dispatcher.h
class hkCollisionDispatcher : public hkCountedObject {
public:
    HK_COUNTED_ALLOCATION(HK_USE_FILTER)

    enum { NUM_QUALITIES = 8, NUM_TYPES = 32, TYPE_ANY = -1, LOWEST_PRIORITY = 100 };

    // A type of shapes that is also of another, more general type.
    struct TypeLink {
        int m_type;
        int m_baseType;
    };
    // A call of registerAgent, which is repeated when a type link comes later.
    struct Registration {
        int m_typeA;
        int m_typeB;
        hkBool m_warns;
        hkAgentFunctions m_functions;
    };
    // For which types the agent of a pair was registered, and how many links lie between; 100 without any.
    struct Origin {
        char m_typeA;
        char m_typeB;
        char m_distance;
    };

    // The first function and the factory serve every pair that has no others.
    hkCollisionDispatcher(hkCreateAgentFunction create, hkContactManagerFactory* factory);
    virtual ~hkCollisionDispatcher();

    void resetFunctions();
    void setWarns(hkBool warns);
    void setContactManagerFactory(hkContactManagerFactory* factory, int qualityA, int qualityB);
    void registerAgent(const hkAgentFunctions& functions, int typeA, int typeB);
    void registerAgentForLinks(const hkAgentFunctions& functions, int typeA, int typeB, int originA, int originB,
                               int distance);
    void registerTypeLink(int type, int baseType);
    void addTypeMask(int type, int baseType, int distance); // 0x538770
    void print() const;

    hkCreateAgentFunction m_defaultCreate;
    hkContactManagerFactory* m_contactManagerFactories[NUM_QUALITIES][NUM_QUALITIES];
    // For each type the bits of it and of its more general types.
    int m_typeMasks[NUM_TYPES];
    hkCreateAgentFunction m_createFunctions[NUM_TYPES][NUM_TYPES];
    hkPenetrationFunction m_penetrationFunctions[NUM_TYPES][NUM_TYPES];
    hkClosestPointFunction m_closestPointFunctions[NUM_TYPES][NUM_TYPES];
    hkCastFunction m_castFunctions[NUM_TYPES][NUM_TYPES];
    Origin m_origins[NUM_TYPES][NUM_TYPES];
    hkBool m_hasAgents;
    hkBool m_warns;
    hkArray<TypeLink> m_typeLinks;
    hkArray<Registration> m_registrations;
};

#endif // CAMPAIGN_LIB_HAVOK_COLLISION_DISPATCHER_VIEWS_H
