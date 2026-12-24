// point_collectors.cpp -- collectors that keep one answer
//
// The names of the classes and their members are invented.
#include "point_collectors.h"

// Notes the penetration.
void hkFlagPenetrationCollector::addPair(const hkCollisionBody&, const hkCollisionBody&)
{
    m_earlyOut = true;
}

// Keeps the point if it is closer than the one kept before.
void hkClosestPointCollector::addPoint(const hkBodyContactPoint& point)
{
    if (!m_hasHit || point.m_contact.m_position.w < m_contact.m_position.w) {
        m_hasHit = true;
        m_contact = point.m_contact;
        m_earlyOutDistance = point.m_contact.m_position.w;
    }
}
