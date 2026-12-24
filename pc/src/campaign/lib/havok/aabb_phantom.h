// aabb_phantom.h -- hkAabbPhantom, a box in the world that knows what is inside and casts rays at it
//
// "TtPhantom::castRay" is a timer text in retail. The other names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_AABB_PHANTOM_H
#define CAMPAIGN_LIB_HAVOK_AABB_PHANTOM_H

#include "aabb.h"
#include "collidable.h"
#include "hk_array.h"
#include "hk_math.h"
#include "hk_serializable.h"
#include "world/phantom.h"

enum { HK_USE_PHANTOM = 0x2c };

struct hkRayCastInput {
    hkRayCastInput() : m_usesFilter(false) {}

    hkVector4 m_from;
    hkVector4 m_to;
    hkBool m_usesFilter;
    unsigned int m_collisionFilterInfo;
};

struct hkRayCastOutput {
    hkRayCastOutput();

    // Did the ray meet anything?
    hkBool hasHit() const;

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
class hkAabbPhantom : public hkPhantom {
public:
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

    HK_COUNTED_ALLOCATION(HK_USE_PHANTOM)

    hkAabbPhantom(const Cinfo& cinfo); // 0x71caa0
    virtual int getType() const;
    virtual void calcAabb(hkAabb& aabb);
    virtual void collidableAdded(hkCollidable* collidable, hkBool isUpdate);
    virtual void collidableRemoved(hkCollidable* collidable);

    void setAabb(const hkAabb& aabb);                                    // 0x71c4c0
    void castRay(const hkRayCastInput& input, hkRayCastOutput& output);  // 0x71c730
    void addListener(hkPhantomListener* listener);                       // 0x71cf30
    void removeListener(hkPhantomListener* listener);                    // 0x71ce60

    int unk_30[24];
};

#endif // CAMPAIGN_LIB_HAVOK_AABB_PHANTOM_H
