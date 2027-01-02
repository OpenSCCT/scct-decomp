// gsk_machine.h -- the nearest points of two convex shapes
//
// "TtGsk" is a timer text in retail. The names of the classes and their members are invented.
#ifndef CAMPAIGN_LIB_HAVOK_GSK_MACHINE_H
#define CAMPAIGN_LIB_HAVOK_GSK_MACHINE_H

#include "hk_math.h"
#include "shapes.h"

// The corners of two shapes that were nearest to each other, where the next search starts.
class hkGskCache {
public:
    // Takes corners to begin with. The transform leads from the second shape to the first.
    void init(const hkConvexShape* shapeA, const hkConvexShape* shapeB, const hkTransform& transform); // 0x546990
    void init(const hkConvexShape* shapeA, const hkTriangleShape* shapeB, const hkTransform& transform); // 0x546ad0

    // The numbers of the corners, first those of the first shape. 0xffff for none.
    unsigned short m_vertexIds[4];
    unsigned char m_numPointsA;
    unsigned char m_numPointsB;
    unsigned char m_numVerticesA;
    unsigned char m_numVerticesB;
};

// The nearest points of two shapes.
class hkGskContact {
public:
    hkVector4 m_normalInA;
    hkVector4 m_pointInA;
    hkReal m_distance;
    // Where the contact lies between the two surfaces: 1 on the first one, 0 on the second one.
    hkReal m_weight;
    hkVector4 m_pointInB;
    hkVector4 m_normal; // in the world
};

// Searches for the nearest points of two convex shapes.
class hkGskMachine {
public:
    hkGskMachine() : m_onlySeparation(false) {}

    // Finds a direction that parts the shapes, with the distance along it. Returns 0 when there is one.
    int findSeparatingAxis(const hkConvexShape* shapeA, const hkConvexShape* shapeB, const hkTransform& transform,
                           hkGskCache& cache, hkVector4& axis); // 0x54a700
    // The nearest points after a search, in the space of the first shape.
    void getContact(hkGskCache& cache, const hkVector4& axis, hkGskContact& contact); // 0x5472b0

    int m_numPointsA;
    int m_numPointsB;
    int unk_08;
    // Whether the search stops at the first direction.
    hkBool m_onlySeparation;
    hkVector4 unk_10;
    hkVector4 m_pointsA[8];
    hkVector4 m_pointsB[8];
    hkVector4 unk_120;
    hkVector4 m_nearest;
    hkVector4 unk_140[3];
};

#endif // CAMPAIGN_LIB_HAVOK_GSK_MACHINE_H
