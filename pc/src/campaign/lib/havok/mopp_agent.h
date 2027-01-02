// mopp_agent.h -- hkMoppAgent, the contacts with a collection of shapes whose tree is a program
//
// "TtMopp" is a timer text in retail. The names of the classes and their members are invented.
#ifndef CAMPAIGN_LIB_HAVOK_MOPP_AGENT_H
#define CAMPAIGN_LIB_HAVOK_MOPP_AGENT_H

#include "bv_tree_agent.h"

// A box on its way through the space of a tree.
struct hkMoppCastQuery {
    hkVector4 m_from;
    hkVector4 m_to;
    hkVector4 m_halfExtents;
    int unk_30;
    const hkCollisionBody* m_bodyA;
    const hkCollisionBody* m_bodyB;
    const hkLinearCastInput* m_input;
};

// Runs the program of a tree for a box on its way.
class hkMoppCastMachine {
public:
    // Casts the first body at every shape on the way (0x54ceb0).
    void run(const hkMoppCastQuery& query, hkPointCollector& collector, hkPointCollector* startCollector);

    int unk_00[4];
    const struct hkMoppCode* m_code;
    hkReal m_scale;
    int m_typeA;
    hkReal unk_1c;
    hkReal unk_20;
    hkPointCollector* m_collector;
    hkPointCollector* m_startCollector;
    const hkMoppCastQuery* m_query;
};

// The same as its base for a hkMoppBvTreeShape, but for casts.
class hkMoppAgent : public hkBvTreeAgent {
public:
    explicit hkMoppAgent(hkContactManager* manager);

    static hkCollisionAgent* createForTwo(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                          const hkCollisionInput& input, hkContactManager* manager);
    static void findCastContacts(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                 const hkLinearCastInput& input, hkPointCollector& collector,
                                 hkPointCollector* startCollector);
};

#endif // CAMPAIGN_LIB_HAVOK_MOPP_AGENT_H
