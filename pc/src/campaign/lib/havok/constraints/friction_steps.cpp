// friction_steps.cpp -- the steps with which the constraint solver works on the rows of friction
//
// The names are invented.
#include <math.h>
#include "row_steps.h"

// Friction in two directions. Both pushes together stay below the limit.
void solveFrictionPair(const hkSolverStepInfo& info, const hkFrictionSchema& schema,
                       hkLinearRow* rows, hkSolverBody& bodyA, hkSolverBody& bodyB, hkReal* sums)
{
    hkReal velocity0 = getRowVelocity(rows[0], bodyA, bodyB);
    hkReal velocity1 = getRowVelocity(rows[1], bodyA, bodyB);
    hkReal error0 = info.m_frictionTau * rows[0].m_linear.w - info.m_damping * velocity0;
    hkReal error1 = info.m_frictionTau * rows[1].m_linear.w - info.m_damping * velocity1;
    hkReal maxImpulse = schema.m_maxImpulse;
    hkReal squaredMaximum = maxImpulse * maxImpulse;
    hkReal impulse0 = error0 * rows[0].m_angularB.w + error1 * schema.m_coupling;
    hkReal impulse1 = error1 * rows[1].m_angularB.w + error0 * schema.m_coupling;
    hkReal squaredLength = impulse0 * impulse0 + impulse1 * impulse1;
    if (squaredLength > squaredMaximum) {
        hkReal factor = (hkReal)sqrt(squaredMaximum / squaredLength);
        impulse0 *= factor;
        impulse1 *= factor;
        rows[0].m_linear.w *= factor;
        rows[1].m_linear.w *= factor;
    }
    applyImpulse(impulse0, rows[0], bodyA, bodyB, sums[0]);
    applyImpulse(impulse1, rows[1], bodyA, bodyB, sums[1]);
}

// Friction along one direction.
void solveLinearFriction(const hkSolverStepInfo& info, const hkLinearFrictionSchema& schema,
                         hkLinearRow& row, hkSolverBody& bodyA, hkSolverBody& bodyB, hkReal* sums)
{
    hkReal maxImpulse = schema.m_maxImpulse;
    hkReal impulse = (info.m_frictionTau * row.m_linear.w - info.m_damping *
                      getVelocity(row, bodyA, bodyB)) * row.m_angularA.w;
    if (hkMath::fabs(impulse) > maxImpulse) {
        hkReal factor = maxImpulse / hkMath::fabs(impulse);
        impulse *= factor;
        row.m_linear.w *= factor;
    }
    applyImpulse(impulse, row, bodyA, bodyB, sums[0]);
}

// Friction about one axis.
void solveAngularFriction(const hkSolverStepInfo& info, const hkAngularFrictionSchema& schema,
                          hkAngularRow& row, hkSolverBody& bodyA, hkSolverBody& bodyB, hkReal* sums)
{
    hkReal maxImpulse = schema.m_maxImpulse;
    hkReal impulse = (info.m_frictionTau * row.m_angularB.w -
                      info.m_damping * getVelocity(row, bodyA, bodyB)) * row.m_angularA.w;
    if (hkMath::fabs(impulse) > maxImpulse) {
        hkReal factor = maxImpulse / hkMath::fabs(impulse);
        impulse *= factor;
        row.m_angularB.w *= factor;
    }
    applyImpulse(impulse, row, bodyA, bodyB, sums[0]);
}
