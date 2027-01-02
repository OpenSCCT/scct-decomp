// bv_tree_agent.h -- hkBvTreeAgent, the contacts with a collection of shapes that has a tree of boxes
//
// The names of the classes and their members are invented.
#ifndef CAMPAIGN_LIB_HAVOK_BV_TREE_AGENT_H
#define CAMPAIGN_LIB_HAVOK_BV_TREE_AGENT_H

#include "aabb.h"
#include "collision_dispatcher.h"
#include "collision_filters.h"
#include "flipped_agent.h"
#include "hk_inline_array.h"

// The bodies of the shapes in a collection, one at a time.
class hkCollectionChild {
public:
    explicit hkCollectionChild(const hkCollisionBody& body)
    {
        m_body.m_parent = &body;
        m_body.m_motion = body.m_motion;
    }
    // Goes to the shape with a number.
    const hkCollisionBody& set(const hkCollisionBody&, const hkCollisionInput&, unsigned int key)
    {
        const hkShape* shape = m_collection->getChildShape(key, m_buffer);
        m_body.setShape(shape, key);
        return m_body;
    }

    const hkShapeCollection* m_collection;
    hkCollisionBody m_body;
    hkShapeBuffer m_buffer;
};

// The agent for one shape of a collection.
struct hkKeyedAgent {
    unsigned int m_shapeKey;
    int unk_04;
    hkCollisionAgent* m_agent;
};

// The contacts with a collection that has a tree of boxes: an agent for each shape near the other body.
class hkBvTreeAgent : public hkCollisionAgent {
public:
    HK_COUNTED_ALLOCATION(HK_USE_AGENT)

    explicit hkBvTreeAgent(hkContactManager* manager);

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

    // Whether nothing is done for a body that hardly moved (0x534fa0, 0x534fb0).
    static hkBool getSkipSameBox() { return s_skipSameBox; }
    static void setSkipSameBox(hkBool skip) { s_skipSameBox = skip; }

    // Makes the agent for two bodies, as the dispatcher of the input has it.
    static hkCollisionAgent* createChildAgent(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                              const hkCollisionInput& input, hkContactManager* manager);

    // Finds the shapes near the other body and makes and removes agents after them.
    void updateAgents(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB, const hkCollisionInput& input,
                      hkCreateAgentFunction createAgent);
    void updateCastAgents(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB, const hkLinearCastInput& input,
                          hkCreateAgentFunction createAgent);

    hkArray<hkKeyedAgent> m_agents;
    hkAabb m_box; // where the agents were last brought up to date

    static hkBool s_skipSameBox;
    static hkBool s_keepOrder;
};

// A turned agent keeps nothing of the bodies.
template<> hkCollisionAgent* hkFlippedCastAgent<hkBvTreeAgent>::create(const hkCollisionBody& bodyA,
                                                                       const hkCollisionBody& bodyB,
                                                                       const hkCollisionInput& input,
                                                                       hkContactManager* manager);

#endif // CAMPAIGN_LIB_HAVOK_BV_TREE_AGENT_H
