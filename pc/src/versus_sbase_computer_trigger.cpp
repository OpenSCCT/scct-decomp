// versus_sbase_computer_trigger.cpp -- the computer terminals the attackers take over
#include "versus_sbase_defense_layout.h"

// What SkinState and LocalSkinState hold (names invented after the skins they select).
enum { SKIN_Default, SKIN_Triggering, SKIN_Locked, SKIN_Hacked };

struct AActor_eventMirrorState_Parms {
    FName   nomdustate;
    FName   nomduLabel;
    UBOOL   bDontSaveCurrentState;
    AActor *AddActor;
};

struct ASObjectiveTrigger_eventTriggering_Parms {
    UBOOL Status;
};

// UObject::IsInState
inline UBOOL UObject::IsInState(FName StateName) const
{
    if (StateFrame)
        for (UStruct *Test = StateFrame->StateNode; Test; Test = Test->GetSuperStruct())
            if (Test->GetFName() == StateName)
                return 1;
    return 0;
}

// Script event Actor.MirrorState
inline void MirrorState(AActor *Actor, FName State, FName Label = NAME_None,
                        UBOOL bDontSaveCurrentState = 0, AActor *AddActor = 0)
{
    AActor_eventMirrorState_Parms Parms;
    Parms.nomdustate = State;
    Parms.nomduLabel = Label;
    Parms.bDontSaveCurrentState = bDontSaveCurrentState;
    Parms.AddActor = AddActor;
    Actor->ProcessEvent(Actor->FindFunctionChecked(NAME_MirrorState, 0), &Parms, 0);
}

inline void ASObjectiveTrigger::eventTriggering(UBOOL Status)
{
    ASObjectiveTrigger_eventTriggering_Parms Parms;
    Parms.Status = Status;
    ProcessEvent(FindFunctionChecked(NAME_Triggering, 0), &Parms, 0);
}

// ASComputerObjectiveTrigger::Tick: shows the skin of the terminal's state and counts the time
// spent taking it over
UBOOL ASComputerObjectiveTrigger::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AActor::Tick(DeltaTime, TickType))
        return 0;
    if (SkinState != LocalSkinState) {
        LocalSkinState = SkinState;
        if (SkinState == SKIN_Default)
            Skins(1) = 0;
        else if (SkinState == SKIN_Triggering)
            Skins(1) = SkinTriggering;
        else if (SkinState == SKIN_Locked)
            Skins(1) = SkinLocked;
        else if (SkinState == SKIN_Hacked)
            Skins(1) = SkinHacked;
    }
    if (Role == ROLE_Authority) {
        if (bTriggering && bActive && !bLocked && !Objective->ObjectiveTaken)
            DeltaCaptureTime += DeltaTime;
    } else if (bLocked && bTriggering) {
        bTriggering = 0;
    }
    return 1;
}

// ASComputerObjectiveTrigger::Desactivate: sends the player who takes the terminal back to walking
void ASComputerObjectiveTrigger::Desactivate()
{
    if (ControllerWhoTakesIt)
        MirrorState(ControllerWhoTakesIt, NAME_s_PlayerWalkingSt0H);
    if (IsInState(NAME_s_TemporaryInactive)) {
        bActive = 0;
        bLocked = 0;
        eventTriggering(0);
        bEMFIsOn = 0;
    } else {
        ASObjectiveTrigger::Desactivate();
        SkinState = SKIN_Hacked;
    }
}

// ASComputerObjectiveTrigger::GetProgress: how much of the takeover is done, in percent
INT ASComputerObjectiveTrigger::GetProgress()
{
    return (INT)((DominationCaptureTime - CaptureTime + DeltaCaptureTime) * 100.0f
                 / DominationCaptureTime);
}

// Scaffolding for the link, not part of the unit.
INT Driver_ComputerTrigger(ASComputerObjectiveTrigger *Trigger)
{
    Trigger->ASComputerObjectiveTrigger::Desactivate();
    if (Trigger->ASComputerObjectiveTrigger::Tick(0.0f, LEVELTICK_All))
        return Trigger->ASComputerObjectiveTrigger::GetProgress();
    return 0;
}
