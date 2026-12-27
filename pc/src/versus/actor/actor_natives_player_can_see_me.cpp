// Work item 0104 (wave 3): Versus RVA 0xafe30-0xb012e.
// APawn-family ShouldTrace override, a probe-event forwarder, and
// AActor::execPlayerCanSeeMe with its TestCanSeeMe helper (LTCG).
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "../math/core_math.h"
#include "../object/field.h"
#include "../core/qword.h"
#include "controller.h"
#include "info.h"
#include "pawn.h"
#include "../script/frame.h"
#include "../object/uclass.h"

// UE2 FStateFrame: probe mask lives at +0x1c.
#pragma pack(push, 4)
#pragma pack(pop)

inline FLOAT Square(FLOAT A) { return A * A; }

class UFunction;

// UObject::IsA
inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    for (UField *TempClass = Class; TempClass; TempClass = TempClass->SuperField)
        if (TempClass == (UField *)SomeBase)
            return 1;
    return SomeBase == 0;
}

class ULevel
{
public:
    BYTE unk_0[0x190];
    DOUBLE TimeSeconds;
};

UBOOL TestCanSeeMe(APlayerController *Player, AActor *Actor);

enum ENetMode { NM_Standalone = 0, NM_DedicatedServer = 1, NM_ListenServer = 2, NM_Client = 3 };

// Class pushed to the IsA test in ShouldTrace (0x10cc1568); unnamed.
extern UClass Unnamed_10cc1568;

// RVA 0xafe30. Reflected vtable slot 43 of ASPawnAttaque (AActor::ShouldTrace
// in UE2); the override lives in the pawn hierarchy.
UBOOL APawn::ShouldTrace(AActor *SourceActor, DWORD TraceFlags)
{
    if (TraceFlags & 0x100)
        return 0;
    if (bOnlyAffectPawns && SourceActor && !SourceActor->IsKindOfClass(&Unnamed_10cc1568))
        return 0;
    if ((TraceFlags & 0x40) && SourceActor && !SourceActor->IsBlockedBy(this))
        return 0;
    if (TraceFlags & 0x8000)
        return bAcceptsProjectors;
    if ((TraceFlags & 0x2000) && StaticMesh && DrawType == 8)
        return 1;
    return TraceFlags & 1;
}

struct Probe144_Parms
{
    INT A;
};

// RVA 0x92e70 (LTCG: this in ESI), published in actor/actor_events.cpp.
__declspec(noinline) void AActor::eventAnimEnd(INT A)
{
    if (!StateFrame || (StateFrame->ProbeMask & ((QWORD)1 << 24)))
    {
        Probe144_Parms Parms;
        Parms.A = A;
        ProcessEvent(FindFunctionChecked(FName(NAME_AnimEnd)), &Parms);
    }
}

// RVA 0xafed0. Hands probe event 0x144 to the controller when it is probing
// for it, otherwise raises it on the pawn itself. Unnamed in the evidence.
void APawn::NotifyAnimEnd(INT A)
{
    if (Controller && Controller->IsProbing(FName(NAME_AnimEnd)))
    {
        Controller->eventAnimEnd(A);
        return;
    }
    if (!StateFrame || (StateFrame->ProbeMask & ((QWORD)1 << 24)))
    {
        Probe144_Parms Parms;
        Parms.A = A;
        ProcessEvent(FindFunctionChecked(FName(NAME_AnimEnd)), &Parms);
    }
}

// RVA 0xb0010 (LTCG: Player in EAX, Actor in ESI). UE2 TestCanSeeMe helper of
// execPlayerCanSeeMe. Near: 10 bytes differ, Player kept in EBX instead of EDI
// because the LineOfSightTo stand-in takes this in EBX where retail uses EDI.
__declspec(noinline) UBOOL TestCanSeeMe(APlayerController *Player, AActor *Actor)
{
    if (!Player)
        return 0;
    if (Player->GetViewTarget() == Actor)
        return 1;
    FLOAT DistSq = (Actor->Location - Player->ViewTarget->Location).SizeSquared();
    return (DistSq < 100000.0 * (Actor->CollisionRadius + 3.6))
        && (Player->bBehindView
            || Square(Player->Rotation.Vector() | (Actor->Location - Player->ViewTarget->Location)) >= 0.25f * DistSq)
        && Player->LineOfSightTo(Actor);
}

template <class T> inline T *Cast(UObject *Src)
{
    return Src && Src->IsA(T::StaticClass()) ? (T *)Src : 0;
}

// RVA 0xaff50. AActor::execPlayerCanSeeMe.
void AActor::execPlayerCanSeeMe(FFrame &Stack, void *Result)
{
    Stack.Code++;   // P_FINISH
    INT Seen = 0;
    if (Level->NetMode == NM_Standalone || Level->NetMode == NM_Client)
    {
        // Just check local player visibility.
        Seen = (XLevel->TimeSeconds - LastRenderTime < 0.1);
    }
    else
    {
        for (AController *Next = Level->ControllerList; Next; Next = Next->nextController)
        {
            if (Next->bIsAPlayerController && TestCanSeeMe(Cast<APlayerController>(Next), this))
            {
                Seen = 1;
                break;
            }
        }
    }
    *(DWORD *)Result = Seen;
}

// Scaffolding for the LTCG link, not part of the unit. Natives and virtuals
// are reached through their addresses in retail.
typedef void (AActor::*ActorNative)(FFrame &, void *);
typedef void (APawn::*PawnIntFunc)(INT);
ActorNative Driver_aff50() { return &AActor::execPlayerCanSeeMe; }
void Escape(void *);
#pragma inline_depth(0)
void Keep_NotifyAnimEnd(APawn *Object, INT Channel)
{
    Object->APawn::NotifyAnimEnd(Channel);
}
#pragma inline_depth()

PawnIntFunc Driver_afed0() { Escape((void *)&Keep_NotifyAnimEnd); return &APawn::NotifyAnimEnd; }
// Stand-in for AController::LineOfSightTo (RVA 0xf14a0), which retail links
// into the same LTCG image with a custom convention (this in EDI, arguments
// on the stack). Only its convention matters to the callers above; the body
// is filler that gives the optimiser a frame of similar shape.
UBOOL LOSCheck_Scaffold(AController *C, AActor *Other, AActor *View, FVector *Point, INT i);
__declspec(noinline) UBOOL AController::LineOfSightTo(AActor *Other, INT bUseLOSFlag)
{
    if (!Other)
        return 0;
    BYTE Scratch[0xa0];
    AActor *View = GetViewTarget();
    FVector ViewPoint = View->Location;
    AActor *Extra = *(AActor **)((BYTE *)this + 0x2fc);
    if (View == Extra)
        ViewPoint.Z += 1.0f;
    for (INT i = 0; i < bUseLOSFlag; i++)
    {
        if (LOSCheck_Scaffold(this, Other, View, &ViewPoint, i))
            return 1;
        if (LOSCheck_Scaffold(this, View, Other, (FVector *)Scratch, i + bUseLOSFlag))
            return 1;
    }
    return LOSCheck_Scaffold(this, Other, View, (FVector *)(Scratch + 4), bUseLOSFlag);
}

// UObject::IsProbing (RVA 0x40450, published in core/string_right.cpp),
// linked into the same image so the optimiser can see it does not write memory.
__declspec(noinline) UBOOL UObject::IsProbing(FName ProbeName) const
{
    return ProbeName.Index < 0x12c
        || ProbeName.Index >= 0x16c
        || !StateFrame
        || (StateFrame->ProbeMask & ((QWORD)1 << (ProbeName.Index - 0x12c)));
}
