// Work item 0219 (w3): Versus RVA 0xedce0-0xede92.
// Six script event thunks (UnrealScript-generated eventXxx wrappers) on
// UObject-derived classes, compiled with /GL (this in ESI or EDI). The owning
// classes are not recovered; the retail name table gives the events' names.
// 0xedd30/0xedd70/0xeddb0 are probe events guarded by an inline IsProbing
// test (StateFrame->ProbeMask is a QWORD; the first probe name is Spawned).
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_names.h"

typedef unsigned __int64 QWORD;

class FString {
public:
    TCHAR *Data;
    INT ArrayNum;
    INT ArrayMax;
    FString() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FString();
    FString &operator=(const FString &Other);
};

struct FStateFrame {
    BYTE unk_0[0x1c];
    QWORD ProbeMask;
};

class UFunction;

class UObject {
public:
    INT Index;
    UObject *HashNext;
    FStateFrame *StateFrame;

    virtual ~UObject();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result = 0);
    UFunction *FindFunctionChecked(FName InName, INT Global = 0);
    UBOOL IsProbing(FName ProbeName)
    {
        return ProbeName.GetIndex() < NAME_ProbeFirst
            || ProbeName.GetIndex() >= NAME_ProbeEnd
            || !StateFrame
            || (StateFrame->ProbeMask & ((QWORD)1 << (ProbeName.GetIndex() - NAME_ProbeFirst)));
    }
};

// Owning class not recovered.
class UnnamedClass_edce0 : public UObject {
public:
    __declspec(noinline) void eventUnnamed_edce0(BYTE Value);
    __declspec(noinline) void eventUnnamed_edd10();
    __declspec(noinline) void eventUnnamed_edd30();
    __declspec(noinline) void eventUnnamed_edd70();
    __declspec(noinline) void eventUnnamed_eddb0();
    __declspec(noinline) void eventUnnamed_eddf0(const FString &InValue, FString &OutValue);
};

void UnnamedClass_edce0::eventUnnamed_edce0(BYTE Value)
{
    struct UnnamedClass_edce0_eventUnnamed_edce0_Parms {
        BYTE Value;
    } Parms;
    Parms.Value = Value;
    ProcessEvent(FindFunctionChecked(NAME_InfoEventLAN), &Parms);
}

void UnnamedClass_edce0::eventUnnamed_edd10()
{
    ProcessEvent(FindFunctionChecked(NAME_SetInitialState), 0);
}

void UnnamedClass_edce0::eventUnnamed_edd30()
{
    if (IsProbing(NAME_PostBeginPlay))
        ProcessEvent(FindFunctionChecked(NAME_PostBeginPlay), 0);
}

void UnnamedClass_edce0::eventUnnamed_edd70()
{
    if (IsProbing(NAME_BeginPlay))
        ProcessEvent(FindFunctionChecked(NAME_BeginPlay), 0);
}

void UnnamedClass_edce0::eventUnnamed_eddb0()
{
    if (IsProbing(NAME_PreBeginPlay))
        ProcessEvent(FindFunctionChecked(NAME_PreBeginPlay), 0);
}

struct UnnamedClass_edce0_eventUnnamed_eddf0_Parms {
    FString InValue;
    FString OutValue;
    __declspec(noinline) ~UnnamedClass_edce0_eventUnnamed_eddf0_Parms() {}
};

void UnnamedClass_edce0::eventUnnamed_eddf0(const FString &InValue, FString &OutValue)
{
    UnnamedClass_edce0_eventUnnamed_eddf0_Parms Parms;
    Parms.InValue = InValue;
    Parms.OutValue = OutValue;
    ProcessEvent(FindFunctionChecked(NAME_InitGame), &Parms);
    OutValue = Parms.OutValue;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_edce0(UnnamedClass_edce0 *A, BYTE V) { A->eventUnnamed_edce0(V); }
void Driver_edd10(UnnamedClass_edce0 *A) { A->eventUnnamed_edd10(); }
void Driver_edd30(UnnamedClass_edce0 *A) { A->eventUnnamed_edd30(); }
void Driver_edd70(UnnamedClass_edce0 *A) { A->eventUnnamed_edd70(); }
void Driver_eddb0(UnnamedClass_edce0 *A) { A->eventUnnamed_eddb0(); }
void Driver_eddf0(UnnamedClass_edce0 *A, const FString &I, FString &O) { A->eventUnnamed_eddf0(I, O); }
