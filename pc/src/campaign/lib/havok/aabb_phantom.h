// aabb_phantom.h -- hkAabbPhantom, a box in the world that knows what is inside and casts rays at it
//
// "TtPhantom::castRay" is a timer text in retail. The other names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_AABB_PHANTOM_H
#define CAMPAIGN_LIB_HAVOK_AABB_PHANTOM_H

#include "collidable.h"
#include "hk_array.h"
#include "hk_math.h"
#include "hk_serializable.h"

enum { HK_USE_PHANTOM = 0x2c };

// A box along the axes.
struct hkAabb {
    hkVector4 m_min;
    hkVector4 m_max;
};

struct hkRayCastInput {
    hkRayCastInput() : m_usesFilter(false) {}

    hkVector4 m_from;
    hkVector4 m_to;
    hkBool m_usesFilter;
    unsigned int m_collisionFilterInfo;
};

struct hkRayCastOutput {
    hkRayCastOutput() : m_hitFraction(1.0f), m_collidable(0) {}

    hkVector4 m_normal;
    int m_shapeKey;
    hkReal m_hitFraction;
    int unk_18[2];
    const hkCollidable* m_collidable;
};

class hkAabbPhantom;

// What the phantom tells its listeners about a new neighbour.
struct hkPhantomEvent {
    const hkAabbPhantom* m_phantom;
    const hkCollidable* m_collidable;
    int unk_08;
    int m_isRejected;
};

// The table of hkVehicleChassisListener (0x11151560) shows two functions.
class hkPhantomListener {
public:
    virtual void collidableAdded(hkPhantomEvent& event) = 0;
    virtual void collidableRemoved(hkPhantomEvent& event) = 0;
};

// The table is at 0x11170a50.
class hkAabbPhantom : public hkSerializable {
public:
    HK_COUNTED_ALLOCATION(HK_USE_PHANTOM)

    struct Property {
        int m_key;
        int m_value;
    };

    struct BaseCinfo {
        BaseCinfo(); // 0x568230

        unsigned int m_collisionFilterInfo;
        int unk_04[2];
        hkArray<Property> m_properties;
    };

    struct Cinfo : public BaseCinfo {
        Cinfo(); // 0x71d180

        hkAabb m_aabb;
    };

    hkAabbPhantom(const Cinfo& cinfo); // 0x71caa0

    void setAabb(const hkAabb& aabb);                                    // 0x71c4c0
    void castRay(const hkRayCastInput& input, hkRayCastOutput& output);  // 0x71c730
    void addListener(hkPhantomListener* listener);                       // 0x71cf30
    void removeListener(hkPhantomListener* listener);                    // 0x71ce60

    void* m_world;
    int unk_0c[33];
};

#endif // CAMPAIGN_LIB_HAVOK_AABB_PHANTOM_H
