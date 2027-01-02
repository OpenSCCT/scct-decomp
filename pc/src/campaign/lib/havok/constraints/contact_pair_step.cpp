// contact_pair_step.cpp -- the step with which the constraint solver works on two points of contact
// at once
//
// The names are invented.
#include "row_solver.h"

// How fast two points move apart along a row.
static __forceinline hkReal getVelocity(const hkLinearRow& row, const hkSolverBody& bodyA,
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
    hkReal sum = angularA.sum3();
    return sum;
}

// Pushes two bodies along a row.
static __forceinline void applyImpulse(hkReal impulse, const hkLinearRow& row, hkSolverBody& bodyA,
                                       hkSolverBody& bodyB, hkReal& sum)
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

// Keeps two bodies apart at two points at once. A point that the bodies leave gets no push, and the
// other one is then worked out alone. FAKEMATCH: the original has other numbers of its own in place
// of tau, first, second and third. Their count decides the order of two factors.
void hkSolveContactPair(const hkSolverStepInfo& info, const hkContactPairSchema& schema,
                        const hkLinearRow* rows, hkSolverBody& bodyA, hkSolverBody& bodyB,
                            hkReal* sums)
{
    hkReal tau = info.m_tau;
    hkReal velocity0 = getVelocity(rows[0], bodyA, bodyB);
    hkReal first = velocity0;
    hkReal second = first;
    hkReal third = second;
    velocity0 = third;
    hkReal velocity1 = getVelocity(rows[1], bodyA, bodyB);
    hkReal error0 = info.m_tau * rows[0].m_linear.w - info.m_damping * velocity0;
    hkReal error1 = info.m_tau * rows[1].m_linear.w - info.m_damping * velocity1;
    hkReal impulse0 = error0 * rows[0].m_angularB.w + error1 * schema.m_coupling;
    hkReal impulse1 = error1 * rows[1].m_angularB.w + error0 * schema.m_coupling;
    if (impulse0 > 0.0f) {
        if (impulse1 > 0.0f) {
            applyImpulse(impulse0, rows[0], bodyA, bodyB, sums[0]);
            applyImpulse(impulse1, rows[1], bodyA, bodyB, sums[1]);
            return;
        }
    } else {
        impulse1 = error1 * rows[1].m_angularA.w;
        if (impulse1 <= 0.0f) {
        } else {
            applyImpulse(impulse1, rows[1], bodyA, bodyB, sums[1]);
            return;
        }
    }
    impulse0 = error0 * rows[0].m_angularA.w;
    if (impulse0 > 0.0f) {
        applyImpulse(impulse0, rows[0], bodyA, bodyB, sums[0]);
    }
}
