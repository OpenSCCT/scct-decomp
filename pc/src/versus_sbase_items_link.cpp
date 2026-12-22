// versus_sbase_items_link.cpp -- link context, not recorded: the small functions the units of the
// SBase items call, with retail's conventions
#include "versus_sbase_items_helpers.h"

struct AActor_eventTriggerEvent_Parms {
    FName   EventName;
    AActor *Other;
    APawn  *EventInstigator;
};

// TriggerEvent
__declspec(noinline) void AActor::eventTriggerEvent(FName EventName, AActor *Other, APawn *EventInstigator)
{
    AActor_eventTriggerEvent_Parms Parms;
    Parms.EventName = EventName;
    Parms.Other = Other;
    Parms.EventInstigator = EventInstigator;
    ProcessEvent(FindFunctionChecked(NAME_TriggerEvent, 0), &Parms, 0);
}

// UntriggerEvent
__declspec(noinline) void AActor::eventUntriggerEvent(FName EventName, AActor *Other, APawn *EventInstigator)
{
    AActor_eventTriggerEvent_Parms Parms;
    Parms.EventName = EventName;
    Parms.Other = Other;
    Parms.EventInstigator = EventInstigator;
    ProcessEvent(FindFunctionChecked(NAME_UntriggerEvent, 0), &Parms, 0);
}

struct ASPawnAttaque_eventSetDesiredGlassValue_Parms {
    BYTE  Value;
    FLOAT Speed;
};

// SetDesiredGlassValue
__declspec(noinline) void ASPawnAttaque::eventSetDesiredGlassValue(BYTE Value, FLOAT Speed)
{
    ASPawnAttaque_eventSetDesiredGlassValue_Parms Parms;
    Parms.Value = Value;
    Parms.Speed = Speed;
    ProcessEvent(FindFunctionChecked(NAME_SetDesiredGlassValue, 0), &Parms, 0);
}

// Invalidate: the actor's cached render data is out of date.
// FAKEMATCH: the original (0x90de0) removes the actor from the actor list of each of its leaves, as
// in versus_vd3_item_0329.cpp. DestroyActor is a stand-in call: retail destroys nothing here.
__declspec(noinline) void AActor::Invalidate()
{
    RenderRevision++;
    if (AntiPortal) {
        for (INT i = 0; i < Leaves.Num(); i++)
            XLevel->DestroyActor(this, Leaves(i));
    }
}

struct ASBasePawn_eventBeginPhosphoSkin_Parms {
    FLOAT Duration;
};

struct ASRemoveSpyBulletInteraction_eventReplicateMate_Parms {
    ASBasePawn *NewMate;
};

// ReplicateMate
__declspec(noinline) void ASRemoveSpyBulletInteraction::eventReplicateMate(ASBasePawn *NewMate)
{
    ASRemoveSpyBulletInteraction_eventReplicateMate_Parms Parms;
    Parms.NewMate = NewMate;
    ProcessEvent(FindFunctionChecked(NAME_ReplicateMate, 0), &Parms, 0);
}
