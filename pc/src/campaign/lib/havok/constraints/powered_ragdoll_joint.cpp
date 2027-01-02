// powered_ragdoll_joint.cpp -- a limb that motors move
//
// The names of the functions are invented where the class table of the library does not give them.
#include "ragdoll_joint.h"

// Lets the motors go.
hkPoweredRagdollConstraint::~hkPoweredRagdollConstraint()
{
    if (m_twistMotor) {
        m_twistMotor->removeReference();
    }
    if (m_coneMotor) {
        m_coneMotor->removeReference();
    }
    if (m_planeMotor) {
        m_planeMotor->removeReference();
    }
}

// Takes another motor.
void hkPoweredRagdollConstraint::setTwistMotor(hkMotorController* motor)
{
    if (motor) {
        motor->addReference();
    }
    if (m_twistMotor) {
        m_twistMotor->removeReference();
    }
    m_twistMotor = motor;
}

// Takes another motor.
void hkPoweredRagdollConstraint::setConeMotor(hkMotorController* motor)
{
    if (motor) {
        motor->addReference();
    }
    if (m_coneMotor) {
        m_coneMotor->removeReference();
    }
    m_coneMotor = motor;
}

// Takes another motor.
void hkPoweredRagdollConstraint::setPlaneMotor(hkMotorController* motor)
{
    if (motor) {
        motor->addReference();
    }
    if (m_planeMotor) {
        m_planeMotor->removeReference();
    }
    m_planeMotor = motor;
}

// Fills a construction record.
void hkPoweredRagdollConstraint::getCinfo(Cinfo& cinfo) const
{
    hkRagdollConstraint::getCinfo(cinfo);
    cinfo.m_twistMotor = m_twistMotor;
    cinfo.m_coneMotor = m_coneMotor;
    cinfo.m_planeMotor = m_planeMotor;
    cinfo.m_targetFrameAinB = m_targetFrameAinB;
}

// The room that the solver needs.
void hkPoweredRagdollConstraint::getInfo(hkConstraintInfo& info) const
{
    info.m_maxSizeOfJacobians = 0;
    info.m_sizeOfSchemas = 0x84;
    info.m_sizeOfJacobians = 0x150;
    info.m_numSolverResults = 9;
}

// Takes the axes over that the motors shall bring the axes of body A to, as body B sees them.
void hkPoweredRagdollConstraint::setTargetFrameAinB(const hkRotation& frame)
{
    m_targetFrameAinB = frame;
}

// The axes that the motors shall bring the axes of body A to, as body B sees them.
void hkPoweredRagdollConstraint::getTargetFrameAinB(hkRotation& frame) const
{
    frame = m_targetFrameAinB;
}

// Takes the values of a construction record over. The target is the axes of body B unless the record gives one.
void hkPoweredRagdollConstraint::setFromCinfo(const Cinfo& cinfo)
{
    if (cinfo.m_autoComputeTargetFrameB) {
        hkVector4 cross;
        cross.setCross(m_twistAxisInB, m_planeAxisInB);
        m_targetFrameAinB.m_column0 = m_twistAxisInB;
        m_targetFrameAinB.m_column1 = m_planeAxisInB;
        m_targetFrameAinB.m_column2 = cross;
    } else {
        m_targetFrameAinB = cinfo.m_targetFrameAinB;
    }
    if (cinfo.m_twistMotor) {
        cinfo.m_twistMotor->addReference();
    }
    if (m_twistMotor) {
        m_twistMotor->removeReference();
    }
    m_twistMotor = cinfo.m_twistMotor;
    if (cinfo.m_coneMotor) {
        cinfo.m_coneMotor->addReference();
    }
    if (m_coneMotor) {
        m_coneMotor->removeReference();
    }
    m_coneMotor = cinfo.m_coneMotor;
    if (cinfo.m_planeMotor) {
        cinfo.m_planeMotor->addReference();
    }
    if (m_planeMotor) {
        m_planeMotor->removeReference();
    }
    m_planeMotor = cinfo.m_planeMotor;
}

// Takes the turn from body A to body B that the motors shall bring about.
void hkPoweredRagdollConstraint::setTargetRotation(const hkRotation& rotation)
{
    hkRotation basis;
    hkVector4& column1 = basis.m_column1;
    hkVector4& column0 = basis.m_column0;
    const hkVector4& planeAxis = m_planeAxisInA;
    const hkVector4& twistAxis = m_twistAxisInA;
    hkVector4 cross;
    cross.setCross(twistAxis, planeAxis);
    cross.normalize3();
    column0 = twistAxis;
    column1 = planeAxis;
    basis.m_column2 = cross;
    m_targetFrameAinB.setMul(rotation, basis);
}

// Constructor from a construction record.
hkPoweredRagdollConstraint::hkPoweredRagdollConstraint(const Cinfo& cinfo)
    : hkRagdollConstraint(cinfo), m_twistMotor(0), m_coneMotor(0), m_planeMotor(0)
{
    setFromCinfo(cinfo);
}
