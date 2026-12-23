// Work item 0053: Versus RVA 0x131260-0x1313a6 (Engine: script event thunks
// and AActor::execGetURLMap).
//   0x131260 AActor::eventTimer  LTCG: this in ESI
//   0x1312a0 APlayerController::eventPlayerTick  LTCG: this in ESI, arg on stack (ret 4)
//   0x1312e0 AController::eventMonitoredPawnAlert  LTCG: this in ESI
//   0x131300 APawn::eventUpdateEyeHeight  LTCG: this in ESI, arg on stack (ret 4)
//   0x131350 ALineOfSightTrigger::eventPlayerSeesMe LTCG: this in ESI, arg in EAX
//   0x131380 AActor::execGetURLMap      plain thiscall (vc70 /O2 /Gy)
// Their classes are the ones whose scripts declare the events.

#include "../build.h"
#include "../../unreal_containers.h"
#include "../core/unknown.h"
#include "../core/name.h"
#include "../core/output_device.h"
#include "../object/object.h"
#pragma pack(push, 4)

typedef unsigned __int64 QWORD;

#define RESULT_DECL void *const Result
#define P_FINISH Stack.Code++

struct FGuid;
class UStruct;
class UFunction;

struct FFrame : public FOutputDevice {
    UStruct *Node;           // +0x04
    UObject *Object;         // +0x08
    BYTE *Code;              // +0x0c
    BYTE *Locals;            // +0x10
};

struct FStateFrame : public FFrame {
    BYTE unk_14[0x08];       // +0x14
    QWORD ProbeMask;         // +0x1c
};

// UObject::IsProbing
inline UBOOL UObject::IsProbing(FName ProbeName) const
{
    return ProbeName.GetIndex() < NAME_ProbeFirst
        || ProbeName.GetIndex() >= NAME_ProbeEnd
        || !StateFrame
        || (StateFrame->ProbeMask & ((QWORD)1 << (ProbeName.GetIndex() - NAME_ProbeFirst)));
}

struct FURL {
    FString Protocol;        // +0x00
    FString Host;            // +0x0c
    INT Port;                // +0x18
    FString Map;             // +0x1c
};

class UEngine {
public:
    BYTE unk_00[0x13c];
};

class UGameEngine : public UEngine {
public:
    FURL LastURL;            // +0x13c (Map at +0x158)
};

class ULevel {
public:
    BYTE unk_00[0xf0];
    UEngine *Engine;         // +0xf0
};

class AActor : public UObject {
public:
    BYTE unk_28[0x1a4 - 0x28];
    ULevel *XLevel;          // +0x1a4

    void execGetURLMap(FFrame &Stack, RESULT_DECL);
    __declspec(noinline) void eventTimer();
};

class AController : public AActor {
public:
    __declspec(noinline) void eventMonitoredPawnAlert();
};

class APlayerController : public AController {
public:
    __declspec(noinline) void eventPlayerTick(FLOAT DeltaTime);
};

class APawn : public AActor {
public:
    __declspec(noinline) void eventUpdateEyeHeight(FLOAT DeltaTime);
};

class ALineOfSightTrigger : public AActor {
public:
    __declspec(noinline) void eventPlayerSeesMe(DWORD Arg);
};

// AActor::eventTimer (RVA 0x131260; probe event 0x134)
void AActor::eventTimer()
{
    if (IsProbing(NAME_Timer))
        ProcessEvent(FindFunctionChecked(NAME_Timer), 0);
}

// APlayerController::eventPlayerTick (RVA 0x1312a0; probe event 0x151)
void APlayerController::eventPlayerTick(FLOAT Arg)
{
    if (IsProbing(NAME_PlayerTick)) {
        struct { FLOAT Arg; } Parms;
        Parms.Arg = Arg;
        ProcessEvent(FindFunctionChecked(NAME_PlayerTick), &Parms);
    }
}

// AController::eventMonitoredPawnAlert (RVA 0x1312e0; event 0xe79)
void AController::eventMonitoredPawnAlert()
{
    ProcessEvent(FindFunctionChecked(NAME_MonitoredPawnAlert), 0);
}

// APawn::eventUpdateEyeHeight (RVA 0x131300; probe event 0x157)
void APawn::eventUpdateEyeHeight(FLOAT Arg)
{
    if (IsProbing(NAME_UpdateEyeHeight)) {
        struct { FLOAT Arg; } Parms;
        Parms.Arg = Arg;
        ProcessEvent(FindFunctionChecked(NAME_UpdateEyeHeight), &Parms);
    }
}

// ALineOfSightTrigger::eventPlayerSeesMe (RVA 0x131350; event 0x11f5)
void ALineOfSightTrigger::eventPlayerSeesMe(DWORD Arg)
{
    struct { DWORD Arg; } Parms;
    Parms.Arg = Arg;
    ProcessEvent(FindFunctionChecked(NAME_PlayerSeesMe), &Parms);
}

// AActor::execGetURLMap (RVA 0x131380)
void AActor::execGetURLMap(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(FString *)Result = ((UGameEngine *)XLevel->Engine)->LastURL.Map;
}

#pragma pack(pop)

// ---------------------------------------------------------------------------
// Scaffolding for the LTCG link, not part of the unit.
void Driver_131260(AActor *O) { O->eventTimer(); }
void Driver_1312a0(APlayerController *O, FLOAT X) { O->eventPlayerTick(X); }
void Driver_1312e0(AController *O) { O->eventMonitoredPawnAlert(); }
void Driver_131300(APawn *O, FLOAT X) { O->eventUpdateEyeHeight(X); }
void Driver_131350(ALineOfSightTrigger *O, DWORD X) { O->eventPlayerSeesMe(X); }
