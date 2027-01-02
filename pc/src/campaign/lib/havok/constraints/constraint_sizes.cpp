// constraint_sizes.cpp -- hkConstraintInfo: counting what the solver needs for a constraint
//
// Retail has both as functions of their own that nobody calls. The names in this file are invented.
#include "constraint.h"

// VIEW: part of hkConstraintInfo, to be joined with constraint.h
struct hkConstraintInfoAccess : public hkConstraintInfo {
    enum { SIZE_OF_BEGIN = 0x18 };

    void addBegin();
    void addRow(int sizeOfSchema, int sizeOfJacobian);
};

// The first schema, which names the two bodies.
void hkConstraintInfoAccess::addBegin()
{
    m_sizeOfSchemas += SIZE_OF_BEGIN;
}

// One more row with a result.
void hkConstraintInfoAccess::addRow(int sizeOfSchema, int sizeOfJacobian)
{
    m_sizeOfSchemas += sizeOfSchema;
    m_sizeOfJacobians += sizeOfJacobian;
    ++m_numSolverResults;
}
