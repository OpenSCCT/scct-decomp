// versus_sbase_objective_natives.cpp -- script natives of SObjective
#include "versus_sbase_actor_layout.h"

// ASObjective::execNotifyTriggering: the objective ends with the first of its triggers to complete
void ASObjective::execNotifyTriggering(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    iSimulatedObjectiveIsBeingTookUntil = 0.0f;
    MinTriggerTime = 0.0f;
    UBOOL bNoneTriggering = 1;
    for (INT i = 0; i < Triggers.Num(); i++) {
        ASObjectiveTrigger *Trigger = Triggers(i);
        if (Trigger->bTriggering) {
            FLOAT EndTime = Trigger->CaptureTime + Trigger->TriggerTime;
            if (EndTime > 0.0f) {
                bNoneTriggering = 0;
                if (EndTime > 0.0f && (EndTime < MinTriggerTime || MinTriggerTime == 0.0f))
                    MinTriggerTime = EndTime;
            }
        }
    }
    Level->GetLocalPlayerController();
    if (!bNoneTriggering) {
        RemainingTime = Max(0, (INT)(MinTriggerTime
                              - Level->LocalPlayerController->GameReplicationInfo->ElapsedTime));
    }
    Alpha = 1.0f;
}

// ASObjective::execScheduleReset
void ASObjective::execScheduleReset(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Time);
    P_FINISH;
    TimerRate = Time;
    TimerCounter = 0.0f;
    bTimerLoop = 0;
}

// ASObjectiveTrigger::execGetTriggerTime: when the trigger completes, or 0
void ASObjectiveTrigger::execGetTriggerTime(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(FLOAT *)Result = bTriggering ? CaptureTime + TriggerTime : 0.0f;
}

// ASObjectiveTrigger::execIsActive: gives the opposite of bActive
void ASObjectiveTrigger::execIsActive(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(UBOOL *)Result = !bActive;
}

// ASObjectiveTrigger::execDesactivate
void ASObjectiveTrigger::execDesactivate(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    Desactivate();
}
