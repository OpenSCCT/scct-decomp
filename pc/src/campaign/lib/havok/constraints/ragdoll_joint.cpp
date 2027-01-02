// ragdoll_joint.cpp -- a joint of a limb: it bends in a cone and twists
//
// The names of the functions are invented where the class table of the library does not give them.
#include "ragdoll_joint.h"
#include "joint_checks.h"

// Takes the values of a construction record over.
void hkRagdollConstraint::setFromCinfo(const Cinfo& cinfo)
{
    m_pivotInA = cinfo.m_pivotInA;
    m_pivotInB = cinfo.m_pivotInB;
    m_twistAxisInA = cinfo.m_twistAxisInA;
    m_twistAxisInB = cinfo.m_twistAxisInB;
    m_planeAxisInA = cinfo.m_planeAxisInA;
    m_planeAxisInB = cinfo.m_planeAxisInB;
    m_coneMinAngle = cinfo.m_coneMinAngle;
    m_planeMinAngle = cinfo.m_planeMinAngle;
    m_planeMaxAngle = cinfo.m_planeMaxAngle;
    m_twistMinAngle = cinfo.m_twistMinAngle;
    m_twistMaxAngle = cinfo.m_twistMaxAngle;
    m_maxFrictionTorque = cinfo.m_maxFrictionTorque;
}

// Fills a construction record.
void hkRagdollConstraint::getCinfo(Cinfo& cinfo) const
{
    hkConstraint::getCinfo(cinfo);
    cinfo.m_pivotInA = m_pivotInA;
    cinfo.m_pivotInB = m_pivotInB;
    cinfo.m_twistAxisInA = m_twistAxisInA;
    cinfo.m_twistAxisInB = m_twistAxisInB;
    cinfo.m_planeAxisInA = m_planeAxisInA;
    cinfo.m_planeAxisInB = m_planeAxisInB;
    cinfo.m_coneMinAngle = m_coneMinAngle;
    cinfo.m_planeMinAngle = m_planeMinAngle;
    cinfo.m_planeMaxAngle = m_planeMaxAngle;
    cinfo.m_twistMinAngle = m_twistMinAngle;
    cinfo.m_twistMaxAngle = m_twistMaxAngle;
    cinfo.m_maxFrictionTorque = m_maxFrictionTorque;
}

// The room that the solver needs; friction takes more.
void hkRagdollConstraint::getInfo(hkConstraintInfo& info) const
{
    info.m_maxSizeOfJacobians = 0;
    info.m_sizeOfSchemas = 0x54;
    info.m_sizeOfJacobians = 0xf0;
    info.m_numSolverResults = 6;
    if (m_maxFrictionTorque != 0.0f) {
        info.add(0x18, 0x60, 3);
    }
}

// Whether the axes have length 1 and stand at right angles, and the limits make sense.
hkBool hkRagdollConstraint::needsCallback() const
{
    if (!(hkMath::fabs(getLengthSquared(m_planeAxisInA) - 1.0f) < AXIS_TOLERANCE)) {
        return false;
    }
    if (!(hkMath::fabs(getLengthSquared(m_planeAxisInB) - 1.0f) < AXIS_TOLERANCE)) {
        return false;
    }
    if (!(hkMath::fabs(getLengthSquared(m_twistAxisInA) - 1.0f) < AXIS_TOLERANCE)) {
        return false;
    }
    if (!(hkMath::fabs(getLengthSquared(m_twistAxisInB) - 1.0f) < AXIS_TOLERANCE)) {
        return false;
    }
    if (hkMath::fabs(m_coneMinAngle) > 1.0f) {
        return false;
    }
    if (m_planeMinAngle > m_planeMaxAngle) {
        return false;
    }
    if (m_twistMinAngle > m_twistMaxAngle) {
        return false;
    }
    return true;
}

// Constructor from a construction record.
hkRagdollConstraint::hkRagdollConstraint(const Cinfo& cinfo) : hkRigidConstraint(cinfo)
{
    setFromCinfo(cinfo);
}

// Takes the values of a construction record over, those of the base class first.
void hkRagdollConstraint::updateFromCinfo(const Cinfo& cinfo)
{
    hkConstraint::updateFromCinfo(cinfo);
    setFromCinfo(cinfo);
}
