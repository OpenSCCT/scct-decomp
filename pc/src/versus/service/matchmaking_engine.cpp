// matchmaking_engine.cpp -- the matchmaking subsystem learns which engine it works for
//
// The names of the two virtual functions are invented: both are known only by their table slots.
#include "../engine/viewport_classes.h"

#include "matchmaking_subsystem.h"

// UMatchmakingSubsystem::SetEngine
void UMatchmakingSubsystem::SetEngine(UnkType_3923C0 *Engine)
{
    unk_3923c0 = Engine;
    EngineSet();
}
