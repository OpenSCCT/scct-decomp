// constraint_rows.cpp -- the rows and schemas that the constraints write for the solver
//
// The names in this file are invented.
#include "constraint_rows.h"

// hkGetInverseVirtualMass, of an angular row
hkReal hkGetInverseVirtualMass(const hkAngularRow& row)
{
    return row.m_angularA(3);
}

// hkGetInverseVirtualMass, of a linear row
hkReal hkGetInverseVirtualMass(const hkLinearRow& row)
{
    return row.m_angularA(3);
}

// hkSetRightHandSide: sets the speed of a row that is already written.
void hkSetRightHandSide(hkReal velocity, const hkConstraintInput& input,
    hkConstraintOutput& output, int numRowsBack)
{
    ((hkLinearRow*)output.m_rows - numRowsBack)->setRightHandSide(
        velocity * input.m_positionFactor);
}

// hkBeginLimit: the next rows work only while the force lies between two limits.
void hkBeginLimit(hkReal minimum, hkReal maximum, hkConstraintOutput& output)
{
    hkBeginLimitSchema* schema = (hkBeginLimitSchema*)output.m_schemas;
    schema->set(minimum, maximum);
    output.m_schemas = schema + 1;
}

// hkEndLimit
void hkEndLimit(hkConstraintOutput& output)
{
    hkEndLimitSchema* schema = (hkEndLimitSchema*)output.m_schemas;
    schema->set();
    output.m_schemas = schema + 1;
}

// hkBeginConstraint: starts the rows of a constraint.
void hkBeginConstraint(
    const hkConstraintInput& input, hkConstraintOutput& output, hkConstraintResult* results,
        int sizeOfResult)
{
    hkBeginSchema* schema = (hkBeginSchema*)output.m_schemas;
    schema->set(input.m_bodyA, input.m_bodyB, output.m_rows, results, sizeOfResult);
    output.m_schemas = schema + 1;
}

// hkAddAngularMotorSchema: only the schema and the speed, for a row that is already there.
void hkAddAngularMotorSchema(
    const hkAngularMotorInfo& info, const hkConstraintInput& input, hkConstraintOutput& output)
{
    hkAngularRow* row = (hkAngularRow*)output.m_rows;
    hkReal velocity = info.m_targetVelocity * input.m_velocityFactor;
    hkReal impulses[2];
    impulses[0] = info.m_minForce * input.m_timeStep;
    impulses[1] = info.m_maxForce * input.m_timeStep;
    hkAngularMotorSchema* schema = (hkAngularMotorSchema*)output.m_schemas;
    schema->set(0.0f, 0.0f, impulses, info.m_result);
    output.m_rows = row + 1;
    output.m_schemas = schema + 1;
    row->setRightHandSide(velocity);
}

// hkAddLinearMotorSchema: only the schema and the speed, for a row that is already there.
void hkAddLinearMotorSchema(
    const hkLinearMotorInfo& info, const hkConstraintInput& input, hkConstraintOutput& output)
{
    hkLinearRow* row = (hkLinearRow*)output.m_rows;
    hkReal velocity = info.m_targetVelocity * input.m_velocityFactor;
    hkReal impulses[2];
    impulses[0] = info.m_minForce * input.m_timeStep;
    impulses[1] = info.m_maxForce * input.m_timeStep;
    hkLinearMotorSchema* schema = (hkLinearMotorSchema*)output.m_schemas;
    schema->set(0.0f, 0.0f, impulses, info.m_result);
    output.m_rows = row + 1;
    output.m_schemas = schema + 1;
    row->setRightHandSide(velocity);
}

// What a push along an axis through a point does to the turning of a body.
static __forceinline void setAngularPart(
    hkVector4& angular, const hkSolverBody& body, const hkVector4& arm, const hkVector4& axis)
{
    hkVector4 moment;
    moment.setCross(arm, axis);
    if (body.m_isInertiaRound) {
        angular = moment;
    } else {
        angular.setRotatedInline(body.getWorldToInertia(), moment);
    }
}

static __forceinline void setAngularPart(hkVector4& angular, const hkSolverBody& body,
    const hkVector4& axis)
{
    if (body.m_isInertiaRound) {
        angular = axis;
    } else {
        angular.setRotatedInline(body.getWorldToInertia(), axis);
    }
}

static __forceinline void buildLinear(const hkSolverBody& bodyA, const hkSolverBody& bodyB,
    const hkVector4& pivotA,
    const hkVector4& pivotB, const hkVector4& axis, hkLinearRow& row)
{
    row.m_linear = axis;
    hkVector4 armA;
    armA.setSub(pivotA, bodyA.getCenterOfMass());
    hkVector4 armB;
    armB.setSub(pivotB, bodyB.getCenterOfMass());
    setAngularPart(row.m_angularA, bodyA, armA, axis);
    setAngularPart(row.m_angularB, bodyB, axis, armB);
    hkReal diagonal = row.getDiagonal(bodyA, bodyB);
    row.setVirtualMass(diagonal);
    row.setInverseVirtualMass(1.0f / diagonal);
}

static __forceinline void buildAngular(
    const hkSolverBody& bodyA, const hkSolverBody& bodyB, const hkVector4& axis, hkAngularRow& row)
{
    setAngularPart(row.m_angularA, bodyA, axis);
    if (bodyB.m_isInertiaRound) {
        row.m_angularB.setNeg(axis);
    } else {
        hkVector4 back;
        back.setNeg(axis);
        row.m_angularB.setRotatedInline(bodyB.getWorldToInertia(), back);
    }
    row.setInverseVirtualMass(1.0f / row.getDiagonal(bodyA, bodyB));
}

static __forceinline void buildLinear(
    hkLinearRow& row, const hkVector4& axis, const hkVector4& pivotA, const hkVector4& pivotB,
        const hkConstraintInput& input)
{
    const hkSolverBody& bodyA = *input.m_bodyA;
    const hkSolverBody& bodyB = *input.m_bodyB;
    buildLinear(bodyA, bodyB, pivotA, pivotB, axis, row);
}

static __forceinline void buildLinear(const hkSolverBody& bodyA, const hkSolverBody& bodyB,
    const hkVector4& pivotA,
    const hkVector4& pivotB, const hkVector4& axis, const hkReal& positionFactor, hkLinearRow& row)
{
    buildLinear(bodyA, bodyB, pivotA, pivotB, axis, row);
    hkVector4 difference;
    difference.setSub(pivotB, pivotA);
    row.setRightHandSide(difference.dot3(axis) * positionFactor);
}

static __forceinline void buildAngular(hkAngularRow& row, const hkVector4& axis,
    const hkConstraintInput& input)
{
    buildAngular(*input.m_bodyA, *input.m_bodyB, axis, row);
}

// hkBuildLinearRow: both bodies are pushed at the same point.
void hkBuildLinearRow(const hkSolverBody& bodyA, const hkSolverBody& bodyB, const hkVector4& pivot,
    const hkVector4& axis, hkLinearRow& row)
{
    buildLinear(bodyA, bodyB, pivot, pivot, axis, row);
}

// hkBuildLinearRow: each body has its own point.
void hkBuildLinearRow(const hkSolverBody& bodyA, const hkSolverBody& bodyB, const hkVector4& pivotA,
    const hkVector4& pivotB, const hkVector4& axis, const hkReal& positionFactor, hkLinearRow& row)
{
    buildLinear(bodyA, bodyB, pivotA, pivotB, axis, row);
    hkVector4 difference;
    difference.setSub(pivotB, pivotA);
    row.setRightHandSide(difference.dot3(axis) * positionFactor);
}

// hkBuildAngularRow
void hkBuildAngularRow(
    const hkSolverBody& bodyA, const hkSolverBody& bodyB, const hkVector4& axis, hkAngularRow& row)
{
    setAngularPart(row.m_angularA, bodyA, axis);
    if (bodyB.m_isInertiaRound) {
        row.m_angularB.setNeg(axis);
    } else {
        hkVector4 back;
        back.setNeg(axis);
        row.m_angularB.setRotatedInline(bodyB.getWorldToInertia(), back);
    }
    row.setInverseVirtualMass(1.0f / row.getDiagonal(bodyA, bodyB));
}

// hkBuildAngularRow, with the bodies of the input
void hkBuildAngularRow(hkAngularRow& row, const hkVector4& axis, const hkConstraintInput& input)
{
    buildAngular(*input.m_bodyA, *input.m_bodyB, axis, row);
}

// hkBuildLinearRow, with the bodies of the input
void hkBuildLinearRow(
    hkLinearRow& row, const hkVector4& axis, const hkVector4& pivot, const hkConstraintInput& input)
{
    const hkSolverBody& bodyA = *input.m_bodyA;
    const hkSolverBody& bodyB = *input.m_bodyB;
    buildLinear(bodyA, bodyB, pivot, pivot, axis, row);
}

// hkAddAngular
void hkAddAngular(const hkAngularInfo& info, const hkConstraintInput& input,
    hkConstraintOutput& output)
{
    hkAngularRow* row = (hkAngularRow*)output.m_rows;
    buildAngular(*input.m_bodyA, *input.m_bodyB, info.m_axis, *row);
    hkReal velocity = -(info.m_perpendicularA.dot3(info.m_axisB) * input.m_positionFactor);
    hkAngularSchema* schema = (hkAngularSchema*)output.m_schemas;
    schema->set();
    output.m_rows = row + 1;
    output.m_schemas = schema + 1;
    row->setRightHandSide(velocity);
}

// hkAddLinearFriction
void hkAddLinearFriction(
    const hkLinearFrictionInfo& info, const hkConstraintInput& input, hkConstraintOutput& output)
{
    const hkSolverBody& bodyA = *input.m_bodyA;
    const hkSolverBody& bodyB = *input.m_bodyB;
    hkLinearRow* row = (hkLinearRow*)output.m_rows;
    buildLinear(bodyA, bodyB, info.m_pivot, info.m_pivot, info.m_axis, *row);
    hkReal velocity = info.m_results->m_offset * input.m_positionFactor;
    hkLinearFrictionSchema* schema = (hkLinearFrictionSchema*)output.m_schemas;
    schema->set(info.m_maxForce * input.m_timeStep);
    output.m_rows = row + 1;
    output.m_schemas = schema + 1;
    row->setRightHandSide(velocity);
}

// hkAddLinear: keeps two points together in one direction.
void hkAddLinear(const hkLinearInfo& info, const hkConstraintInput& input,
    hkConstraintOutput& output)
{
    const hkSolverBody& bodyA = *input.m_bodyA;
    const hkSolverBody& bodyB = *input.m_bodyB;
    hkLinearRow* row = (hkLinearRow*)output.m_rows;
    void* schemas = output.m_schemas;
    buildLinear(bodyA, bodyB, info.m_pivotA, info.m_pivotB, info.m_axis, input.m_positionFactor,
        *row);
    hkLinearSchema* schema = (hkLinearSchema*)schemas;
    schema->set();
    output.m_rows = row + 1;
    output.m_schemas = schema + 1;
}

// hkAddLinearLimit
void hkAddLinearLimit(const hkLinearLimitInfo& info, const hkConstraintInput& input,
    hkConstraintOutput& output)
{
    const hkSolverBody& bodyA = *input.m_bodyA;
    const hkSolverBody& bodyB = *input.m_bodyB;
    hkLinearRow* row = (hkLinearRow*)output.m_rows;
    buildLinear(bodyA, bodyB, info.m_pivotA, info.m_pivotB, info.m_axis, *row);
    hkVector4 difference;
    difference.setSub(info.m_pivotB, info.m_pivotA);
    row->setRightHandSide(difference.dot3(info.m_axis) * input.m_positionFactor);
    hkReal factor = -input.m_positionFactor;
    hkReal minimum = info.m_minimum * factor;
    hkReal maximum = info.m_maximum * factor;
    hkLinearLimitSchema* schema = (hkLinearLimitSchema*)output.m_schemas;
    schema->set(0.0f, 0.0f, minimum, maximum);
    output.m_rows = row + 1;
    output.m_schemas = schema + 1;
}

// hkAddAngularLimit
void hkAddAngularLimit(const hkAngularLimitInfo& info, const hkConstraintInput& input,
    hkConstraintOutput& output)
{
    hkAngularRow* row = (hkAngularRow*)output.m_rows;
    hkAngularLimitSchema* schema = (hkAngularLimitSchema*)output.m_schemas;
    buildAngular(*row, info.m_axis, input);
    hkReal factor = -input.m_positionFactor;
    hkReal minimum = info.m_minimum * factor;
    hkReal maximum = info.m_maximum * factor;
    schema->set(minimum, maximum, 0.5f);
    output.m_schemas = schema + 1;
    output.m_rows = row + 1;
    row->setRightHandSide(info.m_position * factor);
    row->m_angularA(3) *= 0.5f;
}

// hkAddAngularMotor
void hkAddAngularMotor(const hkAngularMotorInfo& info, const hkConstraintInput& input,
    hkConstraintOutput& output)
{
    hkBuildAngularRow(*(hkAngularRow*)output.m_rows, info.m_axis, input);
    hkAddAngularMotorSchema(info, input, output);
}

// hkAddLinearMotor
void hkAddLinearMotor(const hkLinearMotorInfo& info, const hkConstraintInput& input,
    hkConstraintOutput& output)
{
    hkBuildLinearRow(*(hkLinearRow*)output.m_rows, info.m_axis, info.m_pivot, input);
    hkAddLinearMotorSchema(info, input, output);
}
