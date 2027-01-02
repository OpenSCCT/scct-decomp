// world_accessors.cpp -- short members of hkWorld, hkSimulationIsland and hkEntity that give or set a single thing
//
// The names in this file are invented.
#include "world_accessors.h"

// The input of every collision agent.
hkCollisionInput* hkWorldAccess::getCollisionInput()
{
    return m_collisionInput;
}

// The object that keeps the boxes in order.
hkBroadPhase* hkWorldAccess::getBroadPhase()
{
    return m_broadPhase;
}

// The phantoms in the world.
const hkArray<hkPhantom*>& hkWorldAccess::getPhantoms() const
{
    return m_phantoms;
}

// Sets the listener that hears of a step after all others.
void hkWorldAccess::setLastStepListener(hkStepListener* listener)
{
    m_lastStepListener = listener;
}

// The object that says for which pairs the distance levels hold.
hkCollidableFilter* hkWorldAccess::getLevelFilter()
{
    return m_levelFilter;
}

// Joins the islands for which that was asked, if there are any.
void hkWorldAccess::mergeIslandsIfRequested()
{
    if (m_mergeRequests.getSize() > 0) {
        mergeRequestedIslands();
    }
}

// The bodies of an island.
const hkArray<hkEntity*>& hkSimulationIslandAccess::getEntities() const
{
    return m_entities;
}

// The constraints of a body.
const hkArray<hkConstraint*>& hkEntityAccess::getConstraints() const
{
    return m_constraints;
}

// The actions of a body.
const hkArray<hkAction*>& hkEntityAccess::getActions() const
{
    return m_actions;
}

// Takes the quality of the contacts from the construction record.
void hkEntityAccess::setQuality(const hkEntityCinfo& info)
{
    m_material.m_quality = info.m_quality;
    unk_5c = info.unk_1a;
}
