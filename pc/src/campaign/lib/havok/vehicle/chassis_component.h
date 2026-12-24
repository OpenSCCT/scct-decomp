// chassis_component.h -- hkChassisComponent, the axes and the mass of a vehicle's body, and
// hkDefaultChassis
#ifndef CAMPAIGN_LIB_HAVOK_CHASSIS_COMPONENT_H
#define CAMPAIGN_LIB_HAVOK_CHASSIS_COMPONENT_H

#include "../hk_math.h"
#include "vehicle_component.h"

// Which axes of the body point up, right and forward. The names come from the library's own table
// at 0x111cf524.
enum ChassisCoordinateSystem {
    CCS_Z_UP_POS_X_RIGHT_POS_Y_FORWARD = 0,
    CCS_Y_UP_POS_Z_RIGHT_POS_X_FORWARD = 1,
    CCS_X_UP_POS_Y_RIGHT_POS_Z_FORWARD = 2,
    CSS_X_UP_NEG_Z_RIGHT_POS_Y_FORWARD = 3,
    CSS_X_UP_NEG_Y_RIGHT_NEG_Z_FORWARD = 4,
    CSS_X_UP_POS_Z_RIGHT_NEG_Y_FORWARD = 5,
    CCS_Y_UP_NEG_X_RIGHT_POS_Z_FORWARD = 6,
    CCS_Y_UP_NEG_Z_RIGHT_NEG_X_FORWARD = 7,
    CCS_Y_UP_POS_X_RIGHT_NEG_Z_FORWARD = 8,
    CCS_Z_UP_NEG_Y_RIGHT_POS_X_FORWARD = 9,
    CCS_Z_UP_NEG_X_RIGHT_NEG_Y_FORWARD = 10,
    CCS_Z_UP_POS_Y_RIGHT_NEG_X_FORWARD = 11
};

// The coordinate system in one byte. The type is called enum with a size of one byte in the class
// description.
class hkChassisCoordinateSystem {
public:
    hkChassisCoordinateSystem() {}
    hkChassisCoordinateSystem(ChassisCoordinateSystem value) : m_value((char)value) {}
    operator ChassisCoordinateSystem() const { return (ChassisCoordinateSystem)m_value; }

    char m_value;
};

// The table is at 0x11151ce4, the class description at 0x1131c464. The names of the axis members
// are invented.
class hkChassisComponent : public hkSerializable {
public:
    struct Cinfo {
        Cinfo();

        hkChassisCoordinateSystem m_coordinateSystem;
        hkReal m_chassisMass;
    };

    HK_COUNTED_ALLOCATION(HK_USE_VEHICLE)

    hkChassisComponent(const Cinfo& cinfo);

    virtual const hkClass* getClass() const;

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);

    hkChassisCoordinateSystem m_coordinateSystem;
    hkReal m_chassisMass;
    hkVector4 m_forwardAxis;
    hkVector4 m_upAxis;
    hkVector4 m_rightAxis;

private:
    void setMembers(const Cinfo& cinfo);
};

// The body without anything of its own. The table is at 0x11151c18, the class description at
// 0x1131c2ac.
class hkDefaultChassis : public hkChassisComponent {
public:
    struct Cinfo : public hkChassisComponent::Cinfo {
    };

    hkDefaultChassis(const Cinfo& cinfo);

    virtual const hkClass* getClass() const;

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);
};

#endif // CAMPAIGN_LIB_HAVOK_CHASSIS_COMPONENT_H
