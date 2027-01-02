// broad_phase.h -- the first look for bodies whose boxes meet, and what is done with the pairs it finds
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_WORLD_BROAD_PHASE_H
#define CAMPAIGN_LIB_HAVOK_WORLD_BROAD_PHASE_H

#include "../aabb.h"
#include "../collidable.h"
#include "../collision_filters.h"
#include "../hk_array.h"

// Two things in the world whose boxes met or parted.
struct hkBroadPhasePair {
    hkBroadPhaseHandle* m_a;
    hkBroadPhaseHandle* m_b;

    // Whether this one comes before another in the sorted lists.
    bool isBefore(const hkBroadPhasePair& other) const
    {
        if (other.m_a->m_uid > m_a->m_uid) {
            return true;
        }
        if (m_a->m_uid == other.m_a->m_uid) {
            return m_b->m_uid < other.m_b->m_uid;
        }
        return false;
    }
    bool isSame(const hkBroadPhasePair& other) const
    {
        return m_a->m_uid == other.m_a->m_uid && m_b->m_uid == other.m_b->m_uid;
    }
};

// The object that keeps the boxes in order. The world has it from 0x6fc860.
class hkBroadPhase : public hkCountedObject {
public:
    virtual void addObject(hkBroadPhaseHandle* object, const hkAabb& aabb, hkArray<hkBroadPhasePair>& newPairs) = 0;
    virtual void addObjects(const hkArray<hkBroadPhaseHandle*>& objects, const hkArray<hkAabb>& aabbs,
                            hkArray<hkBroadPhasePair>& newPairs) = 0;
    virtual void removeObject(hkBroadPhaseHandle* object, hkArray<hkBroadPhasePair>& oldPairs) = 0;
    virtual void removeObjects(const hkArray<hkBroadPhaseHandle*>& objects, hkArray<hkBroadPhasePair>& oldPairs) = 0;
    virtual void updateAabbs(hkBroadPhaseHandle* const* objects, const hkAabb* aabbs, int numObjects,
                             hkArray<hkBroadPhasePair>& newPairs, hkArray<hkBroadPhasePair>& oldPairs) = 0;
    virtual void unk_18() = 0;
    virtual void unk_1c() = 0;
    virtual void unk_20() = 0;
    // Finds everything that meets a box.
    virtual void queryAabb(const hkAabb& aabb, hkArray<hkBroadPhasePair>& pairs) = 0;
};

// Hears of pairs of two types of things.
class hkBroadPhaseListener {
public:
    virtual ~hkBroadPhaseListener() {}
    virtual void pairAdded(hkBroadPhasePair& pair) = 0;
    virtual void pairRemoved(hkBroadPhasePair& pair) = 0;
};

// Does nothing.
class hkNullBroadPhaseListener : public hkBroadPhaseListener {
public:
    virtual void pairAdded(hkBroadPhasePair& pair) {}
    virtual void pairRemoved(hkBroadPhasePair& pair) {}
};

// Hands every pair to the listener for the types of its two things.
class hkBroadPhaseDispatcher {
public:
    HK_SIZED_ALLOCATION(hkBroadPhaseDispatcher, HK_USE_FILTER)

    enum { NUM_TYPES = 8 };

    hkBroadPhaseDispatcher();  // 0x6f1c70
    ~hkBroadPhaseDispatcher(); // 0x6f1a30

    void setListener(hkBroadPhaseListener* listener, int typeA, int typeB) // 0x550ba0
    {
        m_listeners[typeA][typeB] = listener;
    }
    void clearListener(int typeA, int typeB) { setListener(&m_nullListener, typeA, typeB); }
    // Puts the pairs into the order of the numbers of their things.
    static void sortPairs(hkBroadPhasePair* pairs, int numPairs); // 0x6f1dd0
    void dispatchPairs(hkBroadPhasePair* newPairs, int numNewPairs, hkBroadPhasePair* oldPairs, int numOldPairs,
                       const hkCollidablePairFilter* filter); // 0x6f1aa0

    hkBroadPhaseListener* m_listeners[NUM_TYPES][NUM_TYPES];
    hkNullBroadPhaseListener m_nullListener;
};

#endif // CAMPAIGN_LIB_HAVOK_WORLD_BROAD_PHASE_H
