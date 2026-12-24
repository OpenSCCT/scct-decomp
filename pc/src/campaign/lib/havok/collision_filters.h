// collision_filters.h -- the objects that say which bodies collide
//
// The class names and the names of the members that a class description lists are the library's. Others are invented.
#ifndef CAMPAIGN_LIB_HAVOK_COLLISION_FILTERS_H
#define CAMPAIGN_LIB_HAVOK_COLLISION_FILTERS_H

#include "hk_array.h"
#include "hk_serializable.h"

class hkCollisionBody;
class hkCollisionInput;
class hkEntity;
class hkShapeCollection;

// The four questions that the library asks a filter, each for another way to find a pair.
class hkCollidablePairFilter {
public:
    virtual hkBool isCollisionEnabled(const void* a, const void* b) const = 0;
};

class hkShapeCollectionFilter {
public:
    virtual hkBool isCollisionEnabled(const hkCollisionInput& input, const hkCollisionBody& a,
                                      const hkCollisionBody& b, const hkShapeCollection& collection,
                                      int key) const = 0;
};

class hkRayShapeCollectionFilter {
public:
    virtual hkBool isCollisionEnabled(const void* input, const void* shape, int key) const = 0;
};

class hkRayCollidableFilter {
public:
    virtual hkBool isCollisionEnabled(const void* input, const void* collidable) const = 0;
};

class hkCollisionFilter : public hkSerializable,
                          public hkCollidablePairFilter,
                          public hkShapeCollectionFilter,
                          public hkRayShapeCollectionFilter,
                          public hkRayCollidableFilter {
};

// Asks several filters.
class hkCollisionFilterList : public hkCollisionFilter {
public:
    HK_COUNTED_ALLOCATION(HK_USE_FILTER)

    hkCollisionFilterList(); // 0x8c610
    virtual ~hkCollisionFilterList();
    virtual const hkClass* getClass() const;
    virtual hkBool isCollisionEnabled(const void* a, const void* b) const;
    virtual hkBool isCollisionEnabled(const hkCollisionInput& input, const hkCollisionBody& a,
                                      const hkCollisionBody& b, const hkShapeCollection& collection,
                                      int key) const;
    virtual hkBool isCollisionEnabled(const void* input, const void* shape, int key) const;

    void addFilter(hkCollisionFilter* filter); // 0x8b180

    // The array starts with the room behind it.
    hkArray<hkCollisionFilter*> m_collisionFilters;
    hkCollisionFilter* m_storage[3];
};

// Pairs of bodies that do not collide.
class hkPairwiseCollisionFilter : public hkCollisionFilter {
public:
    HK_COUNTED_ALLOCATION(HK_USE_FILTER)

    struct Pair {
        hkEntity* m_a;
        hkEntity* m_b;
    };

    hkPairwiseCollisionFilter();
    virtual ~hkPairwiseCollisionFilter();
    virtual const hkClass* getClass() const;
    virtual hkBool isCollisionEnabled(const void* a, const void* b) const;
    virtual hkBool isCollisionEnabled(const hkCollisionInput& input, const hkCollisionBody& a,
                                      const hkCollisionBody& b, const hkShapeCollection& collection,
                                      int key) const;
    virtual hkBool isCollisionEnabled(const void* input, const void* shape, int key) const;

    void disableCollisionsBetween(hkEntity* a, hkEntity* b); // 0x571400

    int unk_18;
    hkArray<Pair> m_disabledPairs;
};

// Thirty-two groups of bodies; a table says which of them collide.
class hkGroupCollisionFilter : public hkCollisionFilter {
public:
    HK_COUNTED_ALLOCATION(HK_USE_FILTER)

    hkGroupCollisionFilter();
    virtual ~hkGroupCollisionFilter();
    virtual const hkClass* getClass() const;
    virtual hkBool isCollisionEnabled(const void* a, const void* b) const;
    virtual hkBool isCollisionEnabled(const hkCollisionInput& input, const hkCollisionBody& a,
                                      const hkCollisionBody& b, const hkShapeCollection& collection,
                                      int key) const;
    virtual hkBool isCollisionEnabled(const void* input, const void* shape, int key) const;

    void enableCollisionGroups(unsigned int groupsA, unsigned int groupsB);  // 0x57bf80
    void disableCollisionGroups(unsigned int groupsA, unsigned int groupsB); // 0x57bfd0

    hkBool m_noGroupCollisionEnabled;
    unsigned int m_collisionGroups[32];
};

#endif // CAMPAIGN_LIB_HAVOK_COLLISION_FILTERS_H
