// versus_magic_event_link.cpp -- link context of versus_magic_event.cpp, not recorded: the
// functions it calls. Retail calls the event sender from more places than this link has, which
// noinline stands for. UpdateEventQueue is not matched yet: two operands of an address and the
// order of two loads differ.
#include "versus_sbase_items_helpers.h"

struct AActor_eventTriggerEvent_Parms {
    FName   EventName;
    AActor *Other;
    APawn  *EventInstigator;
};

// UntriggerEvent
__declspec(noinline) void AActor::eventUntriggerEvent(FName EventName, AActor *Other, APawn *EventInstigator)
{
    AActor_eventTriggerEvent_Parms Parms;
    Parms.EventName = EventName;
    Parms.Other = Other;
    Parms.EventInstigator = EventInstigator;
    ProcessEvent(FindFunctionChecked(NAME_UntriggerEvent, 0), &Parms, 0);
}

// ASMagicEvent::UpdateEventQueue: sends the queued events whose time has come.
void ASMagicEvent::UpdateEventQueue()
{
    for (INT i = 0; i < EventQueue.Num();) {
        if (EventQueue(i).Time <= XLevel->TimeSeconds) {
            SendEvent(EventQueue(i).Event, EventQueue(i).Other, EventQueue(i).EventInstigator);
            EventQueue.Remove(i);
        } else {
            i++;
        }
    }
}
