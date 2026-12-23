// objective.cpp -- ASObjective::Desactivate
#include "../objects/object_lookup.h"
#include "../objects/script_events.h"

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
