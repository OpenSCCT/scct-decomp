// gsk_manifold.h -- the points in which two convex shapes touch
//
// The names of the classes and functions are invented.
#ifndef CAMPAIGN_LIB_HAVOK_GSK_MANIFOLD_H
#define CAMPAIGN_LIB_HAVOK_GSK_MANIFOLD_H

#include "collision.h"
#include "gsk_machine.h"

// One of the points, in the space of both shapes.
struct hkManifoldPoint {
    // The number of the contact lies in the last number of m_pointInB. The upper bits make a small number of it.
    unsigned short getContactId() const { return *reinterpret_cast<const unsigned short*>(&m_pointInB.w); }
    void setContactId(unsigned short id) { *reinterpret_cast<unsigned int*>(&m_pointInB.w) = id | 0x3f000000; }
    // Takes a new point.
    __forceinline void set(const hkGskContact& contact)
    {
        m_pointInA = contact.m_pointInA;
        m_pointInB = contact.m_pointInB;
        m_normal = contact.m_normal;
        m_pointInA.w = contact.m_weight;
        m_normal.w = contact.m_distance;
    }

    hkVector4 m_pointInA; // the last number is the weight
    hkVector4 m_pointInB;
    hkVector4 m_normal;   // the last number is the distance
};

// Forgets all points (0x540980).
void hkRemoveManifoldPoints(hkManifoldPoint* points, int& numPoints, hkContactManager* manager);
// Leaves four of five points and brings them into the order of the first four. Returns the number (0x5409c0).
int hkReduceManifold(hkManifoldPoint** points, const hkCollisionBody& bodyA, const hkCollisionBody& bodyB,
                     hkContactManager* manager);
// Adds a point or moves the one it replaces (0x541130).
void hkAddManifoldPoint(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB, const hkCollisionInput& input,
                        const hkGskContact& contact, hkContactManager* manager, hkManifoldPoint* points,
                        int& numPoints);
// Gives the points on and drops those that are farther than the distance allows (0x541400).
void hkProcessManifold(const hkCollisionBody& bodyA, const hkCollisionBody& bodyB, const hkCollisionInput& input,
                       hkReal distance, hkManifoldPoint* points, int& numPoints, hkProcessResult& result,
                       hkContactManager* manager);

#endif // CAMPAIGN_LIB_HAVOK_GSK_MANIFOLD_H
