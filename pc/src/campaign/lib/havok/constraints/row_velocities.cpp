// row_velocities.cpp -- takes the speed of the bodies from what the solver aims at and sums up their speeds
//
// The names are invented.
#include "row_solver.h"

// VIEW: hkVector4::sum3 that adds the numbers one after the other, to be joined with hk_math.h.
static __forceinline hkReal hkAddUp(const hkVector4& vector)
{
    hkReal sum = vector(1);
    sum += vector(2);
    sum += vector(0);
    return sum;
}

// How fast two points move apart along a row.
static __forceinline hkReal getVelocity(const hkLinearRow& row, const hkSolverBody& bodyA,
                                        const hkSolverBody& bodyB)
{
    hkVector4 linear;
    hkVector4 angularA;
    hkVector4 angularB;
    angularA.setMul4(bodyA.m_angularVelocity, row.m_angularA);
    linear.setSub(bodyA.m_linearVelocity, bodyB.m_linearVelocity);
    angularB.setMul4(bodyB.m_angularVelocity, row.m_angularB);
    linear.mul4(row.m_linear);
    angularA.add(angularB);
    angularA.add(linear);
    return hkAddUp(angularA);
}

// How fast two bodies turn against each other about a row.
static __forceinline hkReal getVelocity(const hkAngularRow& row, const hkSolverBody& bodyA,
                                        const hkSolverBody& bodyB)
{
    hkVector4 angularA;
    angularA.setMul4(bodyA.m_angularVelocity, row.m_angularA);
    hkVector4 angularB;
    angularB.setMul4(bodyB.m_angularVelocity, row.m_angularB);
    angularA.add(angularB);
    return hkAddUp(angularA);
}

// Takes the speed of the bodies from the one that the solver aims at.
void hkSubtractVelocity(const hkConstraintSchema& schema, const hkSolverBody& bodyA,
                        const hkSolverBody& bodyB, hkLinearRow& row)
{
    row.setRightHandSide(row.m_linear(3) - getVelocity(row, bodyA, bodyB));
}

// Takes the turn of the bodies from the one that the solver aims at.
void hkSubtractVelocity(const hkConstraintSchema& schema, const hkSolverBody& bodyA,
                        const hkSolverBody& bodyB, hkAngularRow& row)
{
    row.setRightHandSide(row.m_angularB(3) - getVelocity(row, bodyA, bodyB));
}

// Takes the speed of the bodies from what the solver aims at in two rows at once.
void hkSubtractVelocities(const hkConstraintSchema& schema, const hkSolverBody& bodyA,
                          const hkSolverBody& bodyB, hkLinearRow* rows)
{
    hkLinearRow* row = rows;
    hkVector4 linear;
    hkVector4 linear0;
    hkVector4 linear1;
    hkVector4 angularA0;
    hkVector4 angularA1;
    hkVector4 angularB0;
    hkVector4 angularB1;
    angularA0.setMul4(bodyA.m_angularVelocity, row[0].m_angularA);
    angularA1.setMul4(bodyA.m_angularVelocity, row[1].m_angularA);
    linear.setSub(bodyA.m_linearVelocity, bodyB.m_linearVelocity);
    angularB0.setMul4(bodyB.m_angularVelocity, row[0].m_angularB);
    angularB1.setMul4(bodyB.m_angularVelocity, row[1].m_angularB);
    linear0.setMul4(linear, row[0].m_linear);
    linear1.setMul4(linear, row[1].m_linear);
    angularA0.add(angularB0);
    angularA1.add(angularB1);
    angularA0.add(linear0);
    angularA1.add(linear1);
    row[0].setRightHandSide(row[0].m_linear(3) - hkAddUp(angularA0));
    row[1].setRightHandSide(row[1].m_linear(3) - hkAddUp(angularA1));
}

// Adds the speed of one pass to the sums of every body. The list ends with a body of type 3.
void hkAddVelocitiesToSums(hkSolverBody* body)
{
    for (;;) {
        switch (body->m_type) {
        case hkSolverBody::TYPE_MOTION:
            do {
                hkSolvedBody* solved = reinterpret_cast<hkSolvedBody*>(body);
                solved->m_angularVelocitySum.add(solved->m_angularVelocity);
                solved->m_linearVelocitySum.add(solved->m_linearVelocity);
                body++;
            } while (body->m_type == hkSolverBody::TYPE_MOTION);
            break;
        case 3:
            return;
        }
    }
}

// Starts the sums of every body with its speed. The list ends with a body of type 3.
void hkStartVelocitySums(hkSolverBody* body)
{
    for (;;) {
        switch (body->m_type) {
        case hkSolverBody::TYPE_MOTION:
            do {
                hkSolvedBody* solved = reinterpret_cast<hkSolvedBody*>(body);
                solved->m_angularVelocitySum = solved->m_angularVelocity;
                solved->m_linearVelocitySum = solved->m_linearVelocity;
                body++;
            } while (body->m_type == hkSolverBody::TYPE_MOTION);
            break;
        case 3:
            return;
        }
    }
}
