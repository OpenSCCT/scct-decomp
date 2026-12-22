// versus_actor_event_tick.cpp -- AActor::eventTick: sends the script its Tick event
#include "versus_build.h"
#include "unreal_types.h"

typedef unsigned __int64 QWORD;

enum EName {
    NAME_PROBEMIN = 0x12c,      // the first of the names that have a bit in the probe mask
    NAME_Tick     = 0x150
};

class FName {
public:
    FName(EName Name) : Index(Name) {}
    INT Index;
};

class UObject;
class UFunction;

struct FScriptDelegate {
    UObject *Object;
    INT      FunctionName;
};

// The members keep the four-byte alignment of the engine's structures.
#pragma pack(push, 4)
struct FStateFrame {
    BYTE  unk_0[0x1c];
    QWORD ProbeMask;
};
#pragma pack(pop)

class UObject {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result = 0);
    virtual void ProcessDelegate(FName DelegateName, FScriptDelegate *Delegate, void *Parms,
                                 void *Result = 0);

    INT          Index;
    BYTE         unk_8[0x4];
    FStateFrame *StateFrame;    // set while the object runs state code
    BYTE         unk_10[0x28 - 0x10];

    UFunction *FindFunctionChecked(FName InName, INT Global = 0);
    UBOOL IsProbing(FName ProbeName)
    {
        return !StateFrame
               || (StateFrame->ProbeMask & ((QWORD)1 << (ProbeName.Index - NAME_PROBEMIN)));
    }
};

// Engine.Actor
struct AActor_eventTick_Parms {
    FLOAT DeltaTime;
};
class AActor : public UObject {
public:
    void eventTick(FLOAT DeltaTime);
};

// AActor::eventTick
void AActor::eventTick(FLOAT DeltaTime)
{
    AActor_eventTick_Parms Parms;
    if (IsProbing(NAME_Tick)) {
        Parms.DeltaTime = DeltaTime;
        ProcessEvent(FindFunctionChecked(NAME_Tick), &Parms);
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_EventTick(AActor **Actors, FLOAT *Times)
{
    for (INT i = 0; i < 4; i++)
        Actors[i]->eventTick(Times[i]);
}
