// chassis_component.cpp -- the axes and the mass of a vehicle's body
#include "chassis_component.h"

// hkChassisComponent::setMembers: takes the values of a construction record over and derives the three axes of the body from
// the coordinate system. The name is invented.
void hkChassisComponent::setMembers(const Cinfo& cinfo)
{
    m_coordinateSystem = cinfo.m_coordinateSystem;
    switch (cinfo.m_coordinateSystem) {
    case CCS_X_UP_POS_Y_RIGHT_POS_Z_FORWARD:
        m_upAxis = hkVector4(1.0f, 0.0f, 0.0f);
        m_rightAxis = hkVector4(0.0f, 1.0f, 0.0f);
        m_forwardAxis = hkVector4(0.0f, 0.0f, 1.0f);
        break;
    case CSS_X_UP_NEG_Z_RIGHT_POS_Y_FORWARD:
        m_upAxis = hkVector4(1.0f, 0.0f, 0.0f);
        m_rightAxis = hkVector4(0.0f, 0.0f, -1.0f);
        m_forwardAxis = hkVector4(0.0f, 1.0f, 0.0f);
        break;
    case CSS_X_UP_NEG_Y_RIGHT_NEG_Z_FORWARD:
        m_upAxis = hkVector4(1.0f, 0.0f, 0.0f);
        m_rightAxis = hkVector4(0.0f, -1.0f, 0.0f);
        m_forwardAxis = hkVector4(0.0f, 0.0f, -1.0f);
        break;
    case CSS_X_UP_POS_Z_RIGHT_NEG_Y_FORWARD:
        m_upAxis = hkVector4(1.0f, 0.0f, 0.0f);
        m_rightAxis = hkVector4(0.0f, 0.0f, 1.0f);
        m_forwardAxis = hkVector4(0.0f, -1.0f, 0.0f);
        break;
    case CCS_Y_UP_POS_Z_RIGHT_POS_X_FORWARD:
        m_upAxis = hkVector4(0.0f, 1.0f, 0.0f);
        m_rightAxis = hkVector4(0.0f, 0.0f, 1.0f);
        m_forwardAxis = hkVector4(1.0f, 0.0f, 0.0f);
        break;
    case CCS_Y_UP_NEG_X_RIGHT_POS_Z_FORWARD:
        m_upAxis = hkVector4(0.0f, 1.0f, 0.0f);
        m_rightAxis = hkVector4(-1.0f, 0.0f, 0.0f);
        m_forwardAxis = hkVector4(0.0f, 0.0f, 1.0f);
        break;
    case CCS_Y_UP_NEG_Z_RIGHT_NEG_X_FORWARD:
        m_upAxis = hkVector4(0.0f, 1.0f, 0.0f);
        m_rightAxis = hkVector4(0.0f, 0.0f, -1.0f);
        m_forwardAxis = hkVector4(-1.0f, 0.0f, 0.0f);
        break;
    case CCS_Y_UP_POS_X_RIGHT_NEG_Z_FORWARD:
        m_upAxis = hkVector4(0.0f, 1.0f, 0.0f);
        m_rightAxis = hkVector4(1.0f, 0.0f, 0.0f);
        m_forwardAxis = hkVector4(0.0f, 0.0f, -1.0f);
        break;
    case CCS_Z_UP_POS_X_RIGHT_POS_Y_FORWARD:
        m_upAxis = hkVector4(0.0f, 0.0f, 1.0f);
        m_rightAxis = hkVector4(1.0f, 0.0f, 0.0f);
        m_forwardAxis = hkVector4(0.0f, 1.0f, 0.0f);
        break;
    case CCS_Z_UP_NEG_Y_RIGHT_POS_X_FORWARD:
        m_upAxis = hkVector4(0.0f, 0.0f, 1.0f);
        m_rightAxis = hkVector4(0.0f, -1.0f, 0.0f);
        m_forwardAxis = hkVector4(1.0f, 0.0f, 0.0f);
        break;
    case CCS_Z_UP_NEG_X_RIGHT_NEG_Y_FORWARD:
        m_upAxis = hkVector4(0.0f, 0.0f, 1.0f);
        m_rightAxis = hkVector4(-1.0f, 0.0f, 0.0f);
        m_forwardAxis = hkVector4(0.0f, -1.0f, 0.0f);
        break;
    case CCS_Z_UP_POS_Y_RIGHT_NEG_X_FORWARD:
        m_upAxis = hkVector4(0.0f, 0.0f, 1.0f);
        m_rightAxis = hkVector4(0.0f, 1.0f, 0.0f);
        m_forwardAxis = hkVector4(-1.0f, 0.0f, 0.0f);
        break;
    }
    m_chassisMass = cinfo.m_chassisMass;
}

// hkChassisComponent::getCinfo: fills a construction record that makes the same body. The name comes from the
// getCinfoFunc entry of the class description.
void hkChassisComponent::getCinfo(Cinfo& cinfo) const
{
    cinfo.m_coordinateSystem = m_coordinateSystem;
    cinfo.m_chassisMass = m_chassisMass;
}

// hkChassisComponent::updateFromCinfo: takes the values of a construction record over. The name comes from the
// updateFromCinfoFunc entry of the class description.
void hkChassisComponent::updateFromCinfo(const Cinfo& cinfo)
{
    setMembers(cinfo);
}

// hkChassisComponent::hkChassisComponent: makes the body a construction record describes.
hkChassisComponent::hkChassisComponent(const Cinfo& cinfo)
{
    setMembers(cinfo);
}

// hkDefaultChassis::getCinfo: the chassis adds nothing to the base class. The name comes from the class description.
void hkDefaultChassis::getCinfo(Cinfo& cinfo) const
{
    hkChassisComponent::getCinfo(cinfo);
}

// hkDefaultChassis::updateFromCinfo: the chassis adds nothing to the base class. The name comes from the class
// description.
void hkDefaultChassis::updateFromCinfo(const Cinfo& cinfo)
{
    hkChassisComponent::updateFromCinfo(cinfo);
}

// hkDefaultChassis::hkDefaultChassis: makes the chassis a construction record describes.
hkDefaultChassis::hkDefaultChassis(const Cinfo& cinfo) : hkChassisComponent(cinfo)
{
}
