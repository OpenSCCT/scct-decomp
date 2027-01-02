// system_group_filter.h -- hkGroupFilter, which decides by the numbers that two bodies carry
//
// hkGroupFilter and the members of its record are names of the library. The other names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_SYSTEM_GROUP_FILTER_H
#define CAMPAIGN_LIB_HAVOK_SYSTEM_GROUP_FILTER_H

#include "collision_filters.h"

// The low five bits of a body's number are its layer. The high half is its system group: bodies of one system do not
// collide. The main table is at 0x1114a1f0.
class hkGroupFilter : public hkCollisionFilter {
public:
    struct Cinfo : public hkCollisionFilter::Cinfo {
        Cinfo(); // 0x50cf70

        int m_nextFreeSystemGroup;
        unsigned int m_collisionLookupTable[32];
    };

    HK_COUNTED_ALLOCATION(HK_USE_FILTER)

    hkGroupFilter();                   // 0x506ce0
    hkGroupFilter(const Cinfo& cinfo); // 0x506c20
    virtual const hkClass* getClass() const;
    virtual hkBool isCollisionEnabled(const hkCollidable& a, const hkCollidable& b) const;
    virtual hkBool isCollisionEnabled(const hkCollisionInput& input, const hkCollisionBody& a,
                                      const hkCollisionBody& b, const hkShapeCollection& collection,
                                      int key) const;
    virtual hkBool isCollisionEnabled(const hkShapeRayCastInput& input,
        const hkShapeCollection& collection,
                                      int key) const;
    virtual hkBool isCollisionEnabled(const hkRayCastInput& input,
        const hkCollidable& collidable) const;

    void getCinfo(Cinfo& cinfo) const;                               // 0x506820
    void updateFromCinfo(const Cinfo& cinfo);                        // 0x506850
    hkBool isInfoEnabled(unsigned int infoA, unsigned int infoB) const; // 0x506880
    void enableLayers(int layerA, int layerB);                       // 0x506970

    int m_nextFreeSystemGroup;
    // One bit for each layer that the layer of the row collides with.
    unsigned int m_collisionLookupTable[32];
};

inline hkBool hkGroupFilter::isInfoEnabled(unsigned int infoA, unsigned int infoB) const
{
    if (((infoA ^ infoB) & 0xffff0000) == 0 && (infoA & 0xffff0000) != 0) {
        return false;
    }
    return (m_collisionLookupTable[infoA & 31] & (1 << (infoB & 31))) != 0;
}

#endif // CAMPAIGN_LIB_HAVOK_SYSTEM_GROUP_FILTER_H
