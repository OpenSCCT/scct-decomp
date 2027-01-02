// motor_steps.cpp -- the steps with which the constraint solver works on the rows of motors
//
// The names are invented.
#include "row_steps.h"

// Turns two bodies with a push between two limits.
void solveAngularMotor(const hkSolverStepInfo& info, const hkAngularMotorSchema& schema,
                       const hkAngularRow& row, hkSolverBody& bodyA, hkSolverBody& bodyB,
                       hkReal* sums)
{
    hkReal impulse = (row.m_angularB.w - getVelocity(row, bodyA, bodyB)) * info.m_tau *
        row.m_angularA.w;
    if (impulse > schema.m_minImpulse) {
        hkReal factor = schema.m_minImpulse / impulse;
        impulse *= factor;
    } else if (impulse < schema.m_maxImpulse) {
        hkReal factor = schema.m_maxImpulse / impulse;
        impulse *= factor;
    }
    applyImpulse(impulse, row, bodyA, bodyB, sums[0]);
}

// Moves two bodies with a push between two limits.
void solveLinearMotor(const hkSolverStepInfo& info, const hkLinearMotorSchema& schema,
                      const hkLinearRow& row, hkSolverBody& bodyA, hkSolverBody& bodyB,
                      hkReal* sums)
{
    hkReal impulse = (row.m_linear.w - getVelocity(row, bodyA, bodyB)) * info.m_tau *
        row.m_angularA.w;
    if (impulse > schema.m_minImpulse) {
        hkReal factor = schema.m_minImpulse / impulse;
        impulse *= factor;
    } else if (impulse < schema.m_maxImpulse) {
        hkReal factor = schema.m_maxImpulse / impulse;
        impulse *= factor;
    }
    applyImpulse(impulse, row, bodyA, bodyB, sums[0]);
}
