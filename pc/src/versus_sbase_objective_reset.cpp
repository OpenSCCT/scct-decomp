// versus_sbase_objective_reset.cpp -- ASObjective::Reset
#include "versus_sbase_array_owner.h"
#include "versus_sbase_object_lookup.h"
#include "versus_sbase_script_events.h"

extern "C" __declspec(dllimport) int __cdecl rand(void);

// A random number below Range, or 0. Name invented.
#define RandomBelow(Range) ((Range) > 0 ? rand() % (Range) : 0)

// ASObjective::ScheduleReset: resets the objective when the timer runs out
inline void ASObjective::ScheduleReset(INT Time)
{
    TimerRate = Time;
    TimerCounter = 0.0f;
    bTimerLoop = 0;
}

// ASObjective::Reset: activates the objective, after its delay if it has one. When only some of the
// triggers are to be used it desactivates the others, chosen at random.
void ASObjective::Reset()
{
    TArray<AActor *> Unused;
    if (ActivationTime > 0 && !bDelayedActivation) {
        bDelayedActivation = 1;
        ScheduleReset(ActivationTime);
        return;
    }
    bDelayedActivation = 0;
    INT i;
    for (i = 0; i < Triggers.Num(); i++)
        Triggers(i)->eventDoReset();
    ObjectiveTaken = 0;
    activated = 1;
    if (RandomTriggers > 0 && RandomTriggers < Triggers.Num()) {
        Unused.Insert(0, Triggers.Num());
        for (i = 0; i < Triggers.Num(); i++)
            Unused(i) = Triggers(i);
        for (i = 0; i < RandomTriggers; i++)
            Unused.Remove(RandomBelow(Unused.Num()));
        for (i = 0; i < Unused.Num(); i++)
            ((ASObjectiveTrigger *)Unused(i))->Desactivate();
    }
    if (bShowStatusOnHud)
        eventEv_AddRemoveObjectiveOnClientHud(1);
}

// Scaffolding for the link, not part of the unit.
void Driver_ResetObjective(ASObjective *Objective) { Objective->Reset(); }
void Driver_ResetObjectives(ASObjective **Objectives)
{
    Objectives[0]->Reset();
    Objectives[1]->Reset();
}
