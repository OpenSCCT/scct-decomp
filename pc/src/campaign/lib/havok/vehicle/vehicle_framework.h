// vehicle_framework.h -- hkVehicleFramework, a vehicle with a name and the marks its wheels leave
#ifndef CAMPAIGN_LIB_HAVOK_VEHICLE_FRAMEWORK_H
#define CAMPAIGN_LIB_HAVOK_VEHICLE_FRAMEWORK_H

#include "skid_marks.h"
#include "vehicle.h"

// The table is at 0x111514c0. The class description at 0x1131c0f4 names the members of the
// construction record.
class hkVehicleFramework : public hkSerializable {
public:
    HK_COUNTED_ALLOCATION(HK_USE_VEHICLE)

    enum { MAX_NAME_LENGTH = 32 };

    // The two sides of a mark. The name is invented.
    struct SkidMark {
        hkVector4 m_left;
        hkVector4 m_right;
    };

    struct Cinfo {
        Cinfo();

        hkHavokVehicle* m_vehicle;
        int m_numSkidPoints;
        hkReal m_minSkidmarkEnergy;
        hkReal m_maxSkidmarkEnergy;
        char m_vehicleName[MAX_NAME_LENGTH];
    };

    hkVehicleFramework(const Cinfo& cinfo);

    virtual const hkClass* getClass() const;

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);

    void updateSkidMarks(const hkVector4& offset);
    void getSkidMarks(int wheel, SkidMark* marks) const;

    hkHavokVehicle* m_vehicle;
    char m_vehicleName[MAX_NAME_LENGTH];
    hkVehicleSkidMarks m_skidMarks;
    hkReal m_minSkidmarkEnergy;
    hkReal m_maxSkidmarkEnergy;

private:
    void setMembers(const Cinfo& cinfo);
};

#endif // CAMPAIGN_LIB_HAVOK_VEHICLE_FRAMEWORK_H
