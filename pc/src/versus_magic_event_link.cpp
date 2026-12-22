// versus_magic_event_link.cpp -- link context of versus_magic_event.cpp, not recorded: the event it
// sends. Retail calls it from more places than this link has, which noinline stands for.
#include "versus_sbase_items_helpers.h"

struct AActor_eventTriggerEvent_Parms {
    FName   EventName;
    AActor *Other;
    APawn  *EventInstigator;
};

// UntriggerEvent
__declspec(noinline) void AActor::eventUntriggerEvent(FName EventName, AActor *Other,
                                                      APawn *EventInstigator)
{
    AActor_eventTriggerEvent_Parms Parms;
    Parms.EventName = EventName;
    Parms.Other = Other;
    Parms.EventInstigator = EventInstigator;
    ProcessEvent(FindFunctionChecked(NAME_UntriggerEvent, 0), &Parms, 0);
}
