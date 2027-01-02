// prismatic_joint.cpp -- lets a body slide along an axis of another
//
// The names of the functions are invented where the class table of the library does not give them.
#include "prismatic_joint.h"
#include "joint_checks.h"

// Takes the values of a construction record over.
void hkPrismaticConstraint::setFromCinfo(const Cinfo& cinfo)
{
    m_pivotInA = cinfo.m_pivotInA;
    m_pivotInB = cinfo.m_pivotInB;
    m_shaftInA = cinfo.m_shaftInA;
    m_shaftInB = cinfo.m_shaftInB;
    m_minLimit = cinfo.m_minLimit;
    m_maxLimit = cinfo.m_maxLimit;
    m_perpToShaftInB = cinfo.m_perpToShaftInB;
    m_BtoAoffsetRotation = cinfo.m_BtoAoffsetRotation;
    m_maxFrictionForce = cinfo.m_maxFrictionForce;
    needsCallback();
}

// Fills a construction record.
void hkPrismaticConstraint::getCinfo(Cinfo& cinfo) const
{
    hkConstraint::getCinfo(cinfo);
    cinfo.m_pivotInA = m_pivotInA;
    cinfo.m_pivotInB = m_pivotInB;
    cinfo.m_shaftInA = m_shaftInA;
    cinfo.m_shaftInB = m_shaftInB;
    cinfo.m_minLimit = m_minLimit;
    cinfo.m_maxLimit = m_maxLimit;
    cinfo.m_perpToShaftInB = m_perpToShaftInB;
    cinfo.m_BtoAoffsetRotation = m_BtoAoffsetRotation;
    cinfo.m_maxFrictionForce = m_maxFrictionForce;
}

// The room that the solver needs.
void hkPrismaticConstraint::getInfo(hkConstraintInfo& info) const
{
    info.m_maxSizeOfJacobians = 0;
    info.m_sizeOfSchemas = 0x40;
    info.m_sizeOfJacobians = 0x120;
    info.m_numSolverResults = 7;
}

// Whether the axes have length 1 and stand at right angles, and the limits make sense.
hkBool hkPrismaticConstraint::needsCallback() const
{
    if (!isNear(hkMath::fabs(m_shaftInB.dot3(m_perpToShaftInB)), 0.0f, AXIS_TOLERANCE)) {
        return false;
    }
    if (!isNear(m_perpToShaftInB.lengthSquared3(), 1.0f, AXIS_TOLERANCE)) {
        return false;
    }
    if (!isNear(m_shaftInB.lengthSquared3(), 1.0f, AXIS_TOLERANCE)) {
        return false;
    }
    if (m_minLimit > m_maxLimit) {
        return false;
    }
    return true;
}

// Constructor from a construction record.
hkPrismaticConstraint::hkPrismaticConstraint(const Cinfo& cinfo) : hkRigidConstraint(cinfo)
{
    setFromCinfo(cinfo);
}

// Takes the values of a construction record over, those of the base class first.
void hkPrismaticConstraint::updateFromCinfo(const Cinfo& cinfo)
{
    hkConstraint::updateFromCinfo(cinfo);
    setFromCinfo(cinfo);
}
