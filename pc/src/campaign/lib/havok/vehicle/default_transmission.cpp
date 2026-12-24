// default_transmission.cpp -- hkDefaultTransmission: an automatic gearbox
#include "vehicle.h"

// hkDefaultTransmission::getCurrentRatio: the ratio of the gear in use. The name is invented.
hkReal hkDefaultTransmission::getCurrentRatio() const
{
    hkReal gearRatio = m_isReversing ? -m_reverseGearRatio : m_gearsRatio[m_currentGear];
    return gearRatio * m_primaryTransmissionRatio;
}

// hkDefaultTransmission::getMainTorque: the torque of the engine after the gears, or none while the
// clutch waits. The name is invented.
hkReal hkDefaultTransmission::getMainTorque() const
{
    if (m_isClutchDelayed) {
        return 0.0f;
    }
    hkReal torque = m_vehicle->m_engine->m_outputTorque;
    return torque * getCurrentRatio();
}

// hkDefaultTransmission::changeGear: changes up or down when the engine turns too fast or too
// slowly. The name is invented.
void hkDefaultTransmission::changeGear()
{
    hkReal time = m_vehicle->m_time;
    if (m_isClutchDelayed && time - m_clutchDelayStart > m_clutchDelayTime) {
        m_isClutchDelayed = false;
    }
    if (!m_isReversing) {
        if (m_rpm < m_downshiftRPM && m_currentGear > 0) {
            --m_currentGear;
            m_clutchDelayStart = time;
            m_isClutchDelayed = true;
        }
        if (m_rpm > m_upshiftRPM && m_currentGear + 1 < m_gearsRatio.getSize()) {
            ++m_currentGear;
            m_clutchDelayStart = time;
            m_isClutchDelayed = true;
        }
    }
}

// hkDefaultTransmission::isReversing: the driver wants to go back and the first gear is in. The
// name is invented.
hkBool hkDefaultTransmission::isReversing() const
{
    if (!m_vehicle->m_driverInput->m_reverseInput) {
        return false;
    }
    if (m_currentGear > 0) {
        return false;
    }
    return true;
}

// hkDefaultTransmission::getRPM: how fast the wheels turn the engine. The name is invented.
hkReal hkDefaultTransmission::getRPM() const
{
    const hkWheelsComponent* wheels = m_vehicle->m_wheels;
    // Turns radians per second into revolutions per minute.
    const hkReal revolutionsPerMinute = 9.549296379f;
    hkReal rpm = 0.0f;
    for (int i = 0; i < wheels->m_numWheels; ++i) {
        hkReal wheelRPM = wheels->getWheel(i).m_spinVelocity * revolutionsPerMinute;
        rpm += wheelRPM * m_wheelsTorqueRatio[i];
    }
    return rpm * getCurrentRatio();
}

// hkDefaultTransmission::setMembers: takes the values of a construction record over. The name is
// invented.
void hkDefaultTransmission::setMembers(const Cinfo& cinfo)
{
    m_downshiftRPM = cinfo.m_downshiftRPM;
    m_upshiftRPM = cinfo.m_upshiftRPM;
    m_primaryTransmissionRatio = cinfo.m_primaryTransmissionRatio;
    m_clutchDelayTime = cinfo.m_clutchDelayTime;
    m_reverseGearRatio = cinfo.m_reverseGearRatio;
    m_gearsRatio = cinfo.m_gearsRatio;
    m_wheelsTorqueRatio = cinfo.m_wheelsTorqueRatio;
}

// hkDefaultTransmission::getCinfo: fills a construction record that makes the same gearbox. The
// name comes from the class description.
void hkDefaultTransmission::getCinfo(Cinfo& cinfo) const
{
    hkTransmissionComponent::getCinfo(cinfo);
    cinfo.m_downshiftRPM = m_downshiftRPM;
    cinfo.m_upshiftRPM = m_upshiftRPM;
    cinfo.m_primaryTransmissionRatio = m_primaryTransmissionRatio;
    cinfo.m_clutchDelayTime = m_clutchDelayTime;
    cinfo.m_reverseGearRatio = m_reverseGearRatio;
    cinfo.m_gearsRatio = m_gearsRatio;
    cinfo.m_wheelsTorqueRatio = m_wheelsTorqueRatio;
}

// hkDefaultTransmission::reinitialize: takes the values of a construction record over. The name is
// invented.
void hkDefaultTransmission::reinitialize(const Cinfo& cinfo)
{
    hkTransmissionComponent::updateFromCinfo(cinfo);
    setMembers(cinfo);
}

// hkDefaultTransmission::update: chooses the gear and shares the torque of the engine among the
// wheels. The name is invented.
void hkDefaultTransmission::update(const hkVehicleStepInfo&)
{
    m_isReversing = isReversing();
    m_mainTorque = getMainTorque();
    m_rpm = getRPM();
    for (int i = 0; i < m_wheelsTorqueRatio.getSize(); ++i) {
        m_wheelsTorque[i] = m_mainTorque * m_wheelsTorqueRatio[i];
    }
    changeGear();
}

// hkDefaultTransmission::hkDefaultTransmission: makes the gearbox a construction record describes.
hkDefaultTransmission::hkDefaultTransmission(const Cinfo& cinfo) : hkTransmissionComponent(cinfo)
{
    m_isReversing = false;
    m_currentGear = 0;
    m_clutchDelayStart = -1.0f;
    m_isClutchDelayed = false;
    setMembers(cinfo);
}
