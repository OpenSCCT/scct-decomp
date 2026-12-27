// triggers.cpp -- behaviour of the objective triggers, flags, switches and
// trigger interactions of SBase
#include "../gadgets/items_helpers.h"

extern "C" double __cdecl sqrt(double);

inline DOUBLE appSqrt(DOUBLE Value)
{
    return sqrt(Value);
}

// The length of a vector given by its components. Name invented.
inline FLOAT GetLength(FLOAT X, FLOAT Y, FLOAT Z)
{
    return (FLOAT)appSqrt(X * X + Y * Y + Z * Z);
}

// UObject::IsInState
inline UBOOL UObject::IsInState(FName StateName) const
{
    if (StateFrame)
        for (UStruct *Test = StateFrame->StateNode; Test; Test = Test->GetSuperStruct())
            if (Test->GetFName() == StateName)
                return 1;
    return 0;
}

inline void ASObjectiveTrigger::eventTriggering(UBOOL Status)
{
    struct { UBOOL Status; } Parms;
    Parms.Status = Status;
    ProcessEvent(FindFunctionChecked(NAME_Triggering, 0), &Parms, 0);
}

inline void ASObjectiveTrigger::eventGotoState_Inactive()
{
    ProcessEvent(FindFunctionChecked(NAME_GotoState_Inactive, 0), 0, 0);
}

inline void ASFlag::eventLeaveCarrier()
{
    ProcessEvent(FindFunctionChecked(NAME_LeaveCarrier, 0), 0, 0);
}

// ASObjectiveTrigger::Desactivate
void ASObjectiveTrigger::Desactivate()
{
    bActive = 0;
    bLocked = 0;
    eventTriggering(0);
    bEMFIsOn = 0;
    if (!IsInState(NAME_s_TemporaryInactive))
        eventGotoState_Inactive();
}

// ASFlag::Desactivate
void ASFlag::Desactivate()
{
    if (FlagCarrier)
        eventLeaveCarrier();
    bHidden = 1;
    if (PickupInteraction) {
        bPickable = 0;
        PickupInteraction->bCanPickup = 0;
    }
    ASObjectiveTrigger::Desactivate();
}

// ASFlag::IsNetRelevantFor: a carried flag is relevant when its carrier is.
UBOOL ASFlag::IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
                               const FVector &SrcLocation)
{
    if (bAlwaysRelevant)
        return 1;
    if (bHidden)
        return 0;
    AActor *Carrier = Base;
    if (Carrier && Carrier->IsA(APawn::StaticClass()))
        return Carrier->IsNetRelevantFor(RealViewer, Viewer, SrcLocation);
    return 1;
}

// ASInterrupteur::IsNetRelevantFor: within 2500 units. The ammunition stock and the infirmary
// share the code.
UBOOL ASInterrupteur::IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
                                       const FVector &SrcLocation)
{
    if (bAlwaysRelevant)
        return 1;
    if (bHidden)
        return 0;
    if ((Location - SrcLocation).SizeSquared() < 2500.0f * 2500.0f)
        return 1;
    return 0;
}

// ASFlag::Tick: a carried flag glows with the speed of its carrier.
UBOOL ASFlag::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AActor::Tick(DeltaTime, TickType))
        return 0;

    if (FlagCarrier) {
        const FVector &Speed = FlagCarrier->Velocity;
        if (Min(255.0f, GetLength(Speed.X, Speed.Y, Speed.Z)) > LightBrightness)
            LightBrightness += Min(Min(255.0f, GetLength(Speed.X, Speed.Y, Speed.Z))
                                   - LightBrightness, DeltaTime * 255.0f);
        else
            LightBrightness -= Min(LightBrightness
                                   - Min(255.0f, GetLength(Speed.X, Speed.Y, Speed.Z)),
                                   DeltaTime * 255.0f);
    } else if (bActive) {
        LightBrightness = 100.0f;
    } else {
        LightBrightness = 0.0f;
    }

    if (Role != ROLE_Authority) {
        if (bResetZeroValues && bTriggering) {
            bTriggering = 0;
            Base = 0;
            FlagCarrier = 0;
        }
        if (!Base && !bHidden && bTriggering)
            bHidden = 1;
        else if (Base || (!bTriggering && bActive)) {
            if (bHidden)
                bHidden = 0;
        }
    }
    return 1;
}

// ASTriggerInteraction::CanUse
UBOOL ASTriggerInteraction::CanUse(ASPlayerController *TheController)
{
    if (iReusableTime && Level->TimeSeconds - iLastUsedTime < iReusableTime)
        return 0;
    if (bInUse || IsInState(NAME_s_Maintain_Use) || IsInState(NAME_s_Hacking)
        || IsInState(NAME_WaitingBeforeActivation) || IsInState(NAME_WaitingBeforeDesactivation))
        return 0;
    if (bMaintain && TheController->SPawnType == SPAWNDEFENSE)
        return 0;
    return ASInteractObject::CanUse(TheController);
}

// HandleEventInfo: triggers what the owner of the interaction is set to trigger.
void ASTriggerInteraction::execHandleEventInfo(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    ASBasicGamePlayObject *Object = Cast<ASBasicGamePlayObject>(Owner);
    switch (Object->TriggerMethode) {
    case TriggerToggle:
        eventTriggerEvent(Owner->Event, Owner, InstigatorTempo->Pawn);
        break;
    case TriggerControl:
        if (bIsActive)
            eventUntriggerEvent(Owner->Event, Owner, InstigatorTempo->Pawn);
        else
            eventTriggerEvent(Owner->Event, Owner, InstigatorTempo->Pawn);
        bIsActive = !bIsActive;
        break;
    case UnTriggerOnly:
        eventUntriggerEvent(Owner->Event, Owner, InstigatorTempo->Pawn);
        break;
    }
    if (Object->bTriggerOnceOnly)
        bUsable = 0;
}
