// motor_descriptions.cpp -- what the library knows about its motor classes
//
// Each class hands five functions and a list of members to its description. The names of the members are the
// library's.
#include "../cinfo_functions.h"
#include "motors.h"

// Constructor of the construction record: a motor that does nothing.
hkVelocityMotor::Cinfo::Cinfo()
{
    m_velocityTarget = 0.0f;
    m_maxForce = 0.0f;
}

// Returns the description of the class.
const hkClass* hkVelocityMotor::getClass() const
{
    return &s_class;
}

// Constructor of the construction record: a motor that does nothing.
hkStrongestMotor::Cinfo::Cinfo()
{
    m_targetPosition = 0.0f;
    m_maxForce = 0.0f;
}

// Returns the description of the class.
const hkClass* hkStrongestMotor::getClass() const
{
    return &s_class;
}

// Constructor of the construction record: a motor that does nothing.
hkSpringDamperMotor::Cinfo::Cinfo()
{
    m_targetPosition = 0.0f;
    m_invSpringConstant = 0.0f;
    m_maxForce = 0.0f;
    m_damping = 0.0f;
}

// Returns the description of the class.
const hkClass* hkSpringDamperMotor::getClass() const
{
    return &s_class;
}

// Constructor of the construction record: a motor that does nothing.
hkBlendingMotor::Cinfo::Cinfo()
{
    m_targetPosition = 0.0f;
    m_invSpringConstant = 0.0f;
    m_maxForce = 0.0f;
    m_damping = 0.0f;
}

// Returns the description of the class.
const hkClass* hkBlendingMotor::getClass() const
{
    return &s_class;
}

template struct hkCinfoFunctionsOf<hkVelocityMotor>;
template struct hkCinfoFunctionsOf<hkStrongestMotor>;
template struct hkCinfoFunctionsOf<hkSpringDamperMotor>;
template struct hkCinfoFunctionsOf<hkBlendingMotor>;
