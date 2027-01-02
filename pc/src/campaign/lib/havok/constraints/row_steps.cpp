// row_steps.cpp -- the parts of a solver step: how fast a row moves and how a push changes the
// bodies
//
// Retail keeps them as functions of their own although nothing calls them: the solver has them
// inside. It has several copies of each, one for every kind of row most likely. The names are
// invented and so is the order of the kinds.
#include "constraint_rows.h"

// The first kind of row.
struct hkEqualityRowSteps {
    static hkReal getVelocity(const hkLinearRow& row, const hkSolverBody& bodyA,
                              const hkSolverBody& bodyB);
    static hkReal getVelocity(const hkAngularRow& row, const hkSolverBody& bodyA,
                              const hkSolverBody& bodyB);
    static void applyImpulse(hkReal impulse, const hkLinearRow& row, hkSolverBody& bodyA,
                             hkSolverBody& bodyB,
                             hkReal& sum);
    static void applyImpulse(hkReal impulse, const hkAngularRow& row, hkSolverBody& bodyA,
                             hkSolverBody& bodyB,
                             hkReal& sum);
};

// The second kind of row: linear only.
struct hkContactRowSteps {
    static hkReal getVelocity(const hkLinearRow& row, const hkSolverBody& bodyA,
                              const hkSolverBody& bodyB);
    static void applyImpulse(hkReal impulse, const hkLinearRow& row, hkSolverBody& bodyA,
                             hkSolverBody& bodyB,
                             hkReal& sum);
};

// The third kind of row.
struct hkFrictionRowSteps {
    static hkReal getVelocity(const hkLinearRow& row, const hkSolverBody& bodyA,
                              const hkSolverBody& bodyB);
    static hkReal getVelocity(const hkAngularRow& row, const hkSolverBody& bodyA,
                              const hkSolverBody& bodyB);
    static void applyImpulse(hkReal impulse, const hkLinearRow& row, hkSolverBody& bodyA,
                             hkSolverBody& bodyB,
                             hkReal& sum);
    static void applyImpulse(hkReal impulse, const hkAngularRow& row, hkSolverBody& bodyA,
                             hkSolverBody& bodyB,
                             hkReal& sum);
};

// How fast two points move apart along a row.
hkReal hkEqualityRowSteps::getVelocity(const hkLinearRow& row, const hkSolverBody& bodyA,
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

// How fast two bodies turn against each other about a row.
hkReal hkEqualityRowSteps::getVelocity(const hkAngularRow& row, const hkSolverBody& bodyA,
    const hkSolverBody& bodyB)
{
    hkVector4 angularA;
    angularA.setMul4(bodyA.m_angularVelocity, row.m_angularA);
    hkVector4 angularB;
    angularB.setMul4(bodyB.m_angularVelocity, row.m_angularB);
    angularA.add(angularB);
    hkReal sum = angularA.sum3();
    return sum;
}

// Pushes two bodies along a row.
void hkEqualityRowSteps::applyImpulse(hkReal impulse, const hkLinearRow& row, hkSolverBody& bodyA,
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

// Turns two bodies about a row.
void hkEqualityRowSteps::applyImpulse(hkReal impulse, const hkAngularRow& row, hkSolverBody& bodyA,
    hkSolverBody& bodyB, hkReal& sum)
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

// How fast two points move apart along a row.
hkReal hkContactRowSteps::getVelocity(const hkLinearRow& row, const hkSolverBody& bodyA,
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

// How fast two points move apart along a row.
hkReal hkFrictionRowSteps::getVelocity(const hkLinearRow& row, const hkSolverBody& bodyA,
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

// How fast two bodies turn against each other about a row.
hkReal hkFrictionRowSteps::getVelocity(const hkAngularRow& row, const hkSolverBody& bodyA,
    const hkSolverBody& bodyB)
{
    hkVector4 angularA;
    angularA.setMul4(bodyA.m_angularVelocity, row.m_angularA);
    hkVector4 angularB;
    angularB.setMul4(bodyB.m_angularVelocity, row.m_angularB);
    angularA.add(angularB);
    return angularA.y + angularA.z + angularA.x;
}

// Pushes two bodies along a row.
void hkContactRowSteps::applyImpulse(hkReal impulse, const hkLinearRow& row, hkSolverBody& bodyA,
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

// Pushes two bodies along a row.
void hkFrictionRowSteps::applyImpulse(hkReal impulse, const hkLinearRow& row, hkSolverBody& bodyA,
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

// Turns two bodies about a row.
void hkFrictionRowSteps::applyImpulse(hkReal impulse, const hkAngularRow& row, hkSolverBody& bodyA,
    hkSolverBody& bodyB, hkReal& sum)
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
