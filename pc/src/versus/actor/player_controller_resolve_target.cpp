// Work item 0239: Versus RVA 0xf1110-0xf1491.
// Retail compiled this unit with VC7.0 /GL and linked it with /LTCG.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "../math/core_math.h"


template<class T> inline T Abs(const T A) { return (A >= (T)0) ? A : -A; }

struct FFrame;
class UFunction;

struct FStateFrame {
    BYTE unk_0[0x24];
    INT LatentAction;               // 0x24
};

class UObject {
public:
    virtual void Virtual00();
    virtual void Virtual04();
    virtual void Virtual08();
    virtual void Virtual0C();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result = 0);
    UFunction *FindFunctionChecked(FName InName, INT Global = 0);
};

// Placeholder virtual slots up to vtable offset 0x13c (names not recovered).
class UObjectSlots : public UObject {
public:
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual void VirtualSlot75();
    virtual void VirtualSlot76();
    virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();
    virtual UBOOL CheckVirtual140(); // vtable +0x140, name not recovered
};

class AActor : public UObjectSlots {
public:
    BYTE unk_4[0xc - 4];
    FStateFrame *StateFrame;        // 0x0c
    BYTE unk_10[0xe0 - 0x10];
    FRotator Rotation;              // 0xe0
    BYTE unk_ec[0x28c - 0xec];
    FRotator DesiredRotation;       // 0x28c
    BYTE unk_298[0x2e8 - 0x298];
    DWORD Flags2E8;                 // 0x2e8, bit 0x8000 tested (name not recovered)
    BYTE unk_2ec[4];
    DWORD Flags2F0;                 // 0x2f0, bit 0x40 tested (name not recovered)
    BYTE unk_2f4[0x2fc - 0x2f4];
};


class APawn : public AActor {
public:
    UBOOL ReachedDesiredRotation();
};

class AController : public AActor {
public:
    APawn *Pawn;                    // 0x2fc
    void execPollFinishRotation(FFrame &Stack, void *Result);
};

// Unnamed ASPlayerController members; ResolveTarget is slot 79 of its vtable.
class ASPlayerController : public AController {
public:
    BYTE unk_300[0x504 - 0x300];
    AActor *ResolvedTarget;         // 0x504
    AController *TargetController;  // 0x508
    void eventTargetChanged(AActor *NewTarget);
    AActor *ResolveTarget();
};

// Inlined into the poll below by the link-time optimiser.
UBOOL APawn::ReachedDesiredRotation()
{
    INT YawDiff = DesiredRotation.Yaw - (Rotation.Yaw & 65535);
    UBOOL bResult = Abs(YawDiff) < 2000;
    if (!bResult)
        bResult = Abs(YawDiff) > 63535;
    return bResult;
}

// RVA 0xf1110: latent poll for FinishRotation.
void AController::execPollFinishRotation(FFrame &Stack, void *Result)
{
    if (!Pawn || Pawn->ReachedDesiredRotation())
        StateFrame->LatentAction = 0;
}

// RVA 0xf13f0: ASPlayerController vtable slot 79.
AActor *ASPlayerController::ResolveTarget()
{
    if (TargetController) {
        AActor *OldTarget = ResolvedTarget;
        AActor *P = TargetController->Pawn;
        if (P) {
            if (!(P->Flags2E8 & 0x8000))
                ResolvedTarget = P;
            else
                ResolvedTarget = TargetController;
        } else if (!OldTarget) {
            ResolvedTarget = TargetController;
        }
        if (OldTarget != ResolvedTarget) {
            if (CheckVirtual140())
                return ResolvedTarget;
            eventTargetChanged(ResolvedTarget);
            return ResolvedTarget;
        }
    } else if (!ResolvedTarget) {
        if (Pawn && !(Pawn->Flags2E8 & 0x8000) && !(Pawn->Flags2F0 & 0x40)) {
            ResolvedTarget = Pawn;
            return Pawn;
        }
        ResolvedTarget = this;
    }
    return ResolvedTarget;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
struct TargetChanged_Parms { AActor *NewTarget; };
// Script event at RVA 0xf21a0 (work item 0242); kept out of line as in retail.
__declspec(noinline) void ASPlayerController::eventTargetChanged(AActor *NewTarget)
{
    TargetChanged_Parms Parms;
    Parms.NewTarget = NewTarget;
    ProcessEvent(FindFunctionChecked(FName(NAME_ClientSetViewTarget)), &Parms);
}
typedef void (AController::*ControllerNative)(FFrame &, void *);
void Driver_f1110() { ControllerNative N = &AController::execPollFinishRotation; Escape(&N); }
typedef AActor *(ASPlayerController::*ResolveFn)();
void Driver_f13f0() { ResolveFn F = &ASPlayerController::ResolveTarget; Escape(&F); }
