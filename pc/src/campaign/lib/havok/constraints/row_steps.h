// row_steps.h -- how fast a row moves and how a push changes the bodies, inside the steps of the
// constraint solver
//
// The names are invented. Retail also has these parts as functions of their own, see row_steps.cpp.
#ifndef CAMPAIGN_LIB_HAVOK_CONSTRAINTS_ROW_STEPS_H
#define CAMPAIGN_LIB_HAVOK_CONSTRAINTS_ROW_STEPS_H

#include "row_solver.h"

// VIEW: hkVector4::sum3 that adds the numbers one after the other, to be joined with hk_math.h.
__forceinline hkReal hkAddUp(const hkVector4& vector)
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

// How fast two bodies turn against each other about a row.
__forceinline hkReal getVelocity(const hkAngularRow& row, const hkSolverBody& bodyA,
                                 const hkSolverBody& bodyB)
{
    hkVector4 angularA;
    angularA.setMul4(bodyA.m_angularVelocity, row.m_angularA);
    hkVector4 angularB;
    angularB.setMul4(bodyB.m_angularVelocity, row.m_angularB);
    angularA.add(angularB);
    return hkAddUp(angularA);
}

// The same as the first one for the steps that look at several rows or limits.
__forceinline hkReal getRowVelocity(const hkLinearRow& row, const hkSolverBody& bodyA,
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
    return angularA.sum3();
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

// Turns two bodies about a row.
__forceinline void applyImpulse(hkReal impulse, const hkAngularRow& row, hkSolverBody& bodyA,
                                hkSolverBody& bodyB,
                                hkReal& sum)
{
    hkVector4 pushA;
    pushA.setMul(impulse, bodyA.m_inverseInertia);
    hkVector4 pushB;
    pushB.setMul(impulse, bodyB.m_inverseInertia);
    pushA.mul4(row.m_angularA);
    pushB.mul4(row.m_angularB);
    bodyA.m_angularVelocity.add(pushA);
    bodyB.m_angularVelocity.add(pushB);
    sum += impulse;
}

#endif // CAMPAIGN_LIB_HAVOK_CONSTRAINTS_ROW_STEPS_H
