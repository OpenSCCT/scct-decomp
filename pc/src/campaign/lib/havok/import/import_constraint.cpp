// import_constraint.cpp -- the base of the constraints in a Havok 1 .hke file
//
// The names of the functions are invented.
#include "import_constraints.h"

// Constructor.
hkImportConstraint::hkImportConstraint(hkImportConstraintSolver* solver)
{
    m_solver = solver;
    m_isBreakable = false;
    m_breakableConstraint = 0;
}

// Destructor.
hkImportConstraint::~hkImportConstraint()
{
    if (m_breakableConstraint) {
        m_breakableConstraint->removeReference();
    }
    m_breakableConstraint = 0;
}

// Whether the constraint gives way to a strong force.
hkBool hkImportConstraint::isBreakable() const
{
    if (m_breakableConstraint) {
        return m_isBreakable;
    }
    return false;
}

// Sets the object that breaks the constraint.
void hkImportConstraint::setBreakableConstraint(hkBreakableConstraint* constraint)
{
    if (m_breakableConstraint) {
        m_breakableConstraint->removeReference();
    }
    m_breakableConstraint = constraint;
    m_isBreakable = constraint != 0;
}
