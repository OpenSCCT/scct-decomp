// objectives.cpp -- virtual functions of the bomb target and computer objectives
#include "../objects/script_events.h"
#include "../objects/actor_layout.h"
#include "../objects/array_owner.h"
#include "../objects/object_lookup.h"

extern "C" int __cdecl abs(int Value);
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

// ASBombTargetObjectiveTrigger::Desactivate
void ASBombTargetObjectiveTrigger::Desactivate()
{
    bActive = 0;
    bLocked = 0;
    eventTriggering(0);
    bEMFIsOn = 0;
    bHidden = 1;
    InteractionObj->bUsable = 0;
}

// ASBombTargetObjectiveTrigger::GetProgress: how much of the capture time has passed, in percent
INT ASBombTargetObjectiveTrigger::GetProgress()
{
    if (TriggerTime != 0.0f) {
        INT Percent = (INT)((Level->LocalPlayerController->GameReplicationInfo->ElapsedTime
                             - TriggerTime) * 100.0f / CaptureTime);
        return Percent < 100 ? Percent : 100;
    }
    return 0;
}

// ASBombTargetObjectiveTrigger::Tick: shows the skin state the server last sent
UBOOL ASBombTargetObjectiveTrigger::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AActor::Tick(DeltaTime, TickType))
        return 0;
    if (bSkinState != bLocalSkinState) {
        bLocalSkinState = bSkinState;
        if (bLocalSkinState) {
            Skins(0) = 0;
            Skins(1) = 0;
            Skins(2) = 0;
            bAcceptsProjectors = 1;
        } else {
            Skins(0) = AbsentSkin;
            Skins(1) = AbsentSkin;
            Skins(2) = AbsentSkin;
            bAcceptsProjectors = 0;
        }
    }
    return 1;
}

// ASComputerInteraction::CanUse: a computer whose objective is active, for a player at its height
UBOOL ASComputerInteraction::CanUse(ASPlayerController *TheController)
{
    if (ObjectiveTrigger->bActive && abs((INT)(TheController->Pawn->Location.Z - Location.Z)) < 50.0f
        && ASInteractObject::CanUse(TheController))
        return 1;
    return 0;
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
