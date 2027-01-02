// limit_step.cpp -- the step with which the constraint solver keeps a distance between two limits
//
// The names are invented.
#include "row_steps.h"

// Keeps the distance of two points between two limits. FAKEMATCH: the original has five other
// locals in place of the unused ones. Their count decides the order of factors.
void solveLinearLimit(const hkSolverStepInfo& info, const hkLinearLimitSchema& schema,
                      const hkLinearRow& row, hkSolverBody& bodyA, hkSolverBody& bodyB,
                      hkReal* sums)
{
    int unused0 = 0;
    int unused1 = 1;
    int unused2 = 2;
    int unused3 = 3;
    int unused4 = 4;
    hkReal velocity = getRowVelocity(row, bodyA, bodyB) * info.m_damping;
    {
        hkReal impulse = (row.m_linear.w - schema.m_minimum) * info.m_tau - velocity;
        if (impulse > 0.0f) {
            impulse *= row.m_angularA.w;
            applyImpulse(impulse, row, bodyA, bodyB, sums[0]);
        }
    }
    {
        hkReal impulse = (row.m_linear.w - schema.m_maximum) * info.m_tau - velocity;
        if (impulse < 0.0f) {
            impulse *= row.m_angularA.w;
            applyImpulse(impulse, row, bodyA, bodyB, sums[0]);
        }
    }
}
