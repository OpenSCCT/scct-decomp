// pair_accessors.cpp -- short members of the classes that keep pairs of bodies and the groups they form
//
// Retail has each of them as a function of its own that nobody calls, because every caller has it inline. The names in
// this file are invented.
#include "../constraints/constraint.h"
#include "union_find.h"
#include "world_listeners.h"

// VIEW: part of hkBroadPhasePair, to be joined with broad_phase.h
class hkBroadPhasePairAccess : public hkBroadPhasePair {
public:
    hkBool operator<(const hkBroadPhasePair& other) const;
    hkBool operator==(const hkBroadPhasePair& other) const;
    hkCollidable* getFirst() const;
    hkCollidable* getSecond() const;
};

// VIEW: part of hkConstraintOwner, to be joined with simulation_island.h
class hkConstraintOwnerAccess : public hkConstraintOwner {
public:
    void join(const hkConstraintOwner& other);
};

// VIEW: part of hkUnionFind, to be joined with union_find.h
class hkUnionFindAccess {
public:
    hkBool isOneGroup() const;

    hkArray<int>& m_parents;
};

// VIEW: part of hkArray, to be joined with hk_array.h
template<class T> class hkArrayAccess : public hkArray<T> {
public:
    // Some more elements where there is known to be room; returns the first of them.
    T* expandByUnchecked(int numElements)
    {
        int oldSize = m_size;
        m_size = numElements + oldSize;
        return m_data + oldSize;
    }
};

// A box in the list of a broad phase query, as far as its size is known.
struct hkQueriedBox {
    int unk_00[8];
};

// An inline member with a copy of its own. Which elements the array has is not known, only their size.
hkQueriedBox* (hkArrayAccess<hkQueriedBox>::*hkExpandBoxesUnchecked)(int)
    = &hkArrayAccess<hkQueriedBox>::expandByUnchecked;
// 0x555820, which the header has inline.
void (hkSimulationIsland::*hkIslandAddOldPair)(const hkBroadPhasePair&)
    = &hkSimulationIsland::addOldPair;

// Whether this pair comes before another one in the sorted lists.
hkBool hkBroadPhasePairAccess::operator<(const hkBroadPhasePair& other) const
{
    if (other.m_a->m_uid > m_a->m_uid) {
        return true;
    }
    if (m_a->m_uid == other.m_a->m_uid) {
        return m_b->m_uid < other.m_b->m_uid;
    }
    return false;
}

// Whether both pairs are of the same things.
hkBool hkBroadPhasePairAccess::operator==(const hkBroadPhasePair& other) const
{
    return m_a->m_uid == other.m_a->m_uid && m_b->m_uid == other.m_b->m_uid;
}

// The first thing.
hkCollidable* hkBroadPhasePairAccess::getFirst() const
{
    return &m_a->getCollidable();
}

// The second thing.
hkCollidable* hkBroadPhasePairAccess::getSecond() const
{
    return &m_b->getCollidable();
}

// Takes over what the solver needs for the constraints of another group.
void hkConstraintOwnerAccess::join(const hkConstraintOwner& other)
{
    m_maxSizeOfJacobians = hkMax(m_maxSizeOfJacobians, other.m_maxSizeOfJacobians);
    m_sizeOfJacobians += other.m_sizeOfJacobians;
    m_sizeOfSchemas += other.m_sizeOfSchemas;
    m_numSolverResults += other.m_numSolverResults;
    m_sizeOfSolverBodies += other.m_sizeOfSolverBodies;
}

// Whether all elements belong together: the first one is the root of them all then.
hkBool hkUnionFindAccess::isOneGroup() const
{
    return m_parents[0] == -m_parents.getSize();
}

// Notes that two bodies touch, and keeps the point from the listeners behind this one.
void hkFirstContactListener::contactAdded(hkContactAddedEvent& event)
{
    if (event.m_contact->m_position(3) < m_minDistance) {
        m_state = STATE_FOUND;
        event.m_answer = hkContactAddedEvent::ANSWER_REJECT;
    }
}
