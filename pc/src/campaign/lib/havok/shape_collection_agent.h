// shape_collection_agent.h -- hkShapeCollectionAgent, the contacts of a shape made of numbered shapes
//
// The names of the class and its members are invented.
#ifndef CAMPAIGN_LIB_HAVOK_SHAPE_COLLECTION_AGENT_H
#define CAMPAIGN_LIB_HAVOK_SHAPE_COLLECTION_AGENT_H

#include "collision_dispatcher.h"
#include "collision_filters.h"
#include "hk_inline_array.h"

// The contacts of a shape made of numbered shapes: an agent for each number.
class hkShapeCollectionAgent : public hkCollisionAgent {
public:
    HK_COUNTED_ALLOCATION(HK_USE_AGENT)

    hkShapeCollectionAgent(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB, const hkCollisionInput& input,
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

    // The place of the agent for a number, -1 if it has none.
    __forceinline int findAgent(int key) const
    {
        for (int i = 0; i < m_agents.getSize(); i++) {
            if (m_agents[i].m_shapeKey == key) {
                return i;
            }
        }
        return -1;
    }

    struct Entry {
        int m_shapeKey;
        hkCollisionAgent* m_agent;
    };

    hkInlineArray<Entry, 4> m_agents;
};

#endif // CAMPAIGN_LIB_HAVOK_SHAPE_COLLECTION_AGENT_H
