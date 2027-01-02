// ball_and_socket_joint.cpp -- holds a point of one body at a point of another
//
// The names of the functions are invented where the class table of the library does not give them.
#include "ball_and_socket_joint.h"
#include "../rigid_body.h"

// Takes the points of a construction record over.
void hkBallAndSocketConstraint::setFromCinfo(const Cinfo& cinfo)
{
    m_pivotInA = cinfo.m_pivotInA;
    m_pivotInB = cinfo.m_pivotInB;
}

// Fills a construction record.
void hkBallAndSocketConstraint::getCinfo(Cinfo& cinfo) const
{
    hkConstraint::getCinfo(cinfo);
    cinfo.m_pivotInA = m_pivotInA;
    cinfo.m_pivotInB = m_pivotInB;
}

// The room that the solver needs: three rows.
void hkBallAndSocketConstraint::getInfo(hkConstraintInfo& info) const
{
    info.m_maxSizeOfJacobians = 0;
    info.m_sizeOfSchemas = 0x24;
    info.m_sizeOfJacobians = 0x90;
    info.m_numSolverResults = 3;
}

// Three rows keep the two points together.
void hkBallAndSocketConstraint::buildRows(const hkConstraintInput& input, hkConstraintOutput& output)
{
    hkBeginConstraint(input, output, m_results, sizeof(hkConstraintResult));
    hkRigidBody* bodyA = (hkRigidBody*)m_bodyA;
    hkRigidBody* bodyB = (hkRigidBody*)m_bodyB;
    hkAddBallAndSocket(bodyA->getTransform(), bodyB->getTransform(), m_pivotInA, m_pivotInB, input, output);
}

// Constructor from a construction record.
hkBallAndSocketConstraint::hkBallAndSocketConstraint(const Cinfo& cinfo) : hkRigidConstraint(cinfo)
{
    setFromCinfo(cinfo);
}

// Takes the values of a construction record over, those of the base class first.
void hkBallAndSocketConstraint::updateFromCinfo(const Cinfo& cinfo)
{
    hkConstraint::updateFromCinfo(cinfo);
    setFromCinfo(cinfo);
}
