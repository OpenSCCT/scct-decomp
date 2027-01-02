// hinge_rows.cpp -- the rows of a hinge for the solver
//
// The names of the functions are invented.
#include "../rigid_body.h"
#include "hinge_joint.h"
#include "rotate_vectors.h"

// hkHingeConstraint::buildRows: two angular rows keep the axles together and three linear ones the pivots.
void hkHingeConstraint::buildRows(const hkConstraintInput& input, hkConstraintOutput& output)
{
    hkBeginConstraint(input, output, m_results, sizeof(hkConstraintResult));
    hkRigidBody* bodyA = (hkRigidBody*)m_bodyA;
    hkRigidBody* bodyB = (hkRigidBody*)m_bodyB;
    hkVector4 axesA[3];
    hkRotateColumnsInline(bodyA->getTransform().m_rotation, &m_pivotInA, 3, axesA);
    hkVector4& pivotA = axesA[0];
    pivotA.add(bodyA->getTransform().m_translation);
    hkVector4 axesB[2];
    const hkVector4* inB = &m_pivotInB;
    hkRotateVectorsInline(bodyB->getTransform().m_rotation, inB, 2, axesB);
    axesB[0].add(bodyB->getTransform().m_translation);
    hkAngularInfo angular;
    angular.m_axis = axesA[1];
    angular.m_perpendicularA = axesA[2];
    angular.m_axisB = axesB[1];
    hkAddAngular(angular, input, output);
    angular.m_axis = axesA[2];
    angular.m_perpendicularA = axesA[1];
    angular.m_axisB.setNeg(axesB[1]);
    hkAddAngular(angular, input, output);
    hkAddBallAndSocket(axesA[0], axesB[0], input, output);
}
