// versus_sbase_game_play_object_script_call.cpp -- how a script object calls script functions by name
#include "versus_sbase_hud_layout.h"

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

class FOutputDevice {
public:
    virtual void Serialize(const TCHAR *Text, INT Event) = 0;
    virtual void Flush() = 0;
    void Logf(const TCHAR *Format, ...);
};
extern FOutputDevice *GLog;

// An entry of the name table.
struct FNameEntry {
    BYTE  unk_0[0xc];
    TCHAR Name[64];
};
extern TArray<FNameEntry *> FName_Names;

inline const TCHAR *GetNameText(FName Name) { return FName_Names(Name.Index)->Name; }

// ASGamePlayObject::CallScriptFunc: runs a script function of an object by its name.
void ASGamePlayObject::CallScriptFunc(UObject *Object, FName FunctionName, void *Parms)
{
    INT NoParms;
    void *Args = Parms ? Parms : &NoParms;
    UFunction *Function = CastFunction(Object->FindInStateOrClass(FunctionName, 0));
    if (Function)
        Object->ProcessEvent(Function, Args, 0);
    else
        GLog->Logf(L"WARNING: CallScriptFunc trying to call a non existent '%s' function",
                   GetNameText(FunctionName));
}

// Scaffolding for the link, not part of the unit.
void Driver_CallScriptFunc(ASGamePlayObject *Actor, UObject *Object, UObject *Other)
{
    INT Parms = 1;
    Actor->CallScriptFunc(Object, NAME_TakeDamage, &Parms);
    Actor->CallScriptFunc(Other, NAME_NotifyNoise, 0);
}
