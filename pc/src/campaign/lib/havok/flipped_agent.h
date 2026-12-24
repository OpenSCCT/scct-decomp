// flipped_agent.h -- lets an agent for the shapes A and B serve for B and A
//
// All names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_FLIPPED_AGENT_H
#define CAMPAIGN_LIB_HAVOK_FLIPPED_AGENT_H

#include "collision.h"

// Gives the pairs to another collector with the bodies exchanged.
class hkFlippedPenetrationCollector : public hkPenetrationCollector {
public:
    hkFlippedPenetrationCollector(hkPenetrationCollector& collector) : m_collector(collector) {}
    virtual void addPair(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB);

    hkPenetrationCollector& m_collector;
};

// Gives the points to another collector with the bodies exchanged.
class hkFlippedPointCollector : public hkPointCollector {
public:
    hkFlippedPointCollector(hkPointCollector& collector) : m_collector(collector) {}
    virtual void addPoint(const hkBodyContactPoint& point);

    hkPointCollector& m_collector;
};

// The same for a cast: the points go back along the path.
class hkFlippedCastCollector : public hkPointCollector {
public:
    hkFlippedCastCollector(const hkVector4& path, hkPointCollector& collector) : m_path(path), m_collector(collector) {}
    virtual void addPoint(const hkBodyContactPoint& point);

    hkVector4 m_path;
    hkPointCollector& m_collector;
};

// The agent AGENT with the bodies exchanged.
template<class AGENT> class hkFlippedAgent : public AGENT {
public:
    __forceinline hkFlippedAgent(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB, const hkCollisionInput& input,
                   hkContactManager* manager)
        : AGENT(bodyB, bodyA, input, manager)
    {
    }
    // For an agent that keeps nothing of the bodies.
    explicit hkFlippedAgent(hkContactManager* manager) : AGENT(manager) {}

    virtual void getPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                 const hkCollisionInput& input, hkPenetrationCollector& collector)
    {
        hkFlippedPenetrationCollector flipped(collector);
        AGENT::getPenetrations(bodyB, bodyA, input, flipped);
    }
    virtual void getClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                  const hkCollisionInput& input, hkPointCollector& collector)
    {
        hkFlippedPointCollector flipped(collector);
        AGENT::getClosestPoints(bodyB, bodyA, input, flipped);
    }
    virtual void processCollision(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                  const hkCollisionInput& input, hkProcessResult& result)
    {
        int i = result.m_points->getSize();
        AGENT::processCollision(bodyB, bodyA, input, result);
        for (; i < result.m_points->getSize(); i++) {
            hkVector4& normal = (*result.m_points)[i].m_contact.m_normal;
            normal.setNeg(normal);
        }
    }
    virtual void updateFilter(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                              const hkCollisionInput& input)
    {
        AGENT::updateFilter(bodyB, bodyA, input);
    }

    static hkCollisionAgent* create(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                    const hkCollisionInput& input, hkContactManager* manager)
    {
        return new hkFlippedAgent(bodyA, bodyB, input, manager);
    }
    static void findPenetrations(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                 const hkCollisionInput& input, hkPenetrationCollector& collector)
    {
        hkFlippedPenetrationCollector flipped(collector);
        AGENT::findPenetrations(bodyB, bodyA, input, flipped);
    }
    static void findClosestPoints(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                  const hkCollisionInput& input, hkPointCollector& collector)
    {
        hkFlippedPointCollector flipped(collector);
        AGENT::findClosestPoints(bodyB, bodyA, input, flipped);
    }
    static void findCastContacts(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                 const hkLinearCastInput& input, hkPointCollector& collector,
                                 hkPointCollector* startCollector)
    {
        hkLinearCastInput flippedInput;
        flippedInput.setFlipped(input);
        hkFlippedCastCollector flipped(input.m_path, collector);
        if (startCollector) {
            hkFlippedCastCollector flippedStart(input.m_path, *startCollector);
            AGENT::findCastContacts(bodyB, bodyA, flippedInput, flipped, &flippedStart);
        } else {
            AGENT::findCastContacts(bodyB, bodyA, flippedInput, flipped, 0);
        }
    }
};

// The same for an agent whose cast depends on the order of the bodies.
template<class AGENT> class hkFlippedCastAgent : public hkFlippedAgent<AGENT> {
public:
    __forceinline hkFlippedCastAgent(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB, const hkCollisionInput& input,
                       hkContactManager* manager)
        : hkFlippedAgent<AGENT>(bodyA, bodyB, input, manager)
    {
    }
    // For an agent that keeps nothing of the bodies.
    explicit hkFlippedCastAgent(hkContactManager* manager) : hkFlippedAgent<AGENT>(manager) {}

    virtual void linearCast(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB, const hkLinearCastInput& input,
                            hkPointCollector& collector, hkPointCollector* startCollector)
    {
        hkLinearCastInput flippedInput;
        flippedInput.setFlipped(input);
        hkFlippedCastCollector flipped(input.m_path, collector);
        if (startCollector) {
            hkFlippedCastCollector flippedStart(input.m_path, *startCollector);
            AGENT::linearCast(bodyB, bodyA, flippedInput, flipped, &flippedStart);
        } else {
            AGENT::linearCast(bodyB, bodyA, flippedInput, flipped, 0);
        }
    }
    virtual hkBool flipsCast() { return true; }

    static hkCollisionAgent* create(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                                    const hkCollisionInput& input, hkContactManager* manager)
    {
        return new hkFlippedCastAgent(bodyA, bodyB, input, manager);
    }
};

#endif // CAMPAIGN_LIB_HAVOK_FLIPPED_AGENT_H
