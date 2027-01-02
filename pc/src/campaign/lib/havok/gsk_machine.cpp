// gsk_machine.cpp -- the nearest points of two convex shapes
//
// The names of the functions are invented.
#include "gsk_machine.h"

// Starts with the corner of each shape that lies farthest towards the other one.
void hkGskCache::init(const hkConvexShape* shapeA, const hkConvexShape* shapeB, const hkTransform& transform)
{
    hkVector4 firstA;
    shapeA->getFirstVertex(firstA);
    hkVector4 firstB;
    shapeB->getFirstVertex(firstB);
    hkVector4 firstBInA;
    firstBInA.setTransformedPoint(transform, firstB);
    hkVector4 direction;
    direction.setSub(firstBInA, firstA);
    hkVector4 vertexA;
    shapeA->getSupportingVertex(direction, vertexA);
    m_vertexIds[0] = vertexA.getInt16W();
    direction.setSub(firstBInA, vertexA);
    hkVector4 directionInB;
    directionInB.setInverseRotated(transform.m_rotation, direction);
    directionInB.setNeg4(directionInB);
    hkVector4 vertexB;
    shapeB->getSupportingVertex(directionInB, vertexB);
    m_vertexIds[1] = vertexB.getInt16W();
    m_vertexIds[2] = 0xffff;
    m_vertexIds[3] = 0xffff;
    m_numPointsA = 1;
    m_numPointsB = 1;
    m_numVerticesA = shapeA->getNumVertices();
    m_numVerticesB = shapeB->getNumVertices();
}

// The nearest points in the space of the first shape. One of them is the only corner of its shape, if there is one.
void hkGskMachine::getContact(hkGskCache& cache, const hkVector4& axis, hkGskContact& contact)
{
    contact.m_distance = axis.w;
    contact.m_normalInA.setNeg4(axis);
    if (m_numPointsA == 1) {
        contact.m_pointInA = m_pointsA[0];
        contact.m_weight = 1.0f;
    } else if (m_numPointsB == 1) {
        hkReal distance = axis.w;
        contact.m_pointInA = m_pointsB[0];
        contact.m_pointInA.addMul(distance, contact.m_normalInA);
        contact.m_weight = 0.0f;
    } else {
        contact.m_pointInA = m_nearest;
        contact.m_weight = 0.5f;
    }
}
