// island_collector.cpp -- finds the islands that a body that never moves touches
//
// The names in this file are invented.
#include "../hk_stack_array.h"
#include "../rigid_body.h"
#include "broad_phase.h"
#include "simulation_island.h"

// VIEW: hkIslandCollector of world.cpp, to be joined with a header of its own
//
// Collects the islands to which the pairs of a body that never moves belong. The pairs wait in the islands.
class hkIslandCollector : public hkBroadPhaseListener {
public:
    // VIEW: part of hkBroadPhaseListener, whose size the second operator gives back, to be joined with broad_phase.h
    void* operator new(unsigned int numBytes)
    {
        return hkMemoryInstance->allocateChunk(numBytes, HK_USE_LISTENER);
    }
    void operator delete(void* p)
    {
        hkMemoryInstance->deallocateChunk(p, sizeof(hkBroadPhaseListener), HK_USE_LISTENER);
    }

    hkIslandCollector(hkCollidable* fixed) : m_fixed(fixed) {} // 0x555690
    virtual void pairAdded(hkBroadPhasePair& pair);
    virtual void pairRemoved(hkBroadPhasePair& pair);

    hkCollidable* m_fixed;
    hkSmallArray<hkSimulationIsland*, 4> m_islands;
};

// Leaves a new pair with the island of the body that moves.
void hkIslandCollector::pairAdded(hkBroadPhasePair& pair)
{
    hkBroadPhaseHandle* other = pair.m_a == m_fixed ? pair.m_b : pair.m_a;
    hkEntity* entity = static_cast<hkEntity*>(static_cast<hkCollidable*>(other)->m_owner);
    if (!entity->m_isFixed) {
        hkSimulationIsland* island = entity->m_simulationIsland;
        island->m_newPairs.pushBack(pair);
        if (m_islands.indexOf(island) == -1) {
            m_islands.pushBack(island);
        }
    }
}

// Counts the islands of one pair. It stands for hkWorld::addEntityToBroadPhase, which makes such a collector: with it
// the compiler writes the deleting destructor.
int hkCountIslands(hkCollidable* fixed, hkBroadPhasePair& pair)
{
    hkIslandCollector collector(fixed);
    hkBroadPhaseListener* listener = &collector;
    listener->pairAdded(pair);
    return collector.m_islands.getSize();
}
