// row_solver.h -- the steps with which the constraint solver works on one row
//
// The names are invented. The steps stand as functions of their own in retail although nothing
// calls them: the solver has them inside.
#ifndef CAMPAIGN_LIB_HAVOK_CONSTRAINTS_ROW_SOLVER_H
#define CAMPAIGN_LIB_HAVOK_CONSTRAINTS_ROW_SOLVER_H

#include "constraint_rows.h"

// What the solver needs to know for all rows.
struct hkSolverStepInfo {
    hkReal unk_00;
    hkReal m_tau;     // How much of an error goes in one pass.
    hkReal m_damping; // How much of the speed goes in one pass.
    hkReal m_frictionTau;
};

// Two points at which two bodies touch. A push at one of them moves the other one too.
class hkContactPairSchema : public hkConstraintSchema {
public:
    hkReal m_coupling;
};

// Friction at an area of contact.
class hkFrictionSchema : public hkConstraintSchema {
public:
    int unk_04;
    hkReal m_coupling;
    hkReal m_maxImpulse;
    int unk_10;
    hkReal m_radius;
};

// The rows of friction: two directions and the turn about the third one.
struct hkFrictionRows {
    hkLinearRow m_linear[2];
    hkAngularRow m_angular;
};

#endif // CAMPAIGN_LIB_HAVOK_CONSTRAINTS_ROW_SOLVER_H
