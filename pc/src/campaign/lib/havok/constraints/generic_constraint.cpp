// generic_constraint.cpp -- a constraint that is put together from a list of commands
//
// The names of the functions are invented, apart from those of the class table.
#include "../cinfo_functions.h"
#include "generic_constraint.h"
#include "constraint_rows.h"

// Copies the constraint into a construction record.
void hkGenericConstraint::getCinfo(Cinfo& cinfo) const
{
    hkConstraint::getCinfo(cinfo);
    m_scheme.getCinfo(cinfo);
}

// Takes the values of a construction record.
void hkGenericConstraint::updateFromCinfo(const Cinfo& cinfo)
{
    hkConstraint::updateFromCinfo(cinfo);
    m_scheme.updateFromCinfo(cinfo);
}

// The commands, for those who write them.
hkGenericConstraintScheme* hkGenericConstraint::getScheme()
{
    return &m_scheme;
}

// Whether the solver has to ask the constraint in every step.
hkBool hkGenericConstraint::needsCallback() const
{
    return true;
}

// The number of the class.
int hkGenericConstraint::getType() const
{
    return 10;
}

// How much room the solver needs.
void hkGenericConstraint::getInfo(hkConstraintInfo& info) const
{
    info.clear();
    info = m_scheme.m_info;
}

// The place for the results of the solver.
hkConstraintResult* hkGenericConstraint::getResults()
{
    return m_scheme.m_results.begin();
}

// How many results there are.
int hkGenericConstraint::getNumResults() const
{
    return m_scheme.m_results.getSize();
}

// Constructor.
hkGenericConstraint::hkGenericConstraint(hkEntity* bodyA,
    hkEntity* bodyB) : hkRigidConstraint(bodyA, bodyB)
{
    m_scheme.initInfo();
}

// Destructor.
hkGenericConstraint::~hkGenericConstraint()
{
    for (int i = 0; i < m_scheme.m_motors.getSize(); ++i) {
        m_scheme.m_motors[i]->removeReference();
    }
}

// Writes the rows for the solver.
void hkGenericConstraint::buildRows(const hkConstraintInput& input, hkConstraintOutput& output)
{
    hkBeginConstraint(input, output, m_scheme.m_results.begin(), sizeof(hkConstraintResult));
    runScheme(m_scheme, input, output);
}

// Constructor.
hkGenericConstraint::hkGenericConstraint(const Cinfo& cinfo) : hkRigidConstraint(cinfo)
{
    if (cinfo.m_infoSizeOfSchemas < 1) {
        m_scheme.initInfo();
    }
    updateFromCinfo(cinfo);
}

// Copies the commands into a construction record.
void hkGenericConstraintScheme::getCinfo(hkGenericConstraintCinfo& cinfo) const
{
    cinfo.m_infoMaxSizeOfJacobians = m_info.m_maxSizeOfJacobians;
    cinfo.m_infoSizeOfJacobians = m_info.m_sizeOfJacobians;
    cinfo.m_infoSizeOfSchemas = m_info.m_sizeOfSchemas;
    cinfo.m_infoNumSolverResults = m_info.m_numSolverResults;
    cinfo.m_schemeData = m_data;
    cinfo.m_schemeCommands = m_commands;
    cinfo.m_schemeModifiers = m_modifiers;
    cinfo.m_schemeMotors = m_motors;
    cinfo.m_schemeResultsSize = m_results.getSize();
}

// Takes the commands of a construction record.
void hkGenericConstraintScheme::updateFromCinfo(const hkGenericConstraintCinfo& cinfo)
{
    m_info.m_maxSizeOfJacobians = cinfo.m_infoMaxSizeOfJacobians;
    m_info.m_sizeOfJacobians = cinfo.m_infoSizeOfJacobians;
    m_info.m_sizeOfSchemas = cinfo.m_infoSizeOfSchemas;
    m_info.m_numSolverResults = cinfo.m_infoNumSolverResults;
    m_data = cinfo.m_schemeData;
    m_commands = cinfo.m_schemeCommands;
    m_modifiers = cinfo.m_schemeModifiers;
    m_results.setSize(cinfo.m_schemeResultsSize);
    int numNew = cinfo.m_schemeMotors.getSize();
    int numOld = m_motors.getSize();
    int i;
    for (i = 0; i < numNew; ++i) {
        cinfo.m_schemeMotors[i]->addReference();
    }
    for (i = 0; i < numOld; ++i) {
        m_motors[i]->removeReference();
    }
    m_motors = cinfo.m_schemeMotors;
}

// Constructor.
hkGenericConstraintCinfo::hkGenericConstraintCinfo()
{
    m_infoMaxSizeOfJacobians = 0;
    m_infoSizeOfJacobians = 0;
    m_infoSizeOfSchemas = 0;
    m_infoNumSolverResults = 0;
    m_schemeResultsSize = 0;
}

template struct hkCinfoFunctionsOf<hkGenericConstraint>;
