// versus_sbase_camera_tick_link.cpp -- link context, not recorded: the event the camera's tick sends,
// whose register convention the link takes from its body

// ULevel::SpawnActor and eventTriggerEvent were compiled with FName declared a structure.
struct FName;

#include "versus_sbase_devices_layout.h"

// AActor::eventTriggerEvent (retail 0x186500)
struct AActor_eventTriggerEvent_Parms {
    FName   EventName;
    AActor *Other;
    APawn  *EventInstigator;
};

__declspec(noinline) void AActor::eventTriggerEvent(FName EventName, AActor *Other,
                                                    APawn *EventInstigator)
{
    AActor_eventTriggerEvent_Parms Parms;
    Parms.EventName = EventName;
    Parms.Other = Other;
    Parms.EventInstigator = EventInstigator;
    ProcessEvent(FindFunctionChecked(NAME_TriggerEvent, 0), &Parms, 0);
}
