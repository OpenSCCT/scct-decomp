// collision_dispatcher.h -- which agent serves for which pair of shape types
//
// All names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_COLLISION_DISPATCHER_H
#define CAMPAIGN_LIB_HAVOK_COLLISION_DISPATCHER_H

#include "collision.h"

// The types of shapes the dispatcher tells apart: what getType gives for the class of that name.
enum hkShapeType {
    HK_SHAPE_ANY = -1,
    HK_SHAPE_CONVEX = 1,
    HK_SHAPE_COLLECTION = 2,
    HK_SHAPE_BV_TREE = 3,
    HK_SHAPE_SPHERE = 4,
    HK_SHAPE_TRIANGLE = 5,
    HK_SHAPE_BOX = 6,
    HK_SHAPE_CAPSULE = 7,
    HK_SHAPE_CONVEX_VERTICES = 8,
    HK_SHAPE_MULTI_SPHERE = 9,
    HK_SHAPE_LIST = 10,
    HK_SHAPE_MESH = 11,
    HK_SHAPE_MULTI_RAY = 12,
    HK_SHAPE_HEIGHT_FIELD = 13,
    HK_SHAPE_SPHERE_REP = 16,
    HK_SHAPE_BV = 17,
    HK_SHAPE_PLANE = 18,
    HK_SHAPE_MOPP = 19,
    HK_SHAPE_CONVEX_WELDER = 20,
    HK_SHAPE_TRANSFORM = 21,
    HK_SHAPE_PHANTOM_CALLBACK = 22,
    HK_SHAPE_CONVEX_SWEEP = 23
};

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

class hkCollisionDispatcher : public hkCountedObject {
public:
    HK_COUNTED_ALLOCATION(HK_USE_FILTER)

    // The first function and the factory serve every pair that has no others.
    hkCollisionDispatcher(hkCreateAgentFunction create, hkContactManagerFactory* factory); // 0x538c10

    // Gives a factory to all pairs with a body of a quality.
    void registerContactManagerFactory(hkContactManagerFactory* factory, int quality); // 0x538360
    void registerAgent(const hkAgentFunctions& functions, int typeA, int typeB); // 0x538960

    // Makes the agent for two bodies.
    __forceinline hkCollisionAgent* createAgent(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                                const hkCollisionInput& input, hkContactManager* manager) const
    {
        int typeA = bodyA.m_shape->getType();
        int typeB = bodyB.m_shape->getType();
        hkCreateAgentFunction create = m_createFunctions[typeA][typeB];
        return create(bodyA, bodyB, input, manager);
    }
    hkCreateAgentFunction getCreateFunction(int typeA, int typeB) const { return m_createFunctions[typeA][typeB]; }
    hkPenetrationFunction getPenetrationFunction(int typeA, int typeB) const
    {
        return m_penetrationFunctions[typeA][typeB];
    }
    hkClosestPointFunction getClosestPointFunction(int typeA, int typeB) const
    {
        return m_closestPointFunctions[typeA][typeB];
    }
    hkCastFunction getCastFunction(int typeA, int typeB) const { return m_castFunctions[typeA][typeB]; }

    int unk_08;
    // By the qualities of the two bodies.
    hkContactManagerFactory* m_contactManagerFactories[8][8];
    int unk_10c[32];
    // 0x18c: for each pair of types.
    hkCreateAgentFunction m_createFunctions[32][32];
    // 0x118c
    hkPenetrationFunction m_penetrationFunctions[32][32];
    // 0x218c
    hkClosestPointFunction m_closestPointFunctions[32][32];
    // 0x318c
    hkCastFunction m_castFunctions[32][32];
    // 0x418c
    unsigned char unk_418c[3][32][32];
    // 0x4d8c
    hkBool unk_4d8c;
    hkBool unk_4d8d;
    hkArray<int> unk_4d90;
    hkArray<int> unk_4d9c;
};

#endif // CAMPAIGN_LIB_HAVOK_COLLISION_DISPATCHER_H
