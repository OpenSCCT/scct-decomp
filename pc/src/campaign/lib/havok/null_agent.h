// null_agent.h -- hkNullAgent, which stands where two shapes do not collide
//
// The names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_NULL_AGENT_H
#define CAMPAIGN_LIB_HAVOK_NULL_AGENT_H

#include "collision.h"

class hkNullAgent : public hkCollisionAgent {
public:
    hkNullAgent() : hkCollisionAgent(0) {}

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

    static hkNullAgent* getInstance(); // 0x540840
    static hkCollisionAgent* create(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                    const hkCollisionInput& input, hkContactManager* manager); // 0x540830

    static hkNullAgent s_instance; // 0x111cf408
};

#endif // CAMPAIGN_LIB_HAVOK_NULL_AGENT_H
