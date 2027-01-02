// contact_step.cpp -- the step with which the constraint solver works on a point of contact
#include "row_solver.h"

// VIEW: hkVector4::sum3 that adds the numbers one after the other, to be joined with hk_math.h.
static __forceinline hkReal hkAddUp(const hkVector4& vector)
{
    hkReal sum = vector.x;
    sum += vector.y;
    sum += vector.z;
    return sum;
}

// How fast two points move apart along a row.
__forceinline hkReal getVelocity(const hkLinearRow& row, const hkSolverBody& bodyA,
                                 const hkSolverBody& bodyB)
{
    hkVector4 linear;
    linear.setSub(bodyA.m_linearVelocity, bodyB.m_linearVelocity);
    hkVector4 angularA;
    angularA.setMul4(bodyA.m_angularVelocity, row.m_angularA);
    hkVector4 angularB;
    angularB.setMul4(bodyB.m_angularVelocity, row.m_angularB);
    linear.mul4(row.m_linear);
    angularA.add(angularB);
    angularA.add(linear);
    return hkAddUp(angularA);
}

// Pushes two bodies along a row.
__forceinline void applyImpulse(hkReal impulse, const hkLinearRow& row, hkSolverBody& bodyA,
                                hkSolverBody& bodyB,
                                hkReal& sum)
{
    hkVector4 pushA;
    pushA.setMul(impulse, bodyA.m_inverseInertia);
    hkVector4 pushB;
    pushB.setMul(impulse, bodyB.m_inverseInertia);
    hkVector4 linearA;
    linearA.setMul(pushA.w, row.m_linear);
    hkVector4 linearB;
    linearB.setMul(pushB.w, row.m_linear);
    bodyA.m_linearVelocity.add(linearA);
    bodyB.m_linearVelocity.sub(linearB);
    pushA.mul4(row.m_angularA);
    pushB.mul4(row.m_angularB);
    bodyA.m_angularVelocity.add(pushA);
    bodyB.m_angularVelocity.add(pushB);
    sum += impulse;
}

// Keeps two bodies apart at one point.
void solveContact(const hkSolverStepInfo& info, const hkConstraintSchema& schema,
                  const hkLinearRow& row,
                  hkSolverBody& bodyA, hkSolverBody& bodyB, hkReal* sums)
{
    hkReal impulse = info.m_tau * row.m_linear.w - info.m_damping * getVelocity(row, bodyA, bodyB);
    if (impulse > 0.0f) {
        impulse *= row.m_angularA.w;
        applyImpulse(impulse, row, bodyA, bodyB, sums[0]);
    }
}
