// Work item 0048: Versus RVA 0x12f3f0-0x12f61d.
// AActor::physRootMotion and two AActor probe events (LTCG).

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "../math/core_math.h"
#include "../object/object.h"
#include "../core/qword.h"
#include "pawn.h"
#include "../script/frame.h"
#include "../object/uclass.h"

#pragma pack(push, 4)

// UObject::IsProbing
inline UBOOL UObject::IsProbing(FName ProbeName) const
{
    return (ProbeName.GetIndex() < NAME_ProbeFirst)
        || (ProbeName.GetIndex() >= NAME_ProbeEnd)
        || (!StateFrame)
        || (StateFrame->ProbeMask & ((QWORD)1 << (ProbeName.GetIndex() - NAME_ProbeFirst)));
}
#pragma pack(pop)

class UFunction;

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    for (UClass *TempClass = Class; TempClass; TempClass = TempClass->GetSuperClass())
        if (TempClass == SomeBase)
            return 1;
    return 0;
}

class UMeshInstance : public UObject
{
};

class UMesh : public UObject
{
public:
    UMeshInstance *MeshGetInstance(const AActor *Actor);
};

class USkeletalMesh : public UMesh
{
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class USkeletalMeshInstance : public UMeshInstance
{
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

template<class T> inline T *Cast(UObject *Src)
{
    return (Src && Src->IsA(T::StaticClass())) ? (T *)Src : 0;
}

struct FCheckResult
{
    FCheckResult *Next;
    AActor *Actor;
    FVector Location;
    FVector Normal;
    UObject *Primitive;
    FLOAT Time;
    INT Item;
    UObject *Material;
    INT unk_30;
    DWORD unk_34;

    FCheckResult(FLOAT InTime, FCheckResult *InNext = 0);
};

struct AActor_eventProbe137_Parms
{
    FVector V;
};

struct APawn_eventModifyVelocity_Parms
{
    FLOAT DeltaTime;
    FVector OldVelocity;
};

// RVA 0x12f3f0 (LTCG: this in EAX, DeltaTime on stack).
// Standard UE2 AActor::physRootMotion physics path: checks Mesh (+0x1bc)
// against PrivateStaticClass 0x10cc0a78, calls 0x109df4e0, checks MeshInstance
// (+0x1d4) against PrivateStaticClass 0x10cc0b90, clears bit 13 of +0x2f0,
// constructs FCheckResult(1.f) at 0x109927b0, and updates Velocity from
// (Location - OldLocation) / DeltaTime when bit 30 is clear.
void AActor::physRootMotion(FLOAT DeltaTime)
{
    USkeletalMesh *SkelMesh = Cast<USkeletalMesh>(Mesh);
    if (!SkelMesh)
    {
        Velocity = GMath_Zero;
        Acceleration = GMath_Zero;
        return;
    }
    SkelMesh->MeshGetInstance(this);
    USkeletalMeshInstance *SkelInst = Cast<USkeletalMeshInstance>(MeshInstance);
    if (!SkelInst)
    {
        Velocity = GMath_Zero;
        Acceleration = GMath_Zero;
        return;
    }
    FVector OldLocation = Location;
    UBOOL bOldCollideWorld = bCollideWorld;
    bCollideWorld = 0;
    FCheckResult Hit(1.f);
    if (!bJustTeleported)
    {
        Velocity = (Location - OldLocation) / DeltaTime;
    }
    bCollideWorld = bOldCollideWorld;
}

// RVA 0x12f560 (LTCG: this in ESI). Probe event for name index 0x137 (probe bit 11).
__declspec(noinline) void AActor::eventLanded(FVector V)
{
    if (IsProbing(NAME_Landed))
    {
        AActor_eventProbe137_Parms Parms;
        Parms.V = V;
        ProcessEvent(FindFunctionChecked(NAME_Landed), &Parms);
    }
}

// RVA 0x12f5c0 (LTCG: this in ESI). Probe event for name index 0x152 (probe bit 38).
__declspec(noinline) void APawn::eventModifyVelocity(FLOAT DeltaTime, FVector OldVelocity)
{
    if (IsProbing(NAME_ModifyVelocity))
    {
        APawn_eventModifyVelocity_Parms Parms;
        Parms.DeltaTime = DeltaTime;
        Parms.OldVelocity = OldVelocity;
        ProcessEvent(FindFunctionChecked(NAME_ModifyVelocity), &Parms);
    }
}

// Scaffolding for the LTCG link, not part of the unit. __declspec(noinline) on
// the two probe events stands in for retail call sites the LTCG inliner declined.
void Escape(void *);

void Driver_12f3f0(AActor *A, FLOAT DeltaTime)
{
    Escape((void *)&GMath_Zero);
    A->physRootMotion(DeltaTime);
}

void Driver_12f560(AActor *A, AActor *B, AActor *C, FVector V)
{
    A->eventLanded(V);
    B->eventLanded(V);
    C->eventLanded(V);
}

void Driver_12f5c0(APawn *A, APawn *B, APawn *C, FLOAT DeltaTime, FVector V)
{
    A->eventModifyVelocity(DeltaTime, V);
    B->eventModifyVelocity(DeltaTime, V);
    C->eventModifyVelocity(DeltaTime, V);
}
