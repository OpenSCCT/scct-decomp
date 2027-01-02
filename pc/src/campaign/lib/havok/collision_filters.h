// collision_filters.h -- the objects that say which bodies collide
//
// The class names and the names of the members that a class description lists are the library's.
// Others are invented.
#ifndef CAMPAIGN_LIB_HAVOK_COLLISION_FILTERS_H
#define CAMPAIGN_LIB_HAVOK_COLLISION_FILTERS_H

#include "entity_listener.h"
#include "hk_array.h"
#include "hk_serializable.h"

class hkCollidable;
class hkCollisionBody;
class hkCollisionInput;
class hkEntity;
struct hkRayCastInput;
class hkShapeCollection;
struct hkShapeRayCastInput;

// The four questions that the library asks a filter, each for another way to find a pair.
class hkCollidablePairFilter {
public:
    virtual hkBool isCollisionEnabled(const hkCollidable& a, const hkCollidable& b) const = 0;
};

class hkShapeCollectionFilter {
public:
    virtual hkBool isCollisionEnabled(const hkCollisionInput& input, const hkCollisionBody& a,
                                      const hkCollisionBody& b, const hkShapeCollection& collection,
                                      int key) const = 0;
    virtual ~hkShapeCollectionFilter() {}
};

class hkRayShapeCollectionFilter {
public:
    virtual hkBool isCollisionEnabled(const hkShapeRayCastInput& input,
        const hkShapeCollection& collection,
                                      int key) const = 0;
    virtual ~hkRayShapeCollectionFilter() {}
};

class hkRayCollidableFilter {
public:
    virtual hkBool isCollisionEnabled(const hkRayCastInput& input,
        const hkCollidable& collidable) const = 0;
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

    static hkClass s_class; // 0x1131b4cc
};

// Lets everything collide.
class hkNullCollisionFilter : public hkCollisionFilter {
public:
    HK_COUNTED_ALLOCATION(HK_USE_FILTER)
    virtual const hkClass* getClass() const; // 0x6f2800
    virtual hkBool isCollisionEnabled(const hkCollidable& a,
        const hkCollidable& b) const { return true; }
    virtual hkBool isCollisionEnabled(const hkCollisionInput& input, const hkCollisionBody& a,
                                      const hkCollisionBody& b,
                                          const hkShapeCollection& collection, int key) const
    {
        return true;
    }
    virtual hkBool isCollisionEnabled(const hkShapeRayCastInput& input,
        const hkShapeCollection& collection,
                                      int key) const
    {
        return true;
    }
    virtual hkBool isCollisionEnabled(const hkRayCastInput& input,
        const hkCollidable& collidable) const
    {
        return true;
    }
};

// Asks several filters.
class hkCollisionFilterList : public hkCollisionFilter {
public:
    HK_COUNTED_ALLOCATION(HK_USE_FILTER)

    hkCollisionFilterList(); // 0x8c610
    virtual ~hkCollisionFilterList();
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

    void addFilter(hkCollisionFilter* filter); // 0x8b180

    // The array starts with the room behind it.
    hkArray<hkCollisionFilter*> m_collisionFilters;
    hkCollisionFilter* m_storage[3];
};

// Pairs of bodies that do not collide.
class hkPairwiseCollisionFilter : public hkCollisionFilter, public hkEntityListener {
public:
    struct Cinfo : public hkCollisionFilter::Cinfo {
        HK_ALLOCATION()

        Cinfo(); // 0x579570

        hkArray<hkEntity*> m_disabledPairA;
        hkArray<hkEntity*> m_disabledPairB;
    };
    // The body with the higher address comes first.
    struct Pair {
        Pair() {}
        Pair(hkEntity* a, hkEntity* b); // 0x570e40

        hkEntity* m_a;
        hkEntity* m_b;
    };

    HK_COUNTED_ALLOCATION(HK_USE_FILTER)

    hkPairwiseCollisionFilter();                   // 0x571560
    hkPairwiseCollisionFilter(const Cinfo& cinfo); // 0x571600
    virtual ~hkPairwiseCollisionFilter();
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
    virtual void entityDeleted(hkEntity* entity);
    virtual void entityRemoved(hkEntity* entity);

    void getCinfo(Cinfo& cinfo) const;                       // 0x571790
    void updateFromCinfo(const Cinfo& cinfo);                // 0x571260
    void disableCollisionsBetween(hkEntity* a, hkEntity* b); // 0x571400
    void enableCollisionsBetween(hkEntity* a, hkEntity* b);  // 0x570fe0

    hkArray<Pair> m_disabledPairs;
};

inline hkBool operator==(const hkPairwiseCollisionFilter::Pair& a,
    const hkPairwiseCollisionFilter::Pair& b)
{
    return a.m_a == b.m_a && a.m_b == b.m_b;
}

// Bodies that collide with nothing.
class hkDisableEntityCollisionFilter : public hkCollisionFilter, public hkEntityListener {
public:
    struct Cinfo : public hkCollisionFilter::Cinfo {
        HK_ALLOCATION()

        Cinfo(); // 0x579810

        hkArray<hkEntity*> m_disabledEntities;
    };

    HK_COUNTED_ALLOCATION(HK_USE_FILTER)

    hkDisableEntityCollisionFilter();                   // 0x57c460
    hkDisableEntityCollisionFilter(const Cinfo& cinfo); // 0x57c500
    virtual ~hkDisableEntityCollisionFilter();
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
    virtual void entityDeleted(hkEntity* entity);
    virtual void entityRemoved(hkEntity* entity);

    void getCinfo(Cinfo& cinfo) const;        // 0x57c380
    void updateFromCinfo(const Cinfo& cinfo); // 0x57c2f0
    // Both say whether they changed anything.
    hkBool disableEntity(hkEntity* entity); // 0x57c3a0
    hkBool enableEntity(hkEntity* entity);  // 0x57c260

    hkArray<hkEntity*> m_disabledEntities;
};

// Thirty-two groups of bodies; a table says which of them collide.
class hkGroupCollisionFilter : public hkCollisionFilter {
public:
    struct Cinfo : public hkCollisionFilter::Cinfo {
        HK_ALLOCATION()

        Cinfo(); // 0x5796e0

        hkBool m_noGroupCollisionEnabled;
        unsigned int m_collisionGroups[32];
    };

    HK_COUNTED_ALLOCATION(HK_USE_FILTER)

    hkGroupCollisionFilter();                   // 0x57c100
    hkGroupCollisionFilter(const Cinfo& cinfo); // 0x57c030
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

    void getCinfo(Cinfo& cinfo) const;                                       // 0x57bc00
    void updateFromCinfo(const Cinfo& cinfo);                                // 0x57bbd0
    void enableCollisionGroups(unsigned int groupsA, unsigned int groupsB);  // 0x57bf80
    void disableCollisionGroups(unsigned int groupsA, unsigned int groupsB); // 0x57bfd0
    // Whether any of the groups on one side collides with any on the other.
    hkBool isGroupCollisionEnabled(unsigned int groupsA, unsigned int groupsB) const; // 0x57bc30

    hkBool m_noGroupCollisionEnabled;
    unsigned int m_collisionGroups[32];
};

#endif // CAMPAIGN_LIB_HAVOK_COLLISION_FILTERS_H
