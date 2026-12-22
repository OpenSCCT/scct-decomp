// versus_interact_object_natives.cpp -- natives of the objects a player can interact with, and which
// players hear of one
#include "versus_sbase_hud_drawing_layout.h"

// UObject::IsA (0x92b40), a header function that retail calls here
__declspec(noinline) inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    if (!SomeBase || Class == SomeBase)
        return 1;
    return Class->PrimeProduct % SomeBase->Prime == 0;
}

struct AActor_eventTriggerEvent_Parms {
    FName EventName;
    AActor *Other;
    APawn *EventInstigator;
};

inline void AActor::eventTriggerEvent(FName EventName, AActor *Other, APawn *EventInstigator)
{
    AActor_eventTriggerEvent_Parms Parms;
    Parms.EventName = EventName;
    Parms.Other = Other;
    Parms.EventInstigator = EventInstigator;
    ProcessEvent(FindFunctionChecked(NAME_TriggerEvent, 0), &Parms, 0);
}

inline void AActor::eventUntriggerEvent(FName EventName, AActor *Other, APawn *EventInstigator)
{
    AActor_eventTriggerEvent_Parms Parms;
    Parms.EventName = EventName;
    Parms.Other = Other;
    Parms.EventInstigator = EventInstigator;
    ProcessEvent(FindFunctionChecked(NAME_UntriggerEvent, 0), &Parms, 0);
}

// ASInteractObject::execDoTouch
void ASInteractObject::execDoTouch(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(AActor, Other);
    P_FINISH;

    if (Role != ROLE_Authority || UsableBy == 4)
        return;
    if (!Other || !Other->IsA(ASBasePawn::StaticClass()))
        return;
    if (UsableBy == 2 && Other->IsA(ASPawnAttaque::StaticClass()))
        return;
    if (UsableBy == 3 && Other->IsA(ASPAWNDEFENSE::StaticClass()))
        return;
    AController *Controller = ((APawn *)Other)->Controller;
    if (Controller->IsA(ASPlayerController::StaticClass()) && Controller)
        ((ASPlayerController *)Controller)->IManager->AddInteractionObj(this);
}

// ASInteractObject::execTriggerEventServer
void ASInteractObject::execTriggerEventServer(FFrame &Stack, RESULT_DECL)
{
    P_GET_NAME(EventName);
    P_GET_OBJECT(AActor, Other);
    P_GET_OBJECT(APawn, EventInstigator);
    P_FINISH;

    eventTriggerEvent(EventName, Other, EventInstigator);
}

// ASInteractObject::execUnTriggerEventServer
void ASInteractObject::execUnTriggerEventServer(FFrame &Stack, RESULT_DECL)
{
    P_GET_NAME(EventName);
    P_GET_OBJECT(AActor, Other);
    P_GET_OBJECT(APawn, EventInstigator);
    P_FINISH;

    eventUntriggerEvent(EventName, Other, EventInstigator);
}

// ASInteractObject::execSetPriority: collision is off while the priority changes, which makes players
// touch the object again.
void ASInteractObject::execSetPriority(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(iNewPriority);
    P_FINISH;

    SetCollision(0, bBlockActors, bBlockPlayers);
    iPriority = iNewPriority;
    SetCollision(1, bBlockActors, bBlockPlayers);
}

// ASInteractObject::IsNetRelevantFor
UBOOL ASInteractObject::IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
                                         const FVector &SrcLocation)
{
    if (IsOwnedBy(RealViewer))
        return 1;
    if (Owner && Base == Owner)
        return Base->IsNetRelevantFor(RealViewer, Viewer, SrcLocation);
    return 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
UBOOL Driver_InteractObjectNatives(Native *Natives, ASInteractObject *Object,
                                   APlayerController *Player)
{
    Escape(GNatives);
    Natives[0] = (Native)&ASInteractObject::execDoTouch;
    Natives[1] = (Native)&ASInteractObject::execTriggerEventServer;
    Natives[2] = (Native)&ASInteractObject::execUnTriggerEventServer;
    UBOOL (UObject::*Test)(UClass *) const = &UObject::IsA;
    Escape(&Test);
    Natives[3] = (Native)&ASInteractObject::execSetPriority;
    return Object->ASInteractObject::IsNetRelevantFor(Player, Object, Object->Location)
           + Object[1].ASInteractObject::IsNetRelevantFor(Player, Object, Object->Location);
}
