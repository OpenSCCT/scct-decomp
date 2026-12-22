// versus_sbase_objective.cpp -- ASObjective::Desactivate
#include "versus_sbase_object_lookup.h"
#include "versus_sbase_script_events.h"

// ASObjective::Desactivate: ends the objective and its triggers, and takes it off the players' HUDs
void ASObjective::Desactivate()
{
    ObjectiveTaken = 1;
    bDelayedActivation = 0;
    TimerCounter = 0.0f;
    TimerRate = 0.0f;
    bTimerLoop = 0;
    for (INT i = 0; i < Triggers.Num(); i++)
        if (Triggers(i))
            Triggers(i)->Desactivate();
    eventEv_AddRemoveObjectiveOnClientHud(0);
}
