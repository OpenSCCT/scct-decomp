// limited_hinge_joint.cpp -- a hinge that turns only so far
//
// The names of the functions are invented where the class table of the library does not give them.
#include "limited_hinge_joint.h"
#include "joint_checks.h"

// Takes the values of a construction record over.
void hkLimitedHingeConstraint::setFromCinfo(const Cinfo& cinfo)
{
    m_minAngle = cinfo.m_minAngle;
    m_maxAngle = cinfo.m_maxAngle;
    m_maxFrictionTorque = cinfo.m_maxFrictionTorque;
    m_pivotInA = cinfo.m_pivotInA;
    m_axleInA = cinfo.m_axleInA;
    m_perpToAxleInA1 = cinfo.m_perpToAxleInA1;
    m_perpToAxleInA2 = cinfo.m_perpToAxleInA2;
    m_pivotInB = cinfo.m_pivotInB;
    m_axleInB = cinfo.m_axleInB;
    m_perpToFreeAxisInB = cinfo.m_perpToFreeAxisInB;
    m_previousAngle = 0.0f;
    needsCallback();
}

// Fills a construction record.
void hkLimitedHingeConstraint::getCinfo(Cinfo& cinfo) const
{
    hkConstraint::getCinfo(cinfo);
    cinfo.m_pivotInA = m_pivotInA;
    cinfo.m_pivotInB = m_pivotInB;
    cinfo.m_axleInA = m_axleInA;
    cinfo.m_axleInB = m_axleInB;
    cinfo.m_perpToAxleInA1 = m_perpToAxleInA1;
    cinfo.m_perpToAxleInA2 = m_perpToAxleInA2;
    cinfo.m_perpToFreeAxisInB = m_perpToFreeAxisInB;
    cinfo.m_minAngle = m_minAngle;
    cinfo.m_maxAngle = m_maxAngle;
    cinfo.m_maxFrictionTorque = m_maxFrictionTorque;
}

// The room that the solver needs.
void hkLimitedHingeConstraint::getInfo(hkConstraintInfo& info) const
{
    info.m_maxSizeOfJacobians = 0;
    info.m_sizeOfSchemas = 0x44;
    info.m_sizeOfJacobians = 0x110;
    info.m_numSolverResults = 7;
}

// Constructor from a construction record.
hkLimitedHingeConstraint::hkLimitedHingeConstraint(const Cinfo& cinfo) : hkRigidConstraint(cinfo)
{
    setFromCinfo(cinfo);
}

// Whether the axes have length 1 and stand at right angles, and the limits make sense.
hkBool hkLimitedHingeConstraint::needsCallback() const
{
    bool valid = hkMath::fabs(hkMath::fabs(m_perpToAxleInA1.dot3(m_perpToAxleInA2))) < AXIS_TOLERANCE
        && hkMath::fabs(hkMath::fabs(m_axleInB.dot3(m_perpToFreeAxisInB))) < AXIS_TOLERANCE
        && isNear(getLengthSquared(m_perpToAxleInA1), 1.0f, AXIS_TOLERANCE)
        && isNear(getLengthSquared(m_perpToAxleInA2), 1.0f, AXIS_TOLERANCE)
        && isNear(getLengthSquared(m_axleInB), 1.0f, AXIS_TOLERANCE)
        && isNear(getLengthSquared(m_axleInA), 1.0f, AXIS_TOLERANCE);
    if (!valid) {
        return false;
    }
    hkReal range;
    if (m_minAngle <= 0.0f && m_maxAngle <= 0.0f) {
        range = hkMath::fabs(m_minAngle) + m_maxAngle;
    } else {
        range = m_maxAngle - m_minAngle;
    }
    if (range > 2.0f * 3.14159265f) {
        return false;
    }
    return true;
}

// Takes the values of a construction record over, those of the base class first.
void hkLimitedHingeConstraint::updateFromCinfo(const Cinfo& cinfo)
{
    hkConstraint::updateFromCinfo(cinfo);
    setFromCinfo(cinfo);
}
