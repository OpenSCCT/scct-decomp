// motors.cpp -- the motors that the library brings along for powered joints
//
// The names of the functions are invented.
#include "../hk_math.h"
#include "motors.h"

// Takes the values of a construction record.
void hkVelocityMotor::updateFromCinfo(const Cinfo& cinfo)
{
    m_velocityTarget = cinfo.m_velocityTarget;
    m_maxForce = cinfo.m_maxForce;
}

// Fills a construction record.
void hkVelocityMotor::getCinfo(Cinfo& cinfo) const
{
    cinfo.m_velocityTarget = m_velocityTarget;
    cinfo.m_maxForce = m_maxForce;
}

// Asks for the speed and pushes in its direction only.
void hkVelocityMotor::calcForces(const hkMotorInput& input, hkMotorOutput& output)
{
    output.m_targetVelocity = input.m_timeStepFactor * m_velocityTarget;
    if (m_velocityTarget > 0.0f) {
        output.m_minForce = m_maxForce;
        output.m_maxForce = 0.0f;
    } else {
        output.m_minForce = 0.0f;
        output.m_maxForce = m_maxForce;
    }
}

// Constructor from a construction record.
hkVelocityMotor::hkVelocityMotor(const Cinfo& cinfo)
{
    updateFromCinfo(cinfo);
}

// Constructor: a motor with the values of a new construction record.
hkVelocityMotor::hkVelocityMotor()
{
    Cinfo cinfo;
    updateFromCinfo(cinfo);
}

// Takes the values of a construction record.
void hkBlendingMotor::updateFromCinfo(const Cinfo& cinfo)
{
    m_targetPosition = cinfo.m_targetPosition;
    m_invSpringConstant = cinfo.m_invSpringConstant;
    m_maxForce = cinfo.m_maxForce;
    m_damping = cinfo.m_damping;
}

// Fills a construction record.
void hkBlendingMotor::getCinfo(Cinfo& cinfo) const
{
    cinfo.m_targetPosition = m_targetPosition;
    cinfo.m_invSpringConstant = m_invSpringConstant;
    cinfo.m_maxForce = m_maxForce;
    cinfo.m_damping = m_damping;
}

// Asks for the speed of a damped spring with the whole force.
void hkBlendingMotor::calcForces(const hkMotorInput& input, hkMotorOutput& output)
{
    hkReal k = m_invSpringConstant;
    hkReal numerator = -(input.m_position - m_targetPosition) - input.m_velocity * m_damping * k;
    hkReal denominator = (input.m_velocityFactor * input.m_inverseVirtualMass + m_damping) * k + input.m_timeStepFactor;
    hkReal velocity = numerator / denominator;
    output.m_maxForce = output.m_minForce = m_maxForce;
    output.m_targetVelocity = velocity * input.m_timeStepFactor;
}

// Constructor from a construction record.
hkBlendingMotor::hkBlendingMotor(const Cinfo& cinfo)
{
    updateFromCinfo(cinfo);
}

// Constructor: a motor with the values of a new construction record.
hkBlendingMotor::hkBlendingMotor()
{
    Cinfo cinfo;
    updateFromCinfo(cinfo);
}

// Takes the values of a construction record.
void hkStrongestMotor::updateFromCinfo(const Cinfo& cinfo)
{
    m_targetPosition = cinfo.m_targetPosition;
    m_maxForce = cinfo.m_maxForce;
}

// Fills a construction record.
void hkStrongestMotor::getCinfo(Cinfo& cinfo) const
{
    cinfo.m_targetPosition = m_targetPosition;
    cinfo.m_maxForce = m_maxForce;
}

// Asks for the whole way in one step.
void hkStrongestMotor::calcForces(const hkMotorInput& input, hkMotorOutput& output)
{
    output.m_maxForce = output.m_minForce = m_maxForce;
    output.m_targetVelocity = m_targetPosition - input.m_position;
}

// Constructor from a construction record.
hkStrongestMotor::hkStrongestMotor(const Cinfo& cinfo)
{
    updateFromCinfo(cinfo);
}

// Constructor: a motor with the values of a new construction record.
hkStrongestMotor::hkStrongestMotor()
{
    Cinfo cinfo;
    updateFromCinfo(cinfo);
}

// Takes the values of a construction record.
void hkSpringDamperMotor::updateFromCinfo(const Cinfo& cinfo)
{
    m_targetPosition = cinfo.m_targetPosition;
    m_invSpringConstant = cinfo.m_invSpringConstant;
    m_maxForce = cinfo.m_maxForce;
    m_damping = cinfo.m_damping;
}

// Fills a construction record.
void hkSpringDamperMotor::getCinfo(Cinfo& cinfo) const
{
    cinfo.m_targetPosition = m_targetPosition;
    cinfo.m_invSpringConstant = m_invSpringConstant;
    cinfo.m_maxForce = m_maxForce;
    cinfo.m_damping = m_damping;
}

// Asks for the speed of a damped spring and limits the force to what the spring has.
void hkSpringDamperMotor::calcForces(const hkMotorInput& input, hkMotorOutput& output)
{
    hkReal k = m_invSpringConstant;
    // FAKEMATCH: a plain local. Retail keeps the mass in memory and the velocity in a register.
    volatile hkReal mass = input.m_velocityFactor * input.m_inverseVirtualMass;
    hkReal velocity = (-(input.m_position - m_targetPosition) - input.m_velocity * m_damping * k)
        / ((mass + m_damping) * k + input.m_timeStepFactor);
    output.m_minForce = hkMath::fabs(mass * velocity);
    if (output.m_minForce > m_maxForce) {
        output.m_minForce = m_maxForce;
    }
    output.m_maxForce = output.m_minForce;
    output.m_targetVelocity = velocity * input.m_timeStepFactor;
}

// Constructor from a construction record.
hkSpringDamperMotor::hkSpringDamperMotor(const Cinfo& cinfo)
{
    updateFromCinfo(cinfo);
}

// Constructor: a motor with the values of a new construction record.
hkSpringDamperMotor::hkSpringDamperMotor()
{
    Cinfo cinfo;
    updateFromCinfo(cinfo);
}
