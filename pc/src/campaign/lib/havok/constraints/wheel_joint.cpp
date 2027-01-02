// wheel_joint.cpp -- a wheel that turns, is steered and moves on a spring
//
// The names of the functions are invented where the class table of the library does not give them.
#include "wheel_joint.h"
#include "joint_checks.h"

// Takes the values of a construction record over.
void hkWheelConstraint::setFromCinfo(const Cinfo& cinfo)
{
    m_suspensionMinLimit = cinfo.m_suspensionMinLimit;
    m_suspensionMaxLimit = cinfo.m_suspensionMaxLimit;
    m_suspensionStrength = cinfo.m_suspensionStrength;
    m_suspensionDamping = cinfo.m_suspensionDamping;
    m_pivotInA = cinfo.m_pivotInA;
    m_pivotInB = cinfo.m_pivotInB;
    m_steeringAxisInB = cinfo.m_steeringAxisInB;
    m_perpToSteeringAxisInB = cinfo.m_perpToSteeringAxisInB;
    m_axleInA = cinfo.m_axleInA;
    m_referenceAxleInB = cinfo.m_referenceAxleInB;
    m_suspensionAxisInB = cinfo.m_suspensionAxisInB;
    m_perpToSuspensionAxisInB = cinfo.m_perpToSuspensionAxisInB;
    needsCallback();
}

// Fills a construction record.
void hkWheelConstraint::getCinfo(Cinfo& cinfo) const
{
    hkConstraint::getCinfo(cinfo);
    cinfo.m_suspensionMinLimit = m_suspensionMinLimit;
    cinfo.m_suspensionMaxLimit = m_suspensionMaxLimit;
    cinfo.m_suspensionStrength = m_suspensionStrength;
    cinfo.m_suspensionDamping = m_suspensionDamping;
    cinfo.m_pivotInA = m_pivotInA;
    cinfo.m_pivotInB = m_pivotInB;
    cinfo.m_steeringAxisInB = m_steeringAxisInB;
    cinfo.m_perpToSteeringAxisInB = m_perpToSteeringAxisInB;
    cinfo.m_axleInA = m_axleInA;
    cinfo.m_referenceAxleInB = m_referenceAxleInB;
    cinfo.m_suspensionAxisInB = m_suspensionAxisInB;
    cinfo.m_perpToSuspensionAxisInB = m_perpToSuspensionAxisInB;
}

// The room that the solver needs.
void hkWheelConstraint::getInfo(hkConstraintInfo& info) const
{
    info.m_maxSizeOfJacobians = 0;
    info.m_sizeOfSchemas = 0x48;
    info.m_sizeOfJacobians = 0x100;
    info.m_numSolverResults = 8;
}

// Whether the axes have length 1 and stand at right angles, and the limits make sense.
hkBool hkWheelConstraint::needsCallback() const
{
    if (!isNear(hkMath::fabs(m_suspensionAxisInB.dot3(m_perpToSuspensionAxisInB)), 0.0f, AXIS_TOLERANCE)) {
        return false;
    }
    if (!isNear(hkMath::fabs(m_steeringAxisInB.dot3(m_perpToSteeringAxisInB)), 0.0f, AXIS_TOLERANCE)) {
        return false;
    }
    if (!isNear(getLengthSquared(m_perpToSuspensionAxisInB), 1.0f, AXIS_TOLERANCE)) {
        return false;
    }
    if (!isNear(getLengthSquared(m_steeringAxisInB), 1.0f, AXIS_TOLERANCE)) {
        return false;
    }
    if (!isNear(getLengthSquared(m_suspensionAxisInB), 1.0f, AXIS_TOLERANCE)) {
        return false;
    }
    if (!isNear(getLengthSquared(m_axleInA), 1.0f, AXIS_TOLERANCE)) {
        return false;
    }
    if (!isNear(getLengthSquared(m_referenceAxleInB), 1.0f, AXIS_TOLERANCE)) {
        return false;
    }
    if (m_suspensionMinLimit > m_suspensionMaxLimit) {
        return false;
    }
    return true;
}

// Constructor from a construction record.
hkWheelConstraint::hkWheelConstraint(const Cinfo& cinfo) : hkRigidConstraint(cinfo)
{
    setFromCinfo(cinfo);
}

// Takes the values of a construction record over, those of the base class first.
void hkWheelConstraint::updateFromCinfo(const Cinfo& cinfo)
{
    hkConstraint::updateFromCinfo(cinfo);
    setFromCinfo(cinfo);
}
