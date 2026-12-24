// flipped_agent.cpp -- the collectors that exchange the two bodies. The names are invented.
#include "flipped_agent.h"

// Gives a pair to the other collector.
void hkFlippedPenetrationCollector::addPair(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB)
{
    m_collector.addPair(bodyB, bodyA);
}

// Gives a point to the other collector.
void hkFlippedPointCollector::addPoint(const hkBodyContactPoint& point)
{
    hkBodyContactPoint flipped(*point.m_bodyB, *point.m_bodyA);
    flipped.m_contact.setFlipped(point.m_contact, point.m_contact.m_normal);
    m_collector.addPoint(flipped);
    m_earlyOutDistance = m_collector.m_earlyOutDistance;
}

// Gives a point of a cast to the other collector.
void hkFlippedCastCollector::addPoint(const hkBodyContactPoint& point)
{
    hkBodyContactPoint flipped(*point.m_bodyB, *point.m_bodyA);
    flipped.m_contact.setFlipped(point.m_contact, m_path);
    m_collector.addPoint(flipped);
    m_earlyOutDistance = m_collector.m_earlyOutDistance;
}
