// driver_input_component.cpp -- the driver's wishes, and how an analog stick expresses them
#include "../cinfo_functions.h"
#include "vehicle.h"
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

// hkDriverInputComponent::getCinfo: there is nothing to fill in. The name comes from the class
// description.
void hkDriverInputComponent::getCinfo(Cinfo&) const
{
}

// hkDriverInputComponent::updateFromCinfo: there is nothing to take over. The name comes from the
// class description.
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

// hkDefaultAnalogDriverInput::setMembers: takes the values of a construction record over and
// computes the second line of the steering curve. The name is invented.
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

// hkDefaultAnalogDriverInput::getForwardStick: the place of the stick along the direction of
// travel. The name is invented.
inline hkReal hkDefaultAnalogDriverInput::getForwardStick() const
{
    hkBool isReversing = m_vehicle->m_transmission->m_isReversing;
    if (isReversing && m_autoReverse) {
        return -m_stickY;
    }
    return m_stickY;
}

// hkDefaultAnalogDriverInput::getSteering: the steering wish for the place of the stick, a curve of
// two lines. The name is invented.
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

// hkDefaultAnalogDriverInput::getAcceleration: the stick away from the driver. The name is
// invented.
hkReal hkDefaultAnalogDriverInput::getAcceleration() const
{
    hkReal stick = getForwardStick();
    if (stick > 0.0f) {
        return 0.0f;
    }
    return stick * -1.0f;
}

// hkDefaultAnalogDriverInput::getBraking: the stick towards the driver. The name is invented.
hkReal hkDefaultAnalogDriverInput::getBraking() const
{
    hkReal stick = getForwardStick();
    if (stick < 0.0f) {
        return 0.0f;
    }
    return stick;
}

// hkDefaultAnalogDriverInput::getCinfo: fills a construction record that makes the same input. The
// name comes from the class description.
void hkDefaultAnalogDriverInput::getCinfo(Cinfo& cinfo) const
{
    cinfo.m_slopeChangePointX = m_slopeChangePointX;
    cinfo.m_deadZone = m_deadZone;
    cinfo.m_initialSlope = m_initialSlope;
    cinfo.m_autoReverse = m_autoReverse;
}

// hkDefaultAnalogDriverInput::updateFromCinfo: takes the values of a construction record over. The
// name comes from the class description.
void hkDefaultAnalogDriverInput::updateFromCinfo(const Cinfo& cinfo)
{
    setMembers(cinfo);
}

// hkDefaultAnalogDriverInput::reinitialize: the same once more under a second name. The name is
// invented.
void hkDefaultAnalogDriverInput::reinitialize(const Cinfo& cinfo)
{
    setMembers(cinfo);
}

// hkDefaultAnalogDriverInput::hkDefaultAnalogDriverInput: a stick at rest.
hkDefaultAnalogDriverInput::hkDefaultAnalogDriverInput(const Cinfo& cinfo)
    : hkDriverInputComponent(cinfo)
{
    m_handbrakePressed = false;
    m_reversePressed = false;
    m_stickX = 0.0f;
    m_stickY = 0.0f;
    setMembers(cinfo);
}

// hkDefaultAnalogDriverInput::getReverse: whether the driver wants to go backwards. With the
// automatic reverse gear a stick towards the driver says so once the vehicle stands or already
// rolls backwards. The name is invented.
hkBool hkDefaultAnalogDriverInput::getReverse() const
{
    if (!m_autoReverse) {
        return m_reversePressed;
    }
    const hkHavokVehicle* vehicle = m_vehicle;
    const hkMotion* motion = vehicle->m_chassisMotionState->m_motion;
    hkBool isReversing = vehicle->m_transmission->m_isReversing;
    hkReal speed = motion->m_linearVelocity.length3();
    // 5 kilometres per hour.
    hkBool isSlow = speed < 5.0f / 3.6f;
    hkBool wantsReverse = m_stickY > 0.1f;
    if (wantsReverse) {
        // The smallest speed that has a direction.
        if (speed > 1.1920929e-7f) {
            hkVector4 direction = motion->m_linearVelocity;
            hkVector4 axis = vehicle->m_chassis->m_forwardAxis;
            hkVector4 forward;
            hkTransform transform;
            transform.set(motion->m_state.m_transform);
            forward.setRotatedInline(transform.m_rotation, axis);
            direction.normalize3();
            forward.normalize3();
            if (direction.dot3(forward) < 1.1920929e-7f) {
                return true;
            }
        }
    }
    if (isReversing) {
        if (isSlow) {
            return wantsReverse;
        }
        return true;
    }
    if (isSlow && wantsReverse) {
        return true;
    }
    return false;
}

// hkDefaultAnalogDriverInput::update: turns the stick and the buttons into what the driver wants.
void hkDefaultAnalogDriverInput::update(const hkVehicleStepInfo&)
{
    m_acceleratorInput = getAcceleration();
    m_brakeInput = getBraking();
    m_steeringInput = getSteering();
    m_handbrakeInput = m_handbrakePressed;
    m_reverseInput = getReverse();
}
