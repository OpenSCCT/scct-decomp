// controller_may_fall.cpp -- the script event that warns a controller of a ledge
#include "actor_tick_layout.h"

// AController::eventMayFall
void AController::eventMayFall()
{
    if (IsProbing(NAME_MayFall))
        ProcessEvent(FindFunctionChecked(NAME_MayFall, 0), 0, 0);
}

// Scaffolding for the link, not part of the unit.
#pragma inline_depth(0)
void Driver_MayFall(APawn *A, APawn *B)
{
    A->Controller->eventMayFall();
    B->Controller->eventMayFall();
}
#pragma inline_depth()
