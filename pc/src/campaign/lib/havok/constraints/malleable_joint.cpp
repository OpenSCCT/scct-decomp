// malleable_joint.cpp -- a constraint that lets another one give a little
//
// The names of the functions are invented where the class table of the library does not give them.
#include "wrapping_joints.h"

// Takes the strength from a construction record.
void hkMalleableConstraint::setFromCinfo(const Cinfo& cinfo)
{
    m_tau = cinfo.m_tau;
    m_damping = cinfo.m_damping;
}

// Fills a construction record.
void hkMalleableConstraint::getCinfo(Cinfo& cinfo) const
{
    hkConstraint::getCinfo(cinfo);
    cinfo.m_constraint = m_constraint;
    cinfo.m_tau = m_tau;
    cinfo.m_damping = m_damping;
}

// Takes the values of a construction record over, those of the base class first.
void hkMalleableConstraint::updateFromCinfo(const Cinfo& cinfo)
{
    hkConstraint::updateFromCinfo(cinfo);
    setFromCinfo(cinfo);
}

// Destructor: lets the other constraint go.
hkMalleableConstraint::~hkMalleableConstraint()
{
    m_constraint->removeReference();
}

// The results of the other constraint.
hkConstraintResult* hkMalleableConstraint::getResults()
{
    return m_constraint->getResults();
}

// How many results the other constraint has.
int hkMalleableConstraint::getNumResults() const
{
    return m_constraint->getNumResults();
}

// Asks the other constraint.
hkBool hkMalleableConstraint::needsCallback() const
{
    return m_constraint->needsCallback();
}

// The room of the other constraint and that of the two schemas around it.
void hkMalleableConstraint::getInfo(hkConstraintInfo& info) const
{
    m_constraint->getInfo(info);
    info.m_sizeOfSchemas += 0x40;
    info.m_numSolverResults += 2;
}

// Constructor: takes the other constraint with the usual strength.
hkMalleableConstraint::hkMalleableConstraint(hkConstraint* constraint)
{
    Cinfo unused;
    m_constraint = constraint;
    m_constraint->addReference();
    setBodyA(m_constraint->getBodyA());
    setBodyB(m_constraint->getBodyB());
    Cinfo cinfo;
    setFromCinfo(cinfo);
}

// Constructor from a construction record.
hkMalleableConstraint::hkMalleableConstraint(const Cinfo& cinfo)
{
    m_constraint = cinfo.m_constraint;
    m_constraint->addReference();
    setBodyA(m_constraint->getBodyA());
    setBodyB(m_constraint->getBodyB());
    m_userData = cinfo.m_userData;
    setFromCinfo(cinfo);
}
