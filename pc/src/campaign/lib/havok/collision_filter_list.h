// collision_filter_list.h -- hkCollisionFilterList with its construction record
//
// The class names and m_collisionFilters are names of the library. The other names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_COLLISION_FILTER_LIST_H
#define CAMPAIGN_LIB_HAVOK_COLLISION_FILTER_LIST_H

#include "hk_inline_array.h"
#include "hk_serializable.h"

class hkCollidable;
class hkCollisionBody;
class hkCollisionInput;
struct hkRayCastInput;
class hkShapeCollection;
struct hkShapeRayCastInput;

// VIEW: part of the filter classes, to be joined with collision_filters.h
class hkCollidablePairFilter {
public:
    virtual hkBool isCollisionEnabled(const hkCollidable& a, const hkCollidable& b) const = 0;
};

class hkShapeCollectionFilter {
public:
    virtual hkBool isCollisionEnabled(const hkCollisionInput& input, const hkCollisionBody& a,
        const hkCollisionBody& b, const hkShapeCollection& collection, int key) const = 0;
    virtual ~hkShapeCollectionFilter() {}
};

class hkRayShapeCollectionFilter {
public:
    virtual hkBool isCollisionEnabled(const hkShapeRayCastInput& input, const hkShapeCollection& collection,
        int key) const = 0;
    virtual ~hkRayShapeCollectionFilter() {}
};

class hkRayCollidableFilter {
public:
    virtual hkBool isCollisionEnabled(const hkRayCastInput& input, const hkCollidable& collidable) const = 0;
};

class hkCollisionFilter : public hkSerializable,
                          public hkCollidablePairFilter,
                          public hkShapeCollectionFilter,
                          public hkRayShapeCollectionFilter,
                          public hkRayCollidableFilter {
public:
    using hkCollidablePairFilter::isCollisionEnabled;
    using hkShapeCollectionFilter::isCollisionEnabled;
    using hkRayShapeCollectionFilter::isCollisionEnabled;
    using hkRayCollidableFilter::isCollisionEnabled;

    struct Cinfo {
        Cinfo(); // 0x506db0
    };
};

// Asks several filters. The main table is at 0x110c1f5c.
class hkCollisionFilterList : public hkCollisionFilter {
public:
    struct Cinfo : public hkCollisionFilter::Cinfo {
        HK_ALLOCATION()

        Cinfo() {}

        hkArray<hkCollisionFilter*> m_collisionFilters;
    };

    HK_COUNTED_ALLOCATION(HK_USE_FILTER)

    hkCollisionFilterList(const Cinfo& cinfo); // 0x507130
    virtual ~hkCollisionFilterList();          // 0x5071a0
    virtual const hkClass* getClass() const;
    virtual hkBool isCollisionEnabled(const hkCollidable& a, const hkCollidable& b) const;
    virtual hkBool isCollisionEnabled(const hkCollisionInput& input, const hkCollisionBody& a,
        const hkCollisionBody& b, const hkShapeCollection& collection, int key) const;
    virtual hkBool isCollisionEnabled(const hkShapeRayCastInput& input, const hkShapeCollection& collection,
        int key) const;
    virtual hkBool isCollisionEnabled(const hkRayCastInput& input, const hkCollidable& collidable) const;

    void getCinfo(Cinfo& cinfo) const;        // 0x507110
    void updateFromCinfo(const Cinfo& cinfo); // 0x5070a0

    hkInlineArray<hkCollisionFilter*, 3> m_collisionFilters;
};

#endif // CAMPAIGN_LIB_HAVOK_COLLISION_FILTER_LIST_H
