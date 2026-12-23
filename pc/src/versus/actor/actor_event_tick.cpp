// actor_event_tick.cpp -- AActor::eventTick: sends the script its Tick event
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "../object/object.h"

typedef unsigned __int64 QWORD;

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

// UObject::IsProbing
inline UBOOL UObject::IsProbing(FName ProbeName) const
{
    return !StateFrame
           || (StateFrame->ProbeMask & ((QWORD)1 << (ProbeName.Index - NAME_ProbeFirst)));
}
#pragma pack(pop)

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
