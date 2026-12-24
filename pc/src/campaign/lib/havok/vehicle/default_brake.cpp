// default_brake.cpp -- hkDefaultBrake: brakes that block a wheel when the pedal is pressed hard for
// long enough
#include "vehicle.h"

// hkDefaultBrake::update: the braking torque of each wheel, and which wheels are blocked. The name
// is invented.
void hkDefaultBrake::update(const hkVehicleStepInfo& stepInfo)
{
    const hkWheelsComponent* wheels = m_vehicle->m_wheels;
    hkReal brakeInput = m_vehicle->m_driverInput->m_brakeInput;
    hkBool handbrakeInput = m_vehicle->m_driverInput->m_handbrakeInput;
    hkReal invDeltaTime = stepInfo.m_invDeltaTime;
    hkBool isPedalPressedHard = false;

    for (int i = 0; i < m_numWheels; ++i) {
        hkBool isConnected = m_wheelsIsConnectedToHandbrake[i];
        m_wheelsIsFixed[i] = isConnected & handbrakeInput;
        if (brakeInput > m_wheelsMinPedalInputToBlock[i]) {
            isPedalPressedHard = true;
        }

        const hkWheelsComponent::Wheel& wheel = wheels->getWheel(i);
        hkReal radius = wheels->m_wheelsRadius[i];
        // The torque that stops the wheel within this step.
        hkReal impulse = -((radius * wheel.m_spinVelocity) * (invDeltaTime * wheel.m_mass));
        hkReal torque = radius * impulse;
        hkReal maxTorque = brakeInput * m_wheelsMaxBrakingTorque[i];
        if ((hkReal)fabs(torque) > maxTorque) {
            torque = torque > 0.0f ? maxTorque : -maxTorque;
        }
        m_wheelsBrakingTorque[i] = torque;
    }

    if (isPedalPressedHard) {
        if (m_timeUntilBlock <= 0.0f) {
            for (int wheel = 0; wheel < m_numWheels; ++wheel) {
                if (brakeInput > m_wheelsMinPedalInputToBlock[wheel]) {
                    m_wheelsIsFixed[wheel] = true;
                }
            }
        } else {
            m_timeUntilBlock -= stepInfo.m_deltaTime;
        }
    } else {
        m_timeUntilBlock = m_wheelsMinTimeToBlock;
    }
}

// hkDefaultBrake::setMembers: takes the values of a construction record over. The name is invented.
void hkDefaultBrake::setMembers(const Cinfo& cinfo)
{
    m_wheelsMaxBrakingTorque = cinfo.m_wheelsMaxBrakingTorque;
    m_wheelsMinPedalInputToBlock = cinfo.m_wheelsMinPedalInputToBlock;
    m_wheelsIsConnectedToHandbrake = cinfo.m_wheelsIsConnectedToHandbrake;
    m_timeUntilBlock = m_wheelsMinTimeToBlock = cinfo.m_wheelsMinTimeToBlock;
}

// hkDefaultBrake::getCinfo: fills a construction record that makes the same brakes. The name comes
// from the class description.
void hkDefaultBrake::getCinfo(Cinfo& cinfo) const
{
    hkBrakeComponent::getCinfo(cinfo);
    cinfo.m_wheelsMaxBrakingTorque = m_wheelsMaxBrakingTorque;
    cinfo.m_wheelsMinPedalInputToBlock = m_wheelsMinPedalInputToBlock;
    cinfo.m_wheelsIsConnectedToHandbrake = m_wheelsIsConnectedToHandbrake;
    cinfo.m_wheelsMinTimeToBlock = m_wheelsMinTimeToBlock;
}

// hkDefaultBrake::reinitialize: takes the values of a construction record over. The name is
// invented.
void hkDefaultBrake::reinitialize(const Cinfo& cinfo)
{
    hkBrakeComponent::updateFromCinfo(cinfo);
    setMembers(cinfo);
}

// hkDefaultBrake::hkDefaultBrake: makes the brakes a construction record describes.
hkDefaultBrake::hkDefaultBrake(const Cinfo& cinfo) : hkBrakeComponent(cinfo)
{
    m_wheelsMaxBrakingTorque.setSize(cinfo.m_numWheels);
    m_wheelsMinPedalInputToBlock.setSize(cinfo.m_numWheels);
    m_wheelsIsConnectedToHandbrake.setSize(cinfo.m_numWheels);
    setMembers(cinfo);
}
