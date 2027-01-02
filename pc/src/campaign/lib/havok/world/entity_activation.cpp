// entity_activation.cpp -- wakes a body and lets it fall asleep with its island
//
// The names in this file are invented; those of the library are marked in the headers.
#include "../rigid_body.h"
#include "world_views.h"

// Whether the island of the body is simulated. A body without an island is not.
hkBool hkEntity::isActive() const
{
    if (!m_simulationIsland) {
        return false;
    }
    return m_simulationIsland->m_isActive;
}

// Wakes the island of the body.
void hkEntity::activate()
{
    if (m_world) {
        static_cast<hkWorldView*>(m_world)->cancelDeactivation(this);
        hkSimulationIsland* island = m_simulationIsland;
        if (!island->m_isActive && island->m_index != -1) {
            m_world->activateIsland(island);
        }
    }
}

// Lets the island of the body fall asleep after the step.
void hkEntity::deactivate()
{
    if (m_world) {
        if (m_simulationIsland->m_isActive && m_simulationIsland->m_index != -1) {
            m_world->requestDeactivation(this);
        }
    }
}
