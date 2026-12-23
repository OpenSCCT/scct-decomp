// w3_item_0389.cpp -- Versus RVA 0x11db70-0x11dd5f (6 functions)

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../core/name.h"
#include "../math/core_math.h"
#include "../object/object.h"

typedef unsigned __int64 QWORD;

#define KINDA_SMALL_NUMBER (1.e-4f)

template<class T> inline T Abs(const T A)
{
    return (A >= (T)0) ? A : -A;
}

struct FGuid;
class UFunction;

#pragma pack(push, 4)
struct FStateFrame {
    BYTE  unk_0[0x1c];
    QWORD ProbeMask;
    INT   LatentAction;
};

// UObject::IsProbing
inline UBOOL UObject::IsProbing(FName ProbeName) const
{
    return (ProbeName.GetIndex() < NAME_ProbeFirst ||
            ProbeName.GetIndex() >= NAME_ProbeEnd ||
            !StateFrame ||
            (StateFrame->ProbeMask & ((QWORD)1 << (ProbeName.GetIndex() - NAME_ProbeFirst))));
}
#pragma pack(pop)

class AActor : public UObject {
public:
    BYTE    unk_28[0xe0];
    AActor *Owner;

    void eventBulletWentTru(AActor *Instigator, FVector HitLocation, FVector HitNormal,
                            FVector Momentum);
    BITFIELD eventEncroachingOn(AActor *Other);
    UBOOL IsOwnedBy(const AActor *TestOwner) const;
};

class AController : public AActor {
public:
    BITFIELD eventNotifyBump(AActor *Other);
};

// RVA 0x11db70: AActor::eventBulletWentTru
struct AActor_eventBulletWentTru_Parms {
    AActor *Instigator;
    FVector HitLocation;
    FVector HitNormal;
    FVector Momentum;
};

void AActor::eventBulletWentTru(AActor *Instigator, FVector HitLocation, FVector HitNormal,
                                FVector Momentum)
{
    AActor_eventBulletWentTru_Parms Parms;
    Parms.Instigator = Instigator;
    Parms.HitLocation = HitLocation;
    Parms.HitNormal = HitNormal;
    Parms.Momentum = Momentum;
    ProcessEvent(FindFunctionChecked(NAME_BulletWentTru), &Parms);
}

// RVA 0x11dbf0: AController::eventNotifyBump
struct AController_eventNotifyBump_Parms {
    AActor  *Other;
    BITFIELD ReturnValue;
};

BITFIELD AController::eventNotifyBump(AActor *Other)
{
    AController_eventNotifyBump_Parms Parms;
    Parms.ReturnValue = 0;
    if (IsProbing(NAME_NotifyBump)) {
        Parms.Other = Other;
        ProcessEvent(FindFunctionChecked(NAME_NotifyBump), &Parms);
    }
    return Parms.ReturnValue;
}

// RVA 0x11dc50: AActor::eventEncroachingOn
struct AActor_eventEncroachingOn_Parms {
    AActor  *Other;
    BITFIELD ReturnValue;
};

BITFIELD AActor::eventEncroachingOn(AActor *Other)
{
    AActor_eventEncroachingOn_Parms Parms;
    Parms.ReturnValue = 0;
    if (IsProbing(NAME_EncroachingOn)) {
        Parms.Other = Other;
        ProcessEvent(FindFunctionChecked(NAME_EncroachingOn), &Parms);
    }
    return Parms.ReturnValue;
}

// RVA 0x11dcb0: AActor::IsOwnedBy
UBOOL AActor::IsOwnedBy(const AActor *TestOwner) const
{
    for (const AActor *Arg = this; Arg; Arg = Arg->Owner) {
        if (Arg == TestOwner)
            return 1;
    }
    return 0;
}

// RVA 0x11dcd0: FVector::IsNearlyZero
UBOOL FVector::IsNearlyZero() const
{
    return Abs(X) < KINDA_SMALL_NUMBER &&
           Abs(Y) < KINDA_SMALL_NUMBER &&
           Abs(Z) < KINDA_SMALL_NUMBER;
}

// Scaffolding for LTCG links, not part of the unit.
#pragma inline_depth(0)
void Sink(INT);

void Driver_11db70(AActor *A, AActor *Instigator, FVector HitLocation, FVector HitNormal,
                   FVector Momentum)
{
    A->eventBulletWentTru(Instigator, HitLocation, HitNormal, Momentum);
    A->eventBulletWentTru(A, Momentum, HitLocation, HitNormal);
}

void Driver_11dbf0(AController *C, AActor *Other)
{
    Sink((INT)C->eventNotifyBump(Other));
    Sink((INT)C->eventNotifyBump(C));
}

void Driver_11dc50(AActor *A, AActor *Other)
{
    Sink((INT)A->eventEncroachingOn(Other));
    Sink((INT)A->eventEncroachingOn(A));
}

void Driver_11dcb0(const AActor *A, const AActor *B)
{
    Sink(A->IsOwnedBy(B));
    Sink(B->IsOwnedBy(A));
}

void Driver_11dd40(const FRotator *A, const FRotator *B)
{
    Sink(*A == *B);
    Sink(*B == *A);
}
#pragma inline_depth()
