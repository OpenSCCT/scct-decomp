// versus_sbase_objective_natives.cpp -- script natives of SObjective
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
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
