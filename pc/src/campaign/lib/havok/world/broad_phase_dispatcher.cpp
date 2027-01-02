// broad_phase_dispatcher.cpp -- hkBroadPhaseDispatcher, which hands the pairs of the broad phase to their listeners
//
// The names in this file are invented.
#include "broad_phase.h"
#include "../sort.h"

// The order of two pairs: by the number of their first things and then by that of their second ones.
inline hkBool operator<(const hkBroadPhasePair& a, const hkBroadPhasePair& b)
{
    if (a.m_a->m_uid < b.m_a->m_uid) {
        return true;
    }
    if (a.m_a->m_uid == b.m_a->m_uid) {
        return a.m_b->m_uid < b.m_b->m_uid;
    }
    return false;
}

// VIEW: part of hkBroadPhasePair, to be joined with broad_phase.h
struct hkOrderedBroadPhasePair : public hkBroadPhasePair {
    // Puts the thing with the smaller number first. An invented name.
    void order()
    {
        if (m_a->m_uid > m_b->m_uid) {
            hkBroadPhaseHandle* a = m_a;
            m_a = m_b;
            m_b = a;
        }
    }
};

// Starts with the listener that does nothing for all types. An invented name.
hkBroadPhaseDispatcher::hkBroadPhaseDispatcher()
{
    for (int i = 0; i < NUM_TYPES; ++i) {
        for (int j = 0; j < NUM_TYPES; ++j) {
            m_listeners[i][j] = &m_nullListener;
        }
    }
}

// Puts the things of each pair in order and then the pairs. An invented name.
void hkBroadPhaseDispatcher::sortPairs(hkBroadPhasePair* pairs, int numPairs)
{
    if (numPairs) {
        for (int i = 0; i < numPairs; ++i) {
            static_cast<hkOrderedBroadPhasePair&>(pairs[i]).order();
        }
        hkSort(pairs, numPairs);
    }
}

// The sorting of the pairs, which retail has as functions of its own.
template void hkQuickSort<hkBroadPhasePair, hkLess<hkBroadPhasePair> >(hkBroadPhasePair*, int, int,
    hkLess<hkBroadPhasePair>);
template void hkSort<hkBroadPhasePair>(hkBroadPhasePair*, int);
