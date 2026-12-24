// driver_input_component.cpp -- the driver's wishes, and how an analog stick expresses them
#include "../cinfo_functions.h"
#include "driver_input_component.h"
#include "vehicle_classes.h"

// hkDriverInputComponent::Cinfo::Cinfo: the values a new construction record has, nothing to set.
hkDriverInputComponent::Cinfo::Cinfo()
{
}

// hkDriverInputComponent::getClass: the class description.
const hkClass* hkDriverInputComponent::getClass() const
{
    return &hkDriverInputComponentClass;
}

// hkDriverInputComponent::getCinfo: there is nothing to fill in. The name comes from the class description.
void hkDriverInputComponent::getCinfo(Cinfo&) const
{
}

// hkDriverInputComponent::updateFromCinfo: there is nothing to take over. The name comes from the class description.
void hkDriverInputComponent::updateFromCinfo(const Cinfo&)
{
}

// hkDriverInputComponent::hkDriverInputComponent: a driver who asks for nothing.
hkDriverInputComponent::hkDriverInputComponent(const Cinfo&)
{
    m_acceleratorInput = 0.0f;
    m_brakeInput = 0.0f;
    m_steeringInput = 0.0f;
    m_handbrakeInput = false;
    m_reverseInput = false;
}

// The functions of hkDriverInputComponent in its class description.
template struct hkCinfoFunctionsOf<hkDriverInputComponent>;

// hkDefaultAnalogDriverInput::setMembers: takes the values of a construction record over and computes the second line
// of the steering curve. The name is invented.
void hkDefaultAnalogDriverInput::setMembers(const Cinfo& cinfo)
{
    m_slopeChangePointX = cinfo.m_slopeChangePointX;
    m_deadZone = cinfo.m_deadZone;
    m_initialSlope = cinfo.m_initialSlope;
    m_autoReverse = cinfo.m_autoReverse;
    hkReal reach = m_slopeChangePointX - m_deadZone;
    m_slopeChangePointY = reach * m_initialSlope;
    m_finalSlope = (1.0f - m_slopeChangePointY) / (1.0f - m_deadZone - reach);
}

// hkDefaultAnalogDriverInput::getSteering: the steering wish for the place of the stick, a curve of two lines. The
// name is invented.
hkReal hkDefaultAnalogDriverInput::getSteering() const
{
    hkReal steering = m_stickX;
    hkReal amount = (hkReal)fabs(steering);
    if (amount < m_deadZone) {
        return 0.0f;
    }
    hkReal sign = steering > 0.0f ? 1.0f : -1.0f;
    if (amount < m_slopeChangePointX) {
        return sign * ((amount - m_deadZone) * m_initialSlope);
    }
    return sign * ((amount - m_slopeChangePointX) * m_finalSlope + m_slopeChangePointY);
}

// hkDefaultAnalogDriverInput::getCinfo: fills a construction record that makes the same input. The name comes from the
// class description.
void hkDefaultAnalogDriverInput::getCinfo(Cinfo& cinfo) const
{
    cinfo.m_slopeChangePointX = m_slopeChangePointX;
    cinfo.m_deadZone = m_deadZone;
    cinfo.m_initialSlope = m_initialSlope;
    cinfo.m_autoReverse = m_autoReverse;
}

// hkDefaultAnalogDriverInput::updateFromCinfo: takes the values of a construction record over. The name comes from the
// class description.
void hkDefaultAnalogDriverInput::updateFromCinfo(const Cinfo& cinfo)
{
    setMembers(cinfo);
}

// hkDefaultAnalogDriverInput::reinitialize: the same once more under a second name. The name is invented.
void hkDefaultAnalogDriverInput::reinitialize(const Cinfo& cinfo)
{
    setMembers(cinfo);
}

// hkDefaultAnalogDriverInput::hkDefaultAnalogDriverInput: a stick at rest.
hkDefaultAnalogDriverInput::hkDefaultAnalogDriverInput(const Cinfo& cinfo) : hkDriverInputComponent(cinfo)
{
    m_handbrakePressed = false;
    m_reversePressed = false;
    m_stickX = 0.0f;
    m_stickY = 0.0f;
    setMembers(cinfo);
}
