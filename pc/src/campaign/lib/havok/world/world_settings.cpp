// world_settings.cpp -- hkWorld: what its construction record says and what can be set later
//
// The names in this file are invented; those of the library are marked in the headers.
#include "../rigid_body.h"
#include "world_views.h"

// Constructor of the construction record: gravity of the earth and a cube of a thousand units.
hkWorldCinfo::hkWorldCinfo()
{
    m_gravity.set(0.0f, -9.8f, 0.0f);
    m_maxBroadPhasePairs = 1024;
    m_wantsIslands = true;
    m_broadPhaseAabb.m_min.set(-500.0f, -500.0f, -500.0f);
    m_broadPhaseAabb.m_max.set(500.0f, 500.0f, 500.0f);
    unk_40 = 0;
    m_tau = 0.6f;
    m_damping = 1.0f;
    m_numSteps = 4;
    m_usesDistanceLevels = false;
    unk_51 = false;
    m_firstLevelDistance = -0.03f;
    m_levelDistanceFactor = 0.3f;
    unk_5c = 0.001f;
    m_tolerance = 0.1f;
    m_skipFarPairs = true;
    m_pointTolerance = 0.05f;
    m_maxSlide = 0.2f;
    m_weldTolerance = 0.01f;
    m_maxWeldCosine = 0.999f;
    unk_78 = true;
    m_castTolerance = 0.01f;
    m_maxCastSteps = 20;
    unk_84 = true;
    m_restPeriod = 0.2f;
    m_longRestPeriod = 10.0f;
}

// Takes over the values of a construction record that can change while the world lives.
void hkWorldView::updateFromCinfo(const hkWorldCinfo& info)
{
    m_gravity = info.m_gravity;
    hkSolverInfo& solver = m_stepInput.m_solverInfo;
    solver.m_tau = info.m_tau;
    solver.m_damping = info.m_damping;
    solver.m_halfTau = info.m_tau * 0.5f;
    solver.m_numSteps = info.m_numSteps;
    solver.m_invNumSteps = 1.0f / info.m_numSteps;
    m_stepInput.m_solverTimes.setAccuracy(solver);
    m_restPeriod = info.m_restPeriod;
    m_longRestPeriod = info.m_longRestPeriod;
}

// Takes another object that says for which pairs the distance levels hold.
void hkWorldView::setLevelFilter(hkCollidableFilter* filter)
{
    filter->addReference();
    m_levelFilter->removeReference();
    m_levelFilter = filter;
}

// Switches off that pairs far apart get less work.
void hkWorldView::disableDistanceLevels()
{
    if (hkIsEqual(m_usesDistanceLevels, true)) {
        m_usesDistanceLevels = false;
        if (unk_240) {
            removeContactListener(m_firstContactListener);
            unk_240 = false;
        }
        delete m_firstContactListener;
        m_firstContactListener = 0;
    }
}

// Forgets that the island of a body was to fall asleep.
void hkWorldView::cancelDeactivation(hkEntity* entity)
{
    for (int i = 0; i < m_entitiesToDeactivate.getSize(); ++i) {
        if (m_entitiesToDeactivate[i] == entity) {
            m_entitiesToDeactivate.removeAt(m_entitiesToDeactivate.indexOf(entity));
            entity->removeReference();
        }
    }
}

// Looks for mistakes in all islands, from the last to the first.
void hkWorldView::checkConsistency() const
{
    for (int i = m_activeIslands.getSize() - 1; i >= 0; --i) {
        m_activeIslands[i]->checkConsistency();
    }
}

// Gives the largest needs of all islands.
void hkWorldView::getSolverSizes(int& maxFirst, int& maxSecond, int& maxThird) const
{
    maxFirst = 0;
    maxSecond = 0;
    maxThird = 0;
    for (int i = m_activeIslands.getSize() - 1; i >= 0; --i) {
        const hkSimulationIslandView* island = static_cast<hkSimulationIslandView*>(m_activeIslands[i]);
        int first;
        int second;
        int third = maxThird;
        island->getSolverSizes(first, second, third);
        maxFirst = hkMax(maxFirst, first);
        maxSecond = hkMax(maxSecond, second);
        maxThird = hkMax(maxThird, third);
    }
}
