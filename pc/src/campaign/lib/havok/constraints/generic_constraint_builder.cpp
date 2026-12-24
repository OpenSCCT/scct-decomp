// generic_constraint_builder.cpp -- writes the commands of a generic constraint
//
// The names of the functions are invented.
#include "../rigid_body.h"
#include "generic_constraint.h"
#include "motor_controller.h"

// Starts with a constraint that has no commands yet.
void hkGenericConstraintBuilder::begin(hkGenericConstraint* constraint)
{
    m_scheme = constraint->getScheme();
    m_constraint = constraint;
    m_numOpenLimits = 0;
    unk_0c = 0;
    m_hasLinearAxisA[0] = false;
    m_hasLinearAxisA[1] = false;
    m_hasLinearAxisA[2] = false;
    m_hasLinearAxisB[0] = false;
    m_hasLinearAxisB[1] = false;
    m_hasLinearAxisB[2] = false;
    m_hasPivotA = false;
    m_hasPivotB = false;
    m_hasBasisA = false;
    m_hasBasisB = false;
}

// One of the three axes along which the first body moves.
int hkGenericConstraintBuilder::setLinearAxisA(const hkVector4& axis, int index)
{
    addCommand(hkGenericConstraintScheme::COMMAND_SET_LINEAR_AXIS_A);
    addCommand(index);
    int place = m_scheme->m_data.getSize();
    m_scheme->m_data.expandOne() = axis;
    m_hasLinearAxisA[index] = true;
    return place;
}

// One of the three axes along which the second body moves.
int hkGenericConstraintBuilder::setLinearAxisB(const hkVector4& axis, int index)
{
    addCommand(hkGenericConstraintScheme::COMMAND_SET_LINEAR_AXIS_B);
    addCommand(index);
    int place = m_scheme->m_data.getSize();
    m_scheme->m_data.expandOne() = axis;
    m_hasLinearAxisB[index] = true;
    return place;
}

// An axis for both bodies.
int hkGenericConstraintBuilder::setLinearAxis(const hkVector4& axis, int index)
{
    addCommand(hkGenericConstraintScheme::COMMAND_SET_LINEAR_AXIS);
    addCommand(index);
    int place = m_scheme->m_data.getSize();
    m_scheme->m_data.expandOne() = axis;
    m_hasLinearAxisA[index] = true;
    m_hasLinearAxisB[index] = true;
    return place;
}

// No movement along an axis.
void hkGenericConstraintBuilder::constrainLinear(int index)
{
    addCommand(hkGenericConstraintScheme::COMMAND_CONSTRAIN_LINEAR);
    addCommand(index);
    m_scheme->m_info.add(4, 0x30, 1);
    m_scheme->m_results.expandOne();
}

// The axes about which the first body turns.
int hkGenericConstraintBuilder::setAngularBasisA(const hkRotation& basis)
{
    addCommand(hkGenericConstraintScheme::COMMAND_SET_ANGULAR_BASIS_A);
    int place = m_scheme->m_data.getSize();
    m_scheme->m_data.expandOne() = basis.m_column0;
    m_scheme->m_data.expandOne() = basis.m_column1;
    m_scheme->m_data.expandOne() = basis.m_column2;
    m_hasBasisA = true;
    return place;
}

// The axes about which the second body turns.
int hkGenericConstraintBuilder::setAngularBasisB(const hkRotation& basis)
{
    addCommand(hkGenericConstraintScheme::COMMAND_SET_ANGULAR_BASIS_B);
    int place = m_scheme->m_data.getSize();
    m_scheme->m_data.expandOne() = basis.m_column0;
    m_scheme->m_data.expandOne() = basis.m_column1;
    m_scheme->m_data.expandOne() = basis.m_column2;
    m_hasBasisB = true;
    return place;
}

// The first body turns about its own axes.
void hkGenericConstraintBuilder::setIdentityBasisA()
{
    addCommand(hkGenericConstraintScheme::COMMAND_SET_IDENTITY_BASIS_A);
    m_hasBasisA = true;
}

// The second body turns about its own axes.
void hkGenericConstraintBuilder::setIdentityBasisB()
{
    addCommand(hkGenericConstraintScheme::COMMAND_SET_IDENTITY_BASIS_B);
    m_hasBasisB = true;
}

// The point of the first body that the constraint holds.
int hkGenericConstraintBuilder::setPivotA(const hkVector4& pivot)
{
    addCommand(hkGenericConstraintScheme::COMMAND_SET_PIVOT_A);
    int place = m_scheme->m_data.getSize();
    m_scheme->m_data.expandOne() = pivot;
    m_hasPivotA = true;
    return place;
}

// The point of the second body that the constraint holds.
int hkGenericConstraintBuilder::setPivotB(const hkVector4& pivot)
{
    addCommand(hkGenericConstraintScheme::COMMAND_SET_PIVOT_B);
    int place = m_scheme->m_data.getSize();
    m_scheme->m_data.expandOne() = pivot;
    m_hasPivotB = true;
    return place;
}

// Both points, which lie at one place of the world now.
int hkGenericConstraintBuilder::setPivotInWorld(const hkVector4& pivot)
{
    hkEntity* bodyA = m_constraint->getBodyA();
    hkEntity* bodyB = m_constraint->getBodyB();
    hkVector4 pivotA;
    hkVector4 pivotB;
    pivotA.setInverseTransformed(bodyA->getTransform(), pivot);
    pivotB.setInverseTransformed(bodyB->getTransform(), pivot);
    int place = setPivotA(pivotA);
    setPivotB(pivotB);
    m_hasPivotA = true;
    m_hasPivotB = true;
    return place;
}

// The way that is free along an axis.
int hkGenericConstraintBuilder::setLinearLimit(unsigned char axis, hkReal minimum, hkReal maximum)
{
    addCommand(hkGenericConstraintScheme::COMMAND_LINEAR_LIMIT);
    addCommand(axis);
    hkVector4 data(minimum, maximum, 0.0f);
    int place = m_scheme->m_data.getSize();
    m_scheme->m_data.expandOne() = data;
    m_scheme->m_info.add(12, 0x30, 1);
    m_scheme->m_results.expandOne();
    return place;
}

// The angles that are free about an axis.
int hkGenericConstraintBuilder::setAngularLimit(unsigned char axis, hkReal minimum, hkReal maximum)
{
    addCommand(hkGenericConstraintScheme::COMMAND_ANGULAR_LIMIT);
    addCommand(axis);
    hkVector4 data(minimum, maximum, 0.0f);
    int place = m_scheme->m_data.getSize();
    m_scheme->m_data.expandOne() = data;
    m_scheme->m_info.add(16, 0x20, 1);
    m_scheme->m_results.expandOne();
    return place;
}

// The axis stays in a cone.
int hkGenericConstraintBuilder::setConeLimit(unsigned char axis, hkReal angle)
{
    addCommand(hkGenericConstraintScheme::COMMAND_CONE_LIMIT);
    addCommand(axis);
    hkVector4 data((hkReal)cos(angle), 100.0f, 0.0f);
    int place = m_scheme->m_data.getSize();
    m_scheme->m_data.expandOne() = data;
    m_scheme->m_info.add(16, 0x20, 1);
    m_scheme->m_results.expandOne();
    return place;
}

// The angle between two axes.
int hkGenericConstraintBuilder::setTwistLimit(unsigned char twistAxis, unsigned char planeAxis,
    hkReal minimum, hkReal maximum)
{
    addCommand(hkGenericConstraintScheme::COMMAND_TWIST_LIMIT);
    addCommand(twistAxis);
    addCommand(planeAxis);
    hkVector4 data((hkReal)sin(minimum), (hkReal)sin(maximum), 0.0f);
    int place = m_scheme->m_data.getSize();
    m_scheme->m_data.expandOne() = data;
    m_scheme->m_info.add(16, 0x20, 1);
    m_scheme->m_results.expandOne();
    return place;
}

// A motor that turns the bodies about an axis.
int hkGenericConstraintBuilder::setAngularMotor(unsigned char axis, hkMotorController* motor)
{
    addCommand(hkGenericConstraintScheme::COMMAND_ANGULAR_MOTOR);
    addCommand(axis);
    int place = m_scheme->m_data.getSize();
    hkVector4 data((hkReal)m_scheme->m_motors.getSize(), 0.0f, 0.0f);
    motor->addReference();
    m_scheme->m_data.expandOne() = data;
    m_scheme->m_motors.pushBack(motor);
    m_scheme->m_info.add(16, 0x20, 1);
    m_scheme->m_results.expandOne();
    return place;
}

// A motor that moves the bodies along an axis.
int hkGenericConstraintBuilder::setLinearMotor(unsigned char axis, hkMotorController* motor)
{
    addCommand(hkGenericConstraintScheme::COMMAND_LINEAR_MOTOR);
    addCommand(axis);
    int place = m_scheme->m_data.getSize();
    hkVector4 data((hkReal)m_scheme->m_motors.getSize(), 0.0f, 0.0f);
    motor->addReference();
    m_scheme->m_data.expandOne() = data;
    m_scheme->m_motors.pushBack(motor);
    m_scheme->m_info.add(16, 0x30, 1);
    m_scheme->m_results.expandOne();
    return place;
}

// Friction about an axis.
int hkGenericConstraintBuilder::setAngularFriction(unsigned char axis, hkReal friction)
{
    addCommand(hkGenericConstraintScheme::COMMAND_ANGULAR_FRICTION);
    addCommand(axis);
    hkVector4 data(friction, 0.0f, 0.0f);
    int place = m_scheme->m_data.getSize();
    m_scheme->m_data.expandOne() = data;
    m_scheme->m_info.add(8, 0x20, 1);
    m_scheme->m_results.expandOne();
    return place;
}

// Friction along an axis.
int hkGenericConstraintBuilder::setLinearFriction(unsigned char axis, hkReal friction)
{
    addCommand(hkGenericConstraintScheme::COMMAND_LINEAR_FRICTION);
    addCommand(axis);
    hkVector4 data(friction, 0.0f, 0.0f);
    int place = m_scheme->m_data.getSize();
    m_scheme->m_data.expandOne() = data;
    m_scheme->m_info.add(8, 0x30, 1);
    m_scheme->m_results.expandOne();
    return place;
}

// The rows up to the end give way when the force leaves these limits.
int hkGenericConstraintBuilder::beginLimit(hkReal minimum, hkReal maximum)
{
    ++m_numOpenLimits;
    addCommand(hkGenericConstraintScheme::COMMAND_BEGIN_LIMIT);
    hkVector4 data(minimum, maximum, 0.0f);
    int place = m_scheme->m_data.getSize();
    m_scheme->m_data.expandOne() = data;
    m_scheme->m_info.add(12, 0x30, 1);
    return place;
}

// The end of such rows.
void hkGenericConstraintBuilder::endLimit()
{
    --m_numOpenLimits;
    addCommand(hkGenericConstraintScheme::COMMAND_END_LIMIT);
    m_scheme->m_info.add(4, 0x30, 1);
}

// Lets an object change the state of the commands.
void hkGenericConstraintBuilder::modify(hkConstraintModifier* modifier, int index)
{
    addCommand(hkGenericConstraintScheme::COMMAND_MODIFY);
    m_scheme->m_modifiers.pushBack(modifier);
    addCommand(index);
}

// Takes a value from an object.
void hkGenericConstraintBuilder::getValue(hkConstraintModifier* modifier, int index)
{
    addCommand(hkGenericConstraintScheme::COMMAND_GET_VALUE);
    m_scheme->m_modifiers.pushBack(modifier);
    addCommand(index);
}

// The last command.
void hkGenericConstraintBuilder::end()
{
    addCommand(hkGenericConstraintScheme::COMMAND_END);
    for (int i = 0; i < m_scheme->m_results.getSize(); ++i) {
        m_scheme->m_results[i].clear();
    }
}

// No movement at all.
void hkGenericConstraintBuilder::constrainAllLinear()
{
    addCommand(hkGenericConstraintScheme::COMMAND_CONSTRAIN_ALL_LINEAR);
    m_scheme->m_info.add(4, 0x30, 1);
    m_scheme->m_info.add(4, 0x30, 1);
    m_scheme->m_info.add(4, 0x30, 1);
    m_scheme->m_results.expandBy(3);
}

// The bodies turn about one axis only.
void hkGenericConstraintBuilder::constrainToAngular(int index)
{
    addCommand(hkGenericConstraintScheme::COMMAND_CONSTRAIN_TO_ANGULAR);
    addCommand(index);
    m_scheme->m_info.add(4, 0x20, 1);
    m_scheme->m_info.add(4, 0x20, 1);
    m_scheme->m_results.expandBy(2);
}

// No turning at all.
void hkGenericConstraintBuilder::constrainAllAngular()
{
    addCommand(hkGenericConstraintScheme::COMMAND_CONSTRAIN_ALL_ANGULAR);
    m_scheme->m_info.add(4, 0x20, 1);
    m_scheme->m_info.add(4, 0x20, 1);
    m_scheme->m_info.add(4, 0x20, 1);
    m_scheme->m_results.expandBy(3);
}
