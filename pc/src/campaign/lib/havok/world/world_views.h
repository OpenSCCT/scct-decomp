// world_views.h -- functions of hkWorld and hkSimulationIsland that the shared headers do not have yet
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_WORLD_WORLD_VIEWS_H
#define CAMPAIGN_LIB_HAVOK_WORLD_WORLD_VIEWS_H

#include "../hk_world.h"
#include "simulation_island.h"
#include "world_listeners.h"

// VIEW: part of hkBool, to be joined with havok_base.h. Retail has an operator for it (0x538220 is its opposite).
inline bool hkIsEqual(const hkBool& a, bool b)
{
    return reinterpret_cast<const char&>(a) == b;
}

// VIEW: part of hkWorld, to be joined with hk_world.h
class hkWorldView : public hkWorld {
public:
    void updateFromCinfo(const hkWorldCinfo& info); // 0x551010
    void setLevelFilter(hkCollidableFilter* filter); // 0x550e70
    void disableDistanceLevels();                    // 0x5529e0
    void cancelDeactivation(hkEntity* entity);       // 0x552a40
    void checkConsistency() const;                   // 0x552ae0
    void removeContactListener(hkContactListener* listener); // 0x5528c0
    // How much memory the solver needs for the largest of the islands.
    void getSolverSizes(int& maxFirst, int& maxSecond, int& maxThird) const; // 0x552b10
};

// VIEW: part of hkSimulationIsland, to be joined with simulation_island.h
class hkSimulationIslandView : public hkSimulationIsland {
public:
    void getSolverSizes(int& first, int& second, int& third) const; // 0x5639f0
};

#endif // CAMPAIGN_LIB_HAVOK_WORLD_WORLD_VIEWS_H
