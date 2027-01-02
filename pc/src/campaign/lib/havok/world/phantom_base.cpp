// phantom_base.cpp -- hkPhantom: its listeners and its box in the broad phase
#include "phantom_views.h"
#include "../hk_stack_array.h"

// Closes the places of the listeners that went away while others were told.
template<class T> static void removeEmptyPlaces(hkArray<T*>& listeners)
{
    for (int i = listeners.getSize() - 1; i >= 0; --i) {
        if (listeners[i] == 0) {
            listeners.removeAtInOrder(i);
        }
    }
}

// Tells the listeners that the phantom goes away.
void hkPhantom::firePhantomDeleted()
{
    for (int i = m_listeners.getSize() - 1; i >= 0; --i) {
        hkPhantomListener* listener = m_listeners[i];
        if (listener != 0) {
            listener->phantomDeleted(this);
        }
    }
}

// Calls the second function of the listeners.
void hkPhantom::fireUnk04()
{
    for (int i = m_listeners.getSize() - 1; i >= 0; --i) {
        hkPhantomListener* listener = m_listeners[i];
        if (listener != 0) {
            listener->unk_04(this);
        }
    }
    removeEmptyPlaces(m_listeners);
}

// Calls the third function of the listeners.
void hkPhantom::fireUnk08()
{
    for (int i = m_listeners.getSize() - 1; i >= 0; --i) {
        hkPhantomListener* listener = m_listeners[i];
        if (listener != 0) {
            listener->unk_08(this);
        }
    }
    removeEmptyPlaces(m_listeners);
}

// Forgets a listener.
void hkPhantom::removeListener(hkPhantomListener* listener)
{
    m_listeners.removeAtInOrder(m_listeners.indexOf(listener));
}

// Forgets a listener that hears of what meets the phantom.
void hkPhantom::removeOverlapListener(hkPhantomOverlapListener* listener)
{
    m_overlapListeners.removeAtInOrder(m_overlapListeners.indexOf(listener));
}

// A phantom from a construction record.
hkPhantom::hkPhantom(const hkWorldObjectCinfo& info) : hkWorldObject(info)
{
}

// Tells the broad phase about the new box and everybody about the pairs that come from it.
void hkPhantom::updateBroadPhase(const hkAabb& aabb)
{
    if (m_world != 0) {
        hkStackArray<hkBroadPhasePair> newPairs(m_world->m_maxIslandPairs);
        hkStackArray<hkBroadPhasePair> oldPairs(m_world->m_maxIslandPairs);
        hkBroadPhaseHandle* handle = &m_collidable;
        m_world->m_broadPhase->updateAabbs(&handle, &aabb, 1, newPairs, oldPairs);
        if (newPairs.getSize() != 0 || oldPairs.getSize() != 0) {
            hkBroadPhaseDispatcher::sortPairs(newPairs.begin(), newPairs.getSize());
            hkBroadPhaseDispatcher::sortPairs(oldPairs.begin(), oldPairs.getSize());
            m_world->m_broadPhaseDispatcher->dispatchPairs(newPairs.begin(), newPairs.getSize(),
                                                           oldPairs.begin(),
                                                           oldPairs.getSize(),
                                                               m_world->m_collisionFilter);
            removeEmptyPlaces(m_overlapListeners);
        }
    }
}
