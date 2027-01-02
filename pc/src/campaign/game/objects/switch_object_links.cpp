// switch_object_links.cpp -- AESwitchObject: what the switch does to the objects that hang on it
#include "../../object/class.h"
#include "../../script/script_frame.h"
#include "motion_sensor.h"
#include "switch_object.h"

// AESwitchObject::SetMalfunctionning: overrides the virtual function in slot 170. The linked objects fail with the
// switch.
void AESwitchObject::SetMalfunctionning(UBOOL bOn)
{
    AEGameplayObject::SetMalfunctionning(bOn);
    MalfunctionAll();
}

// AESwitchObject::SetPower: overrides the virtual function in slot 174. Without power the switch is off.
void AESwitchObject::SetPower(UBOOL bOn, APawn *pawnInstigator)
{
    AEGameplayObject::SetPower(bOn, pawnInstigator);
    mEventInstigator = pawnInstigator;
    TriggerAll();
}

// AESwitchObject::SynchObjectState: gives the linked objects the state in which the switch starts.
void AESwitchObject::SynchObjectState()
{
    static FName s_Off(L"s_Off", FNAME_Intrinsic);
    UBOOL bOff = InitialState == s_Off;
    for (INT i = 0; i < TriggeredObjects.Num(); i++) {
        if (TriggeredObjects(i))
            TriggeredObjects(i)->ObjectState = bOff != 0;
    }
}

// AESwitchObject::MalfunctionAll: overrides the virtual function in slot 181. The linked objects fail, or work again.
void AESwitchObject::MalfunctionAll()
{
    for (INT i = 0; i < TriggeredObjects.Num(); i++) {
        AEGameplayObject *Object = (AEGameplayObject *)TriggeredObjects(i);
        if (Object && Object->bIsGamePlayObject) {
            if (bEEVActive)
                Object->eventSendInMalfunction();
            else
                Object->eventReturnFromMalfunctionning();
        }
    }
}

// AESwitchObject::GetFirstTriggeredObject: overrides the virtual function in slot 166.
AActor *AESwitchObject::GetFirstTriggeredObject()
{
    return TriggeredObjects.Num() > 0 ? TriggeredObjects(0) : 0;
}

// AESwitchObject::PostPropEditChange: overrides the virtual function in slot 17. The linked objects follow the state
// that the editor gives the switch.
void AESwitchObject::PostPropEditChange(FName ChangedProp)
{
    AEGameplayObject::PostPropEditChange(ChangedProp);
    static FName s_InitialState(L"InitialState", FNAME_Intrinsic);
    static FName s_TriggeredObjects(L"TriggeredObjects", FNAME_Intrinsic);
    if (ChangedProp == s_InitialState || ChangedProp == s_TriggeredObjects)
        SynchObjectState();
}
