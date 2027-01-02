// joint_rows.h -- what the joints hand to the functions that write rows for the solver
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_CONSTRAINTS_JOINT_ROWS_H
#define CAMPAIGN_LIB_HAVOK_CONSTRAINTS_JOINT_ROWS_H

#include "../solver_body.h"
#include "constraint.h"

// VIEW: part of constraint_rows.h, to be joined with it. Retail shows that hkConstraintResult has a constructor.
// What the solver finds out for one row.
struct hkConstraintResult {
    hkConstraintResult()
    {
        m_impulse = 0.0f;
        m_offset = 0.0f;
    }

    hkReal m_impulse;
    hkReal m_offset; // How far the bodies have slipped along the row.
};

struct hkConstraintInput {
    const hkSolverBody* m_bodyA;
    const hkSolverBody* m_bodyB;
    hkReal m_timeStep;           // Forces become impulses with it.
    hkReal m_positionFactor;     // Position errors become velocities with it.
    hkReal unk_10;
    hkReal m_velocityFactor;
};

class hkLinearRow;
class hkAngularRow;

// Where a constraint writes its rows and schemas.
struct hkConstraintOutput {
    void* m_rows;
    void* m_schemas;
};

// The motor of an axis: how hard it turns and how fast.
struct hkAngularMotorInfo {
    hkVector4 m_axis;
    hkReal m_minForce;
    hkReal m_maxForce;
    hkReal m_targetVelocity;
    hkConstraintResult* m_result;
};

struct hkLinearMotorInfo {
    hkVector4 m_pivot;
    hkVector4 m_axis;
    hkReal m_minForce;
    hkReal m_maxForce;
    hkReal m_targetVelocity;
    hkConstraintResult* m_result;
};

// Two axes that shall stay at right angles, and the axis of the turn that brings them there.
struct hkAngularInfo {
    hkVector4 m_perpendicularA;
    hkVector4 m_axisB;
    hkVector4 m_axis;
};

struct hkAngularFrictionInfo {
    const hkVector4* m_axes;
    const hkConstraintResult* m_results;
    hkReal m_maxForce;
    int m_numAxes;
};

struct hkLinearFrictionInfo {
    hkVector4 m_pivot;
    hkVector4 m_axis;
    hkReal m_maxForce;
    const hkConstraintResult* m_results;
};

struct hkLinearInfo {
    hkVector4 m_pivotA;
    hkVector4 m_pivotB;
    hkVector4 m_axis;
};

struct hkLinearLimitInfo {
    hkVector4 m_pivotA;
    hkVector4 m_pivotB;
    hkVector4 m_axis;
    hkReal m_minimum;
    hkReal m_maximum;
};

struct hkAngularLimitInfo {
    hkVector4 m_axis;
    hkReal m_minimum;
    hkReal m_maximum;
    hkReal m_position;
};

// Reads the numbers that the solver keeps in the rows.
hkReal hkGetInverseVirtualMass(const hkAngularRow& row); // 0x7131b0
hkReal hkGetInverseVirtualMass(const hkLinearRow& row);  // 0x7131c0
hkReal hkGetNonDiagonal(const hkLinearRow& rowA, const hkLinearRow& rowB,
    const hkConstraintInput& input); // 0x7131d0
// Sets the speed of a row that is already written.
void hkSetRightHandSide(hkReal velocity, const hkConstraintInput& input,
    hkConstraintOutput& output, int numRowsBack); // 0x713320
void hkBeginLimit(hkReal minimum, hkReal maximum, hkConstraintOutput& output); // 0x713350
void hkEndLimit(hkConstraintOutput& output);                                  // 0x713380
// Starts the rows of a constraint.
void hkBeginConstraint(const hkConstraintInput& input, hkConstraintOutput& output,
    hkConstraintResult* results, int sizeOfResult); // 0x7133a0
// Writes only the schema and the speed, for a row that is already there.
void hkAddAngularMotorSchema(const hkAngularMotorInfo& info, const hkConstraintInput& input,
    hkConstraintOutput& output); // 0x7133e0
void hkAddLinearMotorSchema(const hkLinearMotorInfo& info, const hkConstraintInput& input,
    hkConstraintOutput& output); // 0x713430
// Fill one row.
void hkBuildLinearRow(const hkSolverBody& bodyA, const hkSolverBody& bodyB, const hkVector4& pivot,
    const hkVector4& axis,
    hkLinearRow& row); // 0x713480
void hkBuildLinearRow(const hkSolverBody& bodyA, const hkSolverBody& bodyB,
    const hkVector4& pivotA, const hkVector4& pivotB,
    const hkVector4& axis, const hkReal& positionFactor, hkLinearRow& row); // 0x7136e0
void hkBuildAngularRow(const hkSolverBody& bodyA, const hkSolverBody& bodyB, const hkVector4& axis,
    hkAngularRow& row); // 0x713970
// 0x713b10
void hkBuildAngularRow(hkAngularRow& row, const hkVector4& axis, const hkConstraintInput& input);
void hkBuildLinearRow(hkLinearRow& row, const hkVector4& axis, const hkVector4& pivot,
    const hkConstraintInput& input); // 0x713cb0
// Write rows with their schemas.
void hkAddAngular(const hkAngularInfo& info, const hkConstraintInput& input,
    hkConstraintOutput& output); // 0x713f10
void hkAddAngularFriction(const hkAngularFrictionInfo& info, const hkConstraintInput& input,
    hkConstraintOutput& output); // 0x7140f0
void hkAddLinearFriction(const hkLinearFrictionInfo& info, const hkConstraintInput& input,
    hkConstraintOutput& output); // 0x714320
void hkAddLinear(const hkLinearInfo& info, const hkConstraintInput& input,
    hkConstraintOutput& output); // 0x7145b0
void hkAddLinearLimit(const hkLinearLimitInfo& info, const hkConstraintInput& input,
    hkConstraintOutput& output); // 0x714860
void hkAddAngularLimit(const hkAngularLimitInfo& info, const hkConstraintInput& input,
    hkConstraintOutput& output); // 0x714b20
// Keep two points together in every direction.
void hkAddBallAndSocket(const hkTransform& transformA, const hkTransform& transformB,
    const hkVector4& pivotInA,
    // 0x714d10
    const hkVector4& pivotInB, const hkConstraintInput& input, hkConstraintOutput& output);
void hkAddBallAndSocket(const hkVector4& pivotA, const hkVector4& pivotB,
    const hkConstraintInput& input,
    hkConstraintOutput& output); // 0x7150e0
void hkAddAngularMotor(const hkAngularMotorInfo& info, const hkConstraintInput& input,
    hkConstraintOutput& output); // 0x7153d0
void hkAddLinearMotor(const hkLinearMotorInfo& info, const hkConstraintInput& input,
    hkConstraintOutput& output); // 0x715430

#endif // CAMPAIGN_LIB_HAVOK_CONSTRAINTS_JOINT_ROWS_H
