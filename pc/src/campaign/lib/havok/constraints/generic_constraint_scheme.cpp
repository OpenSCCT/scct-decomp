// generic_constraint_scheme.cpp -- a generic constraint obeys its commands
//
// The names in this file are invented.
#include "generic_constraint.h"

// The angle about the common axis of two axes from one direction to another, and that axis.
void hkCalcTwist(const hkVector4& axisA, const hkVector4& axisB, const hkVector4& directionA,
    const hkVector4& directionB, hkVector4& axis, hkReal& angle); // 0x56d320

#define HK_PI 3.14159274f

// The angle about an axis from one basis to the other.
hkReal __fastcall getAngle(int axis, const hkGenericConstraintState& state); // 0x71aac0

// The axis after an axis. The one after that follows it.
static const int followingAxes[] = { 1, 2, 0, 1 };

// hkGenericConstraint::setData
void hkGenericConstraint::setData(int first, int count, const hkVector4* data)
{
    for (int i = first; i < first + count; i++) {
        m_scheme.m_data[i] = *data;
        data++;
    }
}

// hkGenericConstraint::constrainAllLinear
void hkGenericConstraint::constrainAllLinear(int*& command, hkVector4*& data,
    hkGenericConstraintScheme& scheme,
    hkGenericConstraintState& state, const hkConstraintInput& input, hkConstraintOutput& output)
{
    hkLinearInfo info;
    info.m_pivotA = state.m_pivotA;
    info.m_pivotB = state.m_pivotB;
    info.m_axis.setZero();
    info.m_axis(0) = 1.0f;
    hkAddLinear(info, input, output);
    info.m_axis(0) = 0.0f;
    info.m_axis(1) = 1.0f;
    hkAddLinear(info, input, output);
    info.m_axis(1) = 0.0f;
    info.m_axis(2) = 1.0f;
    hkAddLinear(info, input, output);
    state.m_resultIndex += 3;
}

// hkGenericConstraint::constrainLinear
void hkGenericConstraint::constrainLinear(int*& command, hkVector4*& data,
    hkGenericConstraintScheme& scheme,
    hkGenericConstraintState& state, const hkConstraintInput& input, hkConstraintOutput& output)
{
    command++;
    hkLinearInfo info;
    info.m_axis = state.m_linearAxes[*command];
    info.m_pivotA = state.m_pivotA;
    info.m_pivotB = state.m_pivotB;
    hkAddLinear(info, input, output);
    state.m_resultIndex++;
}

// hkGenericConstraint::constrainToAngular
void hkGenericConstraint::constrainToAngular(int*& command, hkVector4*& data,
    hkGenericConstraintScheme& scheme,
    hkGenericConstraintState& state, const hkConstraintInput& input, hkConstraintOutput& output)
{
    command++;
    int axis = *command;
    hkAngularInfo info;
    info.m_axis = state.getAxisA(followingAxes[axis]);
    info.m_perpendicularA = state.getAxisA(followingAxes[axis + 1]);
    info.m_axisB = state.getAxisB(axis);
    hkAddAngular(info, input, output);
    hkVector4 back;
    back.setNeg(info.m_axis);
    info.m_axis = info.m_perpendicularA;
    info.m_perpendicularA = back;
    hkAddAngular(info, input, output);
    state.m_resultIndex += 2;
}

// hkGenericConstraint::constrainAllAngular
void hkGenericConstraint::constrainAllAngular(int*& command, hkVector4*& data,
    hkGenericConstraintScheme& scheme,
    hkGenericConstraintState& state, const hkConstraintInput& input, hkConstraintOutput& output)
{
    hkAngularInfo info;
    info.m_perpendicularA = state.getAxisA(0);
    info.m_axisB = state.getAxisB(1);
    info.m_axis = state.getAxisA(2);
    hkAddAngular(info, input, output);
    hkAngularInfo next;
    next.m_perpendicularA = state.getAxisA(1);
    next.m_axisB = state.getAxisB(2);
    next.m_axis = info.m_perpendicularA;
    hkAddAngular(next, input, output);
    next.m_axisB = state.getAxisB(0);
    next.m_axis = next.m_perpendicularA;
    next.m_perpendicularA = info.m_axis;
    hkAddAngular(next, input, output);
    state.m_resultIndex += 3;
}

// hkGenericConstraint::limitTwist
void hkGenericConstraint::limitTwist(int*& command, hkVector4*& data,
    hkGenericConstraintScheme& scheme,
    hkGenericConstraintState& state, const hkConstraintInput& input, hkConstraintOutput& output)
{
    command++;
    int twistAxis = *command;
    command++;
    int planeAxis = *command;
    hkAngularLimitInfo info;
    hkCalcTwist(state.getAxisA(twistAxis), state.getAxisB(twistAxis), state.getAxisA(planeAxis),
        state.getAxisB(planeAxis), info.m_axis, info.m_position);
    const hkVector4& limits = *data++;
    info.m_minimum = limits(0);
    info.m_maximum = limits(1);
    hkAddAngularLimit(info, input, output);
    state.m_resultIndex++;
}

// hkGenericConstraint::rubAngular
void hkGenericConstraint::rubAngular(int*& command, hkVector4*& data,
    hkGenericConstraintScheme& scheme,
    hkGenericConstraintState& state, const hkConstraintInput& input, hkConstraintOutput& output)
{
    command++;
    hkAngularFrictionInfo info;
    info.m_axes = &state.getAxisA(*command);
    const hkVector4& friction = *data++;
    info.m_maxForce = friction(0);
    info.m_results = &scheme.m_results[state.m_resultIndex];
    info.m_numAxes = 1;
    hkAddAngularFriction(info, input, output);
    state.m_resultIndex++;
}

// hkGenericConstraint::rubLinear
void hkGenericConstraint::rubLinear(int*& command, hkVector4*& data,
    hkGenericConstraintScheme& scheme,
    hkGenericConstraintState& state, const hkConstraintInput& input, hkConstraintOutput& output)
{
    command++;
    hkLinearFrictionInfo info;
    info.m_axis = state.m_linearAxes[*command];
    info.m_pivot.setSub(state.m_pivotA, state.m_pivotB);
    const hkVector4& friction = *data++;
    info.m_maxForce = friction(0);
    info.m_results = &scheme.m_results[state.m_resultIndex];
    hkAddLinearFriction(info, input, output);
    state.m_resultIndex++;
}

// hkGenericConstraint::limitLinear
void hkGenericConstraint::limitLinear(int*& command, hkVector4*& data,
    hkGenericConstraintScheme& scheme,
    hkGenericConstraintState& state, const hkConstraintInput& input, hkConstraintOutput& output)
{
    command++;
    hkLinearLimitInfo info;
    info.m_axis = state.m_linearAxes[*command];
    info.m_pivotA = state.m_pivotA;
    info.m_pivotB = state.m_pivotB;
    const hkVector4& limits = *data++;
    info.m_minimum = limits(0);
    info.m_maximum = limits(1);
    hkAddLinearLimit(info, input, output);
    state.m_resultIndex++;
}

// hkGenericConstraint::limitAngular
void hkGenericConstraint::limitAngular(int*& command, hkVector4*& data,
    hkGenericConstraintScheme& scheme,
    hkGenericConstraintState& state, const hkConstraintInput& input, hkConstraintOutput& output)
{
    command++;
    int axis = *command;
    hkAngularLimitInfo info;
    info.m_axis = state.getAxisA(axis);
    info.m_position = getAngle(axis, state);
    hkVector4& limits = *data++;
    info.m_minimum = limits(0);
    info.m_maximum = limits(1);
    // The last angle is kept behind the limits. The new one does not jump by a whole turn.
    if (info.m_position < 0.0f && limits(2) > 0.0f && limits(2) - info.m_position > HK_PI) {
        info.m_position += 2.0f * HK_PI;
    }
    if (info.m_position > 0.0f && limits(2) < 0.0f && info.m_position - limits(2) > HK_PI) {
        info.m_position -= 2.0f * HK_PI;
    }
    limits(2) = info.m_position;
    hkAddAngularLimit(info, input, output);
    state.m_resultIndex++;
}

// The axis about which one direction bends away from another one, with the sine of the angle as its
// length.
static inline void calcBendAxis(const hkVector4& axisA, const hkVector4& axisB, hkVector4& axis)
{
    axis.setCross(axisA, axisB);
}

// hkGenericConstraint::limitCone
void hkGenericConstraint::limitCone(int*& command, hkVector4*& data,
    hkGenericConstraintScheme& scheme,
    hkGenericConstraintState& state, const hkConstraintInput& input, hkConstraintOutput& output)
{
    command++;
    int axis = *command;
    hkVector4 axisA = state.getAxisA(axis);
    hkVector4 axisB = state.getAxisB(axis);
    hkAngularLimitInfo info;
    calcBendAxis(axisA, axisB, info.m_axis);
    if (info.m_axis.lengthSquared3() < 1.1920929e-7f) {
        return;
    }
    info.m_axis.normalize3();
    info.m_position = axisA.dot3(axisB);
    const hkVector4& limits = *data++;
    info.m_minimum = limits(0);
    info.m_maximum = limits(1);
    hkAddAngularLimit(info, input, output);
    state.m_resultIndex++;
}

// FAKEMATCH: one dot product, that of hkVector4::dot3. The order of driveLinear's code asks for two
// spellings.
static inline hkReal dotProduct(const hkVector4& a, const hkVector4& b)
{
    hkReal productY = a.y * b.y;
    hkReal productZ = a.z * b.z;
    return a.x * b.x + productY + productZ;
}

// hkGenericConstraint::driveLinear
void hkGenericConstraint::driveLinear(int*& command, hkVector4*& data,
    hkGenericConstraintScheme& scheme,
    hkGenericConstraintState& state, const hkConstraintInput& input, hkConstraintOutput& output)
{
    command++;
    int axis = *command;
    const hkVector4& driveData = *data++;
    hkMotorController* motor = scheme.m_motors[(int)driveData(0)];
    hkLinearMotorInfo info;
    info.m_axis = state.m_linearAxes[axis];
    info.m_result = &scheme.m_results[state.m_resultIndex];
    hkReal position = dotProduct(info.m_axis, state.m_pivotA) - dotProduct(info.m_axis,
        state.m_pivotB);
    if (motor) {
        hkReal velocity = m_bodyA->m_motion->m_linearVelocity.dot3(info.m_axis)
            - dotProduct(m_bodyB->m_motion->m_linearVelocity, info.m_axis);
        hkBuildLinearRow(*(hkLinearRow*)output.m_rows, info.m_axis, state.m_pivotB, input);
        hkMotorInput motorInput;
        motorInput.m_inverseVirtualMass = hkGetInverseVirtualMass(*(hkLinearRow*)output.m_rows);
        motorInput.unk_0c = input.unk_10;
        motorInput.m_velocityFactor = input.m_velocityFactor;
        motorInput.unk_14 = info.m_result->unk_00;
        motorInput.m_position = position;
        motorInput.m_velocity = velocity;
        hkMotorOutput motorOutput;
        motor->calcForces(motorInput, motorOutput);
        info.m_maxForce = -motorOutput.m_maxForce;
        info.m_minForce = motorOutput.m_minForce;
        info.m_targetVelocity = motorOutput.m_targetVelocity;
        hkAddLinearMotorSchema(info, input, output);
    }
    state.m_resultIndex++;
}
