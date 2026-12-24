// wheels_component.cpp -- the radius, width, friction and axle of each wheel of a vehicle
#include "wheels_component.h"

// hkWheelsComponent::setMembers: takes the values of a construction record over and counts the wheels of each axle. The
// name is invented.
void hkWheelsComponent::setMembers(const Cinfo& cinfo)
{
    m_wheelCollisionFilterInfo = cinfo.m_wheelCollisionFilterInfo;
    m_numWheels = cinfo.m_wheelsRadius.getSize();
    m_wheels.setSize(m_numWheels, Wheel());
    m_wheelsRadius = cinfo.m_wheelsRadius;
    m_wheelsWidth = cinfo.m_wheelsWidth;
    m_wheelsFriction = cinfo.m_wheelsFriction;
    m_wheelsViscosityFriction = cinfo.m_wheelsViscosityFriction;
    m_wheelsMaxFriction = cinfo.m_wheelsMaxFriction;
    m_wheelsAxle = cinfo.m_wheelsAxle;
    m_wheelsForceFeedbackMultiplier = cinfo.m_wheelsForceFeedbackMultiplier;
    for (int wheel = 0; wheel < m_numWheels; ++wheel) {
        m_wheels[wheel].m_mass = cinfo.m_wheelsMass[wheel];
    }

    int numAxles = 0;
    for (int i = 0; i < m_wheelsAxle.getSize(); ++i) {
        if (m_wheelsAxle[i] + 1 > numAxles) {
            numAxles = m_wheelsAxle[i] + 1;
        }
    }
    if (numAxles > m_numWheelsPerAxle.getSize()) {
        m_numWheelsPerAxle.setSize(numAxles);
    }
    for (int axle = 0; axle < m_numWheelsPerAxle.getSize(); ++axle) {
        m_numWheelsPerAxle[axle] = 0;
    }
    for (int k = 0; k < m_wheelsAxle.getSize(); ++k) {
        ++m_numWheelsPerAxle[m_wheelsAxle[k]];
    }
    m_numAxles = m_numWheelsPerAxle.getSize();
}

// hkWheelsComponent::getCinfo: fills a construction record that makes the same wheels. The name comes from the
// getCinfoFunc entry of the class description.
void hkWheelsComponent::getCinfo(Cinfo& cinfo) const
{
    cinfo.m_wheelCollisionFilterInfo = m_wheelCollisionFilterInfo;
    cinfo.m_wheelsRadius = m_wheelsRadius;
    cinfo.m_wheelsWidth = m_wheelsWidth;
    cinfo.m_wheelsFriction = m_wheelsFriction;
    cinfo.m_wheelsViscosityFriction = m_wheelsViscosityFriction;
    cinfo.m_wheelsMaxFriction = m_wheelsMaxFriction;
    cinfo.m_wheelsForceFeedbackMultiplier = m_wheelsForceFeedbackMultiplier;
    cinfo.m_wheelsAxle.setSize(m_numWheels);
    cinfo.m_wheelsMass.setSize(m_numWheels);
    for (int wheel = 0; wheel < m_numWheels; ++wheel) {
        cinfo.m_wheelsAxle[wheel] = m_wheelsAxle[wheel];
        cinfo.m_wheelsMass[wheel] = m_wheels[wheel].m_mass;
    }
}

// hkWheelsComponent::updateFromCinfo: takes the values of a construction record over. The name comes from the
// updateFromCinfoFunc entry of the class description.
void hkWheelsComponent::updateFromCinfo(const Cinfo& cinfo)
{
    setMembers(cinfo);
}

// hkWheelsComponent::reinitialize: the same once more under a second name. The name is invented.
void hkWheelsComponent::reinitialize(const Cinfo& cinfo)
{
    setMembers(cinfo);
}

// hkWheelsComponent::hkWheelsComponent: makes the wheels a construction record describes.
hkWheelsComponent::hkWheelsComponent(const Cinfo& cinfo)
{
    setMembers(cinfo);
}

// hkDefaultWheels::getCinfo: the wheels add nothing to the base class. The name comes from the class description.
void hkDefaultWheels::getCinfo(Cinfo& cinfo) const
{
    hkWheelsComponent::getCinfo(cinfo);
}

// hkDefaultWheels::updateFromCinfo: the wheels add nothing to the base class. The name comes from the class
// description.
void hkDefaultWheels::updateFromCinfo(const Cinfo& cinfo)
{
    hkWheelsComponent::updateFromCinfo(cinfo);
}

// hkDefaultWheels::reinitialize: the same once more under a second name. The name is invented.
void hkDefaultWheels::reinitialize(const Cinfo& cinfo)
{
    hkWheelsComponent::updateFromCinfo(cinfo);
}

// hkDefaultWheels::hkDefaultWheels: makes the wheels a construction record describes.
hkDefaultWheels::hkDefaultWheels(const Cinfo& cinfo) : hkWheelsComponent(cinfo)
{
}
