// joint_spaces.cpp -- how the joints take their points and axes as they lie in the two bodies
//
// The library defines these functions in its headers; the actors of the game are the first that
// call them. setInBodySpace is the name that lib/havok/constraints gives them.
#include "joint_views.h"

#include "../lib/havok/rigid_body.h"

// hkLimitedHingeConstraint::Cinfo::setInBodySpace: the pivot, the axle and a direction at a right
// angle to the axle, in each of the two bodies.
void hkLimitedHingeConstraint::Cinfo::setInBodySpace(hkRigidBody *bodyA, hkRigidBody *bodyB,
    const hkVector4 &pivotA, const hkVector4 &pivotB, const hkVector4 &axleA,
    const hkVector4 &axleB, const hkVector4 &perpToAxleA, const hkVector4 &perpToAxleB)
{
    m_bodyA = bodyA;
    m_bodyB = bodyB;
    m_pivotInA = pivotA;
    m_pivotInB = pivotB;
    m_axleInA = axleA;
    m_axleInB = axleB;
    m_axleInA.normalize3();
    m_axleInB.normalize3();
    m_perpToAxleInA2 = perpToAxleA;
    m_perpToAxleInA2.normalize3();
    m_perpToFreeAxisInB = perpToAxleB;
    m_perpToFreeAxisInB.normalize3();
    m_perpToAxleInA1.setCross(m_perpToAxleInA2, m_axleInA);
}

// hkStiffSpringConstraint::Cinfo::setInBodySpace: a point in each body; the length is what lies
// between them now.
void hkStiffSpringConstraint::Cinfo::setInBodySpace(
    hkRigidBody *bodyA, hkRigidBody *bodyB, const hkVector4 &pivotA, const hkVector4 &pivotB)
{
    m_bodyA = bodyA;
    m_bodyB = bodyB;
    m_pivotInA = pivotA;
    m_pivotInB = pivotB;
    hkVector4 worldA, worldB;
    worldA.setTransformedPoint(bodyA->getTransform(), pivotA);
    worldB.setTransformedPoint(bodyB->getTransform(), pivotB);
    hkVector4 between;
    between.setSub(worldA, worldB);
    m_springLength = between.length3();
}
