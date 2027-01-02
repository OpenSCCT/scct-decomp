// hinge_joint.cpp -- lets a body turn around an axis of another
//
// The names of the functions are invented where the class table of the library does not give them.
#include "hinge_joint.h"
#include "joint_checks.h"

// Takes the values of a construction record over.
void hkHingeConstraint::setFromCinfo(const Cinfo& cinfo)
{
    m_pivotInA = cinfo.m_pivotInA;
    m_perpToAxleInA1 = cinfo.m_perpToAxleInA1;
    m_perpToAxleInA2 = cinfo.m_perpToAxleInA2;
    m_pivotInB = cinfo.m_pivotInB;
    m_axleInB = cinfo.m_axleInB;
    needsCallback();
}

// Fills a construction record.
void hkHingeConstraint::getCinfo(Cinfo& cinfo) const
{
    hkConstraint::getCinfo(cinfo);
    cinfo.m_pivotInA = m_pivotInA;
    cinfo.m_pivotInB = m_pivotInB;
    cinfo.m_perpToAxleInA1 = m_perpToAxleInA1;
    cinfo.m_perpToAxleInA2 = m_perpToAxleInA2;
    cinfo.m_axleInB = m_axleInB;
}

// The room that the solver needs.
void hkHingeConstraint::getInfo(hkConstraintInfo& info) const
{
    info.m_maxSizeOfJacobians = 0;
    info.m_sizeOfSchemas = 0x2c;
    info.m_sizeOfJacobians = 0xd0;
    info.m_numSolverResults = 5;
}

// Whether the axes have length 1 and stand at right angles, and the limits make sense.
hkBool hkHingeConstraint::needsCallback() const
{
    if (!isNear(hkMath::fabs(m_perpToAxleInA1.dot3(m_perpToAxleInA2)), 0.0f, AXIS_TOLERANCE)) {
        return false;
    }
    if (!isNear(m_perpToAxleInA1.lengthSquared3(), 1.0f, AXIS_TOLERANCE)) {
        return false;
    }
    if (!isNear(m_perpToAxleInA2.lengthSquared3(), 1.0f, AXIS_TOLERANCE)) {
        return false;
    }
    if (!isNear(m_axleInB.lengthSquared3(), 1.0f, AXIS_TOLERANCE)) {
        return false;
    }
    return true;
}

// Constructor from a construction record.
hkHingeConstraint::hkHingeConstraint(const Cinfo& cinfo) : hkRigidConstraint(cinfo)
{
    setFromCinfo(cinfo);
}

// Takes the values of a construction record over, those of the base class first.
void hkHingeConstraint::updateFromCinfo(const Cinfo& cinfo)
{
    hkConstraint::updateFromCinfo(cinfo);
    setFromCinfo(cinfo);
}
