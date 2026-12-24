// default_engine.cpp -- hkDefaultEngine: an engine whose torque is highest at one speed
#include "../cinfo_functions.h"
#include "vehicle.h"
#include "vehicle_classes.h"

// hkEngineComponent::Cinfo::Cinfo: the values a new construction record has, nothing to set.
hkEngineComponent::Cinfo::Cinfo()
{
}

// hkEngineComponent::getClass: the class description.
const hkClass* hkEngineComponent::getClass() const
{
    return &hkEngineComponentClass;
}

// hkEngineComponent::getCinfo: an engine without members adds nothing to the construction record.
// The name comes from the class description.
void hkEngineComponent::getCinfo(Cinfo&) const
{
}

// hkEngineComponent::updateFromCinfo: an engine without members takes nothing over. The name comes
// from the class description.
void hkEngineComponent::updateFromCinfo(const Cinfo&)
{
}

// hkEngineComponent::hkEngineComponent: an engine at rest.
hkEngineComponent::hkEngineComponent(const Cinfo&)
{
    m_rpm = 0.0f;
    m_outputTorque = 0.0f;
}

// The functions of hkEngineComponent in its class description.
template struct hkCinfoFunctionsOf<hkEngineComponent>;

// hkDefaultEngine::setMembers: takes the values of a construction record over. The name is
// invented.
void hkDefaultEngine::setMembers(const Cinfo& cinfo)
{
    m_minRPM = cinfo.m_minRPM;
    m_optRPM = cinfo.m_optRPM;
    m_maxRPM = cinfo.m_maxRPM;
    m_torque = cinfo.m_torque;
    m_torqueFactorAtMinRPM = cinfo.m_torqueFactorAtMinRPM;
    m_torqueFactorAtMaxRPM = cinfo.m_torqueFactorAtMaxRPM;
    m_resistanceFactorAtMinRPM = cinfo.m_resistanceFactorAtMinRPM;
    m_resistanceFactorAtOptRPM = cinfo.m_resistanceFactorAtOptRPM;
    m_resistanceFactorAtMaxRPM = cinfo.m_resistanceFactorAtMaxRPM;
    m_clutchSlipRPM = cinfo.m_clutchSlipRPM;
}

// hkDefaultEngine::reinitialize: takes the values of a construction record over. The name is
// invented.
void hkDefaultEngine::reinitialize(const Cinfo& cinfo)
{
    setMembers(cinfo);
}

// hkDefaultEngine::getRPM: the speed of the engine; below the lowest speed the clutch slips. The
// name is invented.
hkReal hkDefaultEngine::getRPM() const
{
    hkReal rpm = m_vehicle->m_transmission->m_rpm;
    if (rpm < m_minRPM) {
        hkReal slip = m_vehicle->m_driverInput->m_acceleratorInput * m_clutchSlipRPM;
        hkReal half = m_minRPM * 0.5f;
        if (rpm < half) {
            return slip + m_minRPM;
        }
        slip = slip * (rpm - half) / (m_minRPM - half);
        slip += m_minRPM;
        return slip;
    }
    return rpm;
}

// hkDefaultEngine::getTorque: the torque at the present speed, less the resistance of the engine.
// The name is invented.
hkReal hkDefaultEngine::getTorque() const
{
    hkReal accelerator = m_vehicle->m_driverInput->m_acceleratorInput;
    hkReal difference = m_rpm - m_optRPM;
    hkReal torque;
    hkReal resistance;
    if (difference < 0.0f) {
        hkReal invRange = 1.0f / (m_minRPM - m_optRPM);
        resistance = ((m_resistanceFactorAtMinRPM
                       - m_resistanceFactorAtOptRPM) * invRange * difference
            + m_resistanceFactorAtOptRPM) * m_torque;
        torque = ((m_torqueFactorAtMinRPM - 1.0f) * invRange * invRange * difference * difference
                  + 1.0f) * m_torque;
        hkReal transmissionRPM = m_vehicle->m_transmission->m_rpm;
        if (transmissionRPM < m_minRPM) {
            resistance = transmissionRPM / m_minRPM;
        }
    } else if (m_rpm < m_maxRPM) {
        hkReal invRange = 1.0f / (m_maxRPM - m_optRPM);
        resistance = ((m_resistanceFactorAtMaxRPM
                       - m_resistanceFactorAtOptRPM) * invRange * difference
            + m_resistanceFactorAtOptRPM) * m_torque;
        torque = ((m_torqueFactorAtMaxRPM - 1.0f) * invRange * invRange * difference * difference
                  + 1.0f) * m_torque;
    } else {
        torque = 0.0f;
        resistance = m_resistanceFactorAtMaxRPM * m_torque;
    }
    torque *= accelerator;
    torque -= resistance;
    return torque;
}

// hkDefaultEngine::hkDefaultEngine: makes the engine a construction record describes.
hkDefaultEngine::hkDefaultEngine(const Cinfo& cinfo) : hkEngineComponent(cinfo)
{
    setMembers(cinfo);
}
