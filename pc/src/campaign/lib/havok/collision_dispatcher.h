// collision_dispatcher.h -- which agent serves for which pair of shape types
//
// All names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_COLLISION_DISPATCHER_H
#define CAMPAIGN_LIB_HAVOK_COLLISION_DISPATCHER_H

#include "collision.h"

// The types of shapes the dispatcher tells apart. The names follow the timers of the agents.
enum hkShapeType {
    HK_SHAPE_SPHERE = 4,
    HK_SHAPE_TRIANGLE = 5,
    HK_SHAPE_BOX = 6,
    HK_SHAPE_CAPSULE = 7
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

class hkCollisionDispatcher : public hkCountedObject {
public:
    void registerAgent(const hkAgentFunctions& functions, int typeA, int typeB); // 0x538960

    int unk_08[1121];
    // 0x218c: for each pair of types.
    hkClosestPointFunction m_closestPointFunctions[32][32];
};

#endif // CAMPAIGN_LIB_HAVOK_COLLISION_DISPATCHER_H
