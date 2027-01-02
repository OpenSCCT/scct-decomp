// path_joint.cpp -- holds a point of a body on a path of another
//
// The names of the functions are invented where the class table of the library does not give them.
#include "../rigid_body.h"
#include "path_joint.h"

template class hkByteEnum<hkPointToPathConstraint::OrientationConstraintType>;

// Lets the path go.
hkPointToPathConstraint::~hkPointToPathConstraint()
{
    m_path->removeReference();
}

// Takes the values of a construction record over and looks for the place of the path next to body B's pivot.
void hkPointToPathConstraint::setFromCinfo(const Cinfo& cinfo)
{
    m_transform_OS_KS[0] = cinfo.m_transform_OS_KS[0];
    m_transform_OS_KS[1] = cinfo.m_transform_OS_KS[1];
    m_path = cinfo.m_path;
    m_path->addReference();
    m_angularConstrainedDOF = cinfo.m_angularConstrainedDOF;
    m_maxFrictionForce = cinfo.m_maxFrictionForce;
    hkMotion* motionA = ((hkRigidBody*)cinfo.m_bodyA)->m_motion;
    const hkTransform& transformB = ((hkRigidBody*)cinfo.m_bodyB)->getTransform();
    hkTransform pathToWorld;
    pathToWorld.setMul(transformB, m_transform_OS_KS[1]);
    hkVector4 translation;
    translation.setRotated(transformB.m_rotation, m_transform_OS_KS[1].m_translation);
    translation.add(transformB.m_translation);
    pathToWorld.m_translation = translation;
    hkVector4 pivot;
    pivot.setTransformedPoint(motionA->m_state.m_transform, m_transform_OS_KS[0].m_translation);
    pivot.setInverseTransformed(pathToWorld, pivot);
    m_parameter = m_path->getNearestPoint(0.0f, pivot, pivot);
    m_tangentInA = m_transform_OS_KS[0].m_rotation.m_column0;
    m_normalInA = m_transform_OS_KS[0].m_rotation.m_column2;
}

// Fills a construction record.
void hkPointToPathConstraint::getCinfo(Cinfo& cinfo) const
{
    hkConstraint::getCinfo(cinfo);
    cinfo.m_transform_OS_KS[0] = m_transform_OS_KS[0];
    cinfo.m_transform_OS_KS[1] = m_transform_OS_KS[1];
    cinfo.m_path = m_path;
    cinfo.m_angularConstrainedDOF = m_angularConstrainedDOF;
    cinfo.m_maxFrictionForce = m_maxFrictionForce;
}

// The room that the solver needs.
void hkPointToPathConstraint::getInfo(hkConstraintInfo& info) const
{
    info.m_maxSizeOfJacobians = 0;
    info.m_sizeOfSchemas = 0x40;
    info.m_sizeOfJacobians = 0x120;
    info.m_numSolverResults = 7;
}

// Constructor from a construction record.
hkPointToPathConstraint::hkPointToPathConstraint(const Cinfo& cinfo) : hkRigidConstraint(cinfo)
{
    setFromCinfo(cinfo);
}

// Takes the values of a construction record over, those of the base class first.
void hkPointToPathConstraint::updateFromCinfo(const Cinfo& cinfo)
{
    hkConstraint::updateFromCinfo(cinfo);
    setFromCinfo(cinfo);
}
