// point_collectors.h -- collectors that keep one answer
//
// The names of the classes and their members are invented.
#ifndef CAMPAIGN_LIB_HAVOK_POINT_COLLECTORS_H
#define CAMPAIGN_LIB_HAVOK_POINT_COLLECTORS_H

#include "collision.h"

// Notes only that there is a penetration.
class hkFlagPenetrationCollector : public hkPenetrationCollector {
public:
    hkFlagPenetrationCollector() { m_earlyOut = false; }

    virtual void addPair(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB); // 0x54d040
};

// Keeps the closest point.
class hkClosestPointCollector : public hkPointCollector {
public:
    hkClosestPointCollector() { reset(); }

    void reset()
    {
        m_hasHit = false;
        m_contact.m_position.w = FLT_MAX;
        m_earlyOutDistance = FLT_MAX;
    }

    virtual void addPoint(const hkBodyContactPoint& point); // 0x54d050

    hkBool m_hasHit;
    hkContactPoint m_contact;
};

#endif // CAMPAIGN_LIB_HAVOK_POINT_COLLECTORS_H
