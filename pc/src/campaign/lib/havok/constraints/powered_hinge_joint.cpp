// powered_hinge_joint.cpp -- a hinge that a motor turns
//
// The names of the functions are invented where the class table of the library does not give them.
#include "limited_hinge_joint.h"

// Lets the motor go.
hkPoweredHingeConstraint::~hkPoweredHingeConstraint()
{
    if (m_motor) {
        m_motor->removeReference();
    }
}

// Takes the values of a construction record over; the joint starts at the angle 0.
void hkPoweredHingeConstraint::setFromCinfo(const Cinfo& cinfo)
{
    if (cinfo.m_motor) {
        cinfo.m_motor->addReference();
    }
    if (m_motor) {
        m_motor->removeReference();
    }
    m_motor = cinfo.m_motor;
    m_ignoreLimits = cinfo.m_ignoreLimits;
    m_motorActive = cinfo.m_motorActive;
    m_previousAngle = 0.0f;
    m_numTurns = 0.0f;
    needsCallback();
}

// Fills a construction record.
void hkPoweredHingeConstraint::getCinfo(Cinfo& cinfo) const
{
    hkLimitedHingeConstraint::getCinfo(cinfo);
    cinfo.m_motor = m_motor;
    cinfo.m_motorActive = m_motorActive;
    cinfo.m_ignoreLimits = m_ignoreLimits;
}

// Constructor from a construction record.
hkPoweredHingeConstraint::hkPoweredHingeConstraint(const Cinfo& cinfo) : hkLimitedHingeConstraint(cinfo), m_motor(0)
{
    setFromCinfo(cinfo);
}

// The room that the solver needs.
void hkPoweredHingeConstraint::getInfo(hkConstraintInfo& info) const
{
    info.m_maxSizeOfJacobians = 0;
    info.m_sizeOfSchemas = 0x4c;
    info.m_sizeOfJacobians = 0x110;
    info.m_numSolverResults = 7;
}

// Turns a row of vectors.
void hkRotateVectors(const hkRotation& rotation, const hkVector4* in, int count, hkVector4* out)
{
    for (; --count >= 0;) {
        hkVector4& result = *out;
        result.setRotatedInline(rotation, *in);
        ++in;
        ++out;
    }
}
