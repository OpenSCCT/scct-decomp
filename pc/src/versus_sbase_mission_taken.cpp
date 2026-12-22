// versus_sbase_mission.cpp -- behaviour of the missions, objectives made of other objectives
#include "versus_sbase_mission_types.h"

struct ASMission_eventNotifyTaken_Parms {
    AController *Scorer;
    ASObjectiveTrigger *Trigger;
};

struct ASMission_eventDoBroadcastLocalizedMessage_Parms {
    INT i;
};

inline void ASMission::eventNotifyTaken(AController *Scorer, ASObjectiveTrigger *Trigger)
{
    ASMission_eventNotifyTaken_Parms Parms;
    Parms.Scorer = Scorer;
    Parms.Trigger = Trigger;
    ProcessEvent(FindFunctionChecked(NAME_NotifyTaken, 0), &Parms, 0);
}

// FAKEMATCH: the original calls eventNotifyTaken here too. The program's link expanded one of the
// two calls and left the other; this copy is the one it left.
template<class T> __declspec(noinline) void CallNotifyTaken(T *Mission, AController *Scorer,
                                                            ASObjectiveTrigger *Trigger)
{
    Mission->eventNotifyTaken(Scorer, Trigger);
}

// noinline stands for the size limit the program's link had reached.
__declspec(noinline) void ASMission::eventDoBroadcastLocalizedMessage(INT i)
{
    ASMission_eventDoBroadcastLocalizedMessage_Parms Parms;
    Parms.i = i;
    ProcessEvent(FindFunctionChecked(NAME_DoBroadcastLocalizedMessage, 0), &Parms, 0);
}

inline void ASMission::eventUpdateObjectivesLeft()
{
    ProcessEvent(FindFunctionChecked(NAME_UpdateObjectivesLeft, 0), 0, 0);
}

// Tells an objective to start again.
inline void eventDoReset(ASObjective *Objective)
{
    Objective->ProcessEvent(Objective->FindFunctionChecked(NAME_DoReset, 0), 0, 0);
}

// ASMission::execNotifyChildTaken: counts an objective of the mission that was taken. A chained
// mission goes on to its next objective, the others are taken with enough of theirs.
void ASMission::execNotifyChildTaken(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(AController, Scorer);
    P_FINISH;

    if (ObjectiveTaken)
        return;
    if (!IsKindOf(Objectives(CurrentObjectiveIndex), ASMission::StaticClass()))
        ObjectivesLeft = Max(0, ObjectivesLeft - 1);
    eventUpdateObjectivesLeft();
    if (bChained) {
        CurrentObjectiveIndex++;
        if (CurrentObjectiveIndex < Objectives.Num()) {
            eventDoReset(Objectives(CurrentObjectiveIndex));
            eventDoBroadcastLocalizedMessage(CurrentObjectiveIndex);
        } else {
            CallNotifyTaken(this, Scorer, 0);
            ObjectivesLeft = 0;
        }
    } else {
        INT Taken = 0;
        for (INT i = 0; i < Objectives.Num(); i++)
            if (Objectives(i) && Objectives(i)->ObjectiveTaken)
                Taken++;
        if (Taken == Objectives.Num() || (Taken >= MinimumObjectives && MinimumObjectives > 0)) {
            eventNotifyTaken(Scorer, 0);
            ObjectivesLeft = 0;
        }
    }
}

// Scaffolding for the link, not part of the unit.
void RegisterNative(Native Function);
void Driver_NotifyChildTaken()
{
    RegisterNative((Native)&ASMission::execNotifyChildTaken);
}
