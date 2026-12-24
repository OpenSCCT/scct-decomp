// vehicle_component.h -- hkVehicleComponent, the base of the parts of a vehicle that act in every
// step
#ifndef CAMPAIGN_LIB_HAVOK_VEHICLE_COMPONENT_H
#define CAMPAIGN_LIB_HAVOK_VEHICLE_COMPONENT_H

#include "../hk_array.h"
#include "../hk_math.h"
#include "../hk_serializable.h"

class hkHavokVehicle;

// The use that the parts of a vehicle give when they ask the memory manager for a block. The name
// is invented.
enum { HK_USE_VEHICLE = 0x0a };

// The length of a step in two forms. The names are invented.
struct hkVehicleStepInfo {
    hkReal m_deltaTime;
    hkReal m_invDeltaTime;
};

// The table is at 0x11151310, the class description at 0x1131c25c.
class hkVehicleComponent : public hkSerializable {
public:
    HK_COUNTED_ALLOCATION(HK_USE_VEHICLE)

    struct Cinfo {
        Cinfo();
    };

    hkVehicleComponent() {}
    hkVehicleComponent(const Cinfo& cinfo);

    virtual const hkClass* getClass() const;
    // Computes the results of this part for one step. The name is invented.
    virtual void update(const hkVehicleStepInfo& stepInfo);

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);

    hkHavokVehicle* m_vehicle;
};

#endif // CAMPAIGN_LIB_HAVOK_VEHICLE_COMPONENT_H
