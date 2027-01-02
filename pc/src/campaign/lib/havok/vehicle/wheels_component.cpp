// wheels_component.cpp -- the radius, width, friction and axle of each wheel of a vehicle
#include "../rigid_body.h"
#include "suspension_component.h"
#include "wheels_component.h"

// hkWheelsComponent::getWheelTransform: where a wheel is and how it is turned. The name is
// invented.
void hkWheelsComponent::getWheelTransform(const hkRigidBody* chassis,
                                          const hkSuspensionComponent* suspension, int wheel,
                                          hkVector4& position, hkQuaternion& rotation) const
{
    const Wheel& state = m_wheels[wheel];
    hkQuaternion spin(state.m_spinAxisCS, -state.m_spinAngle);
    hkQuaternion steered;
    steered.setMul(chassis->m_motion->m_rotation, state.m_steeringRotation);
    rotation.setMul(steered, spin);
    hkReal length = state.m_suspensionLength;
    if (0.0f > length) {
        length = 0.0f;
    }
    const hkVector4& hardpoint = suspension->m_wheelsHardpointCS[wheel];
    const hkTransform& body = chassis->m_motion->m_state.m_transform;
    hkReal px = hardpoint.x;
    hkReal py = hardpoint.y;
    hkReal pz = hardpoint.z;
    position.x = px * body.m_rotation.m_column0.x
                 + py * body.m_rotation.m_column1.x
                 + pz * body.m_rotation.m_column2.x + body.m_translation.x;
    position.y = px * body.m_rotation.m_column0.y
                 + py * body.m_rotation.m_column1.y
                 + pz * body.m_rotation.m_column2.y + body.m_translation.y;
    position.z = px * body.m_rotation.m_column0.z
                 + py * body.m_rotation.m_column1.z
                 + pz * body.m_rotation.m_column2.z + body.m_translation.z;
    position(3) = 0.0f;

    for (int i = 0; i < 4; ++i) {
        position(i) += length * state.m_suspensionDirection(i);
    }
}

// hkWheelsComponent::setMembers: takes the values of a construction record over and counts the
// wheels of each axle. The name is invented.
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

// hkWheelsComponent::getCinfo: fills a construction record that makes the same wheels. The name
// comes from the getCinfoFunc entry of the class description.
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

// hkWheelsComponent::updateFromCinfo: takes the values of a construction record over. The name
// comes from the updateFromCinfoFunc entry of the class description.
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

// hkDefaultWheels::getCinfo: the wheels add nothing to the base class. The name comes from the
// class description.
void hkDefaultWheels::getCinfo(Cinfo& cinfo) const
{
    hkWheelsComponent::getCinfo(cinfo);
}

// hkDefaultWheels::updateFromCinfo: the wheels add nothing to the base class. The name comes from
// the class description.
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
