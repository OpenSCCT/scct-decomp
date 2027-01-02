// stiff_spring_joint.cpp -- holds two points of two bodies at a distance
//
// The names of the functions are invented where the class table of the library does not give them.
#include "stiff_spring_joint.h"
#include "joint_checks.h"

// Whether there is a length.
hkBool hkStiffSpringConstraint::needsCallback() const
{
    if (m_springLength <= 0.0f) {
        return false;
    }
    return true;
}

// Takes the values of a construction record over.
void hkStiffSpringConstraint::setFromCinfo(const Cinfo& cinfo)
{
    m_pivotInA = cinfo.m_pivotInA;
    m_pivotInB = cinfo.m_pivotInB;
    m_springLength = cinfo.m_springLength;
}

// Fills a construction record.
void hkStiffSpringConstraint::getCinfo(Cinfo& cinfo) const
{
    hkConstraint::getCinfo(cinfo);
    cinfo.m_pivotInA = m_pivotInA;
    cinfo.m_pivotInB = m_pivotInB;
    cinfo.m_springLength = m_springLength;
}

// The room that the solver needs.
void hkStiffSpringConstraint::getInfo(hkConstraintInfo& info) const
{
    info.m_maxSizeOfJacobians = 0;
    info.m_sizeOfSchemas = 0x1c;
    info.m_sizeOfJacobians = 0x30;
    info.m_numSolverResults = 1;
}

// Constructor from a construction record.
hkStiffSpringConstraint::hkStiffSpringConstraint(const Cinfo& cinfo) : hkRigidConstraint(cinfo)
{
    setFromCinfo(cinfo);
}

// Takes the values of a construction record over, those of the base class first.
void hkStiffSpringConstraint::updateFromCinfo(const Cinfo& cinfo)
{
    hkConstraint::updateFromCinfo(cinfo);
    setFromCinfo(cinfo);
}
