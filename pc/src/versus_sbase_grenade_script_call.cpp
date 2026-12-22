// versus_sbase_grenade_script_call.cpp -- how a grenade of SBase calls script functions by name
#include "versus_sbase_devices_layout.h"

UObject *__stdcall FindFieldInHash(UStruct *Struct, FFieldHash *Hash, FName InName);

inline UObject *UObject::FindInStateOrClass(FName InName, INT Global)
{
    if (StateFrame && StateFrame->StateNode && !Global) {
        UObject *Found = FindFieldInHash(StateFrame->StateNode, &StateFrame->StateNode->FieldHash,
                                         InName);
        if (Found)
            return Found;
    }
    return FindFieldInHash(Class, &Class->FieldHash, InName);
}

inline UFunction *CastFunction(UObject *Found)
{
    if (Found && (Found->GetClass()->ClassCastFlags & CLASS_IsAUFunction))
        return (UFunction *)Found;
    return 0;
}

// ASProjGrenade::CallScriptFunc: runs a script function of an object by its name, if it has one.
__declspec(noinline) void ASProjGrenade::CallScriptFunc(UObject *Object, FName FunctionName, void *Parms)
{
    INT NoParms;
    void *Args = Parms ? Parms : &NoParms;
    UFunction *Function = CastFunction(Object->FindInStateOrClass(FunctionName, 0));
    if (Function)
        Object->ProcessEvent(Function, Args, 0);
}

// Scaffolding for the link, not part of the unit.
void Driver_GrenadeScriptCall(ASProjGrenade *Grenade, UObject *Object, UObject *Other)
{
    INT Parms = 1;
    Grenade->CallScriptFunc(Object, NAME_TakeDamage, &Parms);
    Grenade->CallScriptFunc(Other, NAME_NotifyNoise, 0);
}
