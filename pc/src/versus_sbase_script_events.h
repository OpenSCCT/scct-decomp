// versus_sbase_script_events.h -- calls from native code into the SBase script events
#ifndef VERSUS_SBASE_SCRIPT_EVENTS_H
#define VERSUS_SBASE_SCRIPT_EVENTS_H

#include "versus_sbase_actor_layout.h"

struct ASObjectiveTrigger_eventTriggering_Parms {
    UBOOL Status;
};

struct ASObjective_eventEv_AddRemoveObjectiveOnClientHud_Parms {
    UBOOL Add;
};

inline void ASObjectiveTrigger::eventTriggering(UBOOL Status)
{
    ASObjectiveTrigger_eventTriggering_Parms Parms;
    Parms.Status = Status;
    ProcessEvent(FindFunctionChecked(NAME_Triggering, 0), &Parms, 0);
}

inline void ASObjectiveTrigger::eventDoReset()
{
    ProcessEvent(FindFunctionChecked(NAME_DoReset, 0), 0, 0);
}

inline void ASObjective::eventEv_AddRemoveObjectiveOnClientHud(UBOOL bAdd)
{
    ASObjective_eventEv_AddRemoveObjectiveOnClientHud_Parms Parms;
    Parms.Add = bAdd;
    ProcessEvent(FindFunctionChecked(NAME_Ev_AddRemoveObjectiveOnClientHud, 0), &Parms, 0);
}

#endif // VERSUS_SBASE_SCRIPT_EVENTS_H
