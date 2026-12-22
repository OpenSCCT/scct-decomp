// versus_controller_may_fall.cpp -- the script event that warns a controller of a ledge
#include "versus_actor_tick_layout.h"

// AController::eventMayFall, 0x12f620
void AController::eventMayFall()
{
    if (IsProbing(NAME_MayFall))
        ProcessEvent(FindFunctionChecked(NAME_MayFall, 0), 0, 0);
}

// Scaffolding for the link, not part of the unit: two callers that keep the call.
#pragma inline_depth(0)
void Driver_MayFall(APawn *A, APawn *B)
{
    A->Controller->eventMayFall();
    B->Controller->eventMayFall();
}
#pragma inline_depth()
