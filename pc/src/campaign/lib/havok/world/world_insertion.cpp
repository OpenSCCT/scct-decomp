// world_insertion.cpp -- hkWorld: how constraints come to the islands
//
// The names in this file are invented; those of the library are marked in the headers.
#include "../rigid_body.h"
#include "world_views.h"

// Puts a constraint into the island of its bodies, which wakes up.
hkConstraint* hkWorld::addConstraint(hkConstraint* constraint)
{
    hkSimulationIsland* islandA = constraint->getBodyA()->m_simulationIsland;
    hkSimulationIsland* islandB = constraint->getBodyB()->m_simulationIsland;
    hkSimulationIsland* fixed = m_fixedIsland;
    if (islandA == fixed) {
        islandB->addConstraint(constraint);
        if (!islandB->m_isActive) {
            activateIsland(islandB);
        }
    } else {
        if (islandB != fixed && islandA != islandB) {
            requestIslandMerge(constraint->getBodyA(), constraint->getBodyB());
        }
        islandA->addConstraint(constraint);
        if (!islandA->m_isActive) {
            activateIsland(islandA);
        }
    }
    hkFireConstraintAdded(this, constraint);
    return constraint;
}
