// switch_object_trigger.cpp -- AESwitchObject: the event that the switch sends to its objects
#include "../../object/class.h"
#include "../../script/script_frame.h"
#include "switch_object.h"
#include "trigger_event_call.h"

// AESwitchObject::TriggerAll: overrides the virtual function in slot 180. Tells the linked objects how the switch
// stands.
void AESwitchObject::TriggerAll()
{
    static FName s_SwitchOn(L"SwitchOn", FNAME_Intrinsic);
    static FName s_SwitchOff(L"SwitchOff", FNAME_Intrinsic);
    static FName s_SwitchDestructed(L"SwitchDestructed", FNAME_Intrinsic);
    FName Event = NAME_None;
    if (!HasPower())
        Event = s_SwitchOff;
    else
        Event = eState == SWOBJ_On ? s_SwitchOn
            : eState == SWOBJ_Off ? s_SwitchOff
            : eState == SWOBJ_Malfunction ? s_SwitchOff
            : eState == SWOBJ_Destructed ? s_SwitchDestructed
            : NAME_None;
    for (INT i = 0; i < TriggeredObjects.Num(); i++) {
        if (TriggeredObjects(i))
            ((AActorTriggerEvent *)TriggeredObjects(i))->TriggerOutside(this, mEventInstigator, Event);
    }
}
