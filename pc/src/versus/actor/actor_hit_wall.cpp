// actor_hit_wall.cpp -- AActor::processHitWall (0x12cd80): tells the script about a wall the
// actor ran into, unless the wall is a pawn.

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "../math/core_math.h"
#include "../object/object.h"
#include "../core/qword.h"
#include "pawn.h"
#include "../script/frame.h"
#include "../object/uclass.h"

typedef unsigned int UINT;

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)
extern "C" double __cdecl fabs(double);
#pragma intrinsic(fabs)

inline FLOAT Abs(FLOAT A) { return (FLOAT)fabs(A); }

class UPrimitive;
class UMaterial;
class UFunction;

struct FCheckResult
{
    FCheckResult *Next;     // 0x00
    AActor *Actor;          // 0x04
    FVector Location;       // 0x08
    FVector Normal;         // 0x14
    UPrimitive *Primitive;  // 0x20
    FLOAT Time;             // 0x24
    INT Item;               // 0x28
    UMaterial *Material;    // 0x2c
    INT unk_30;             // 0x30
    INT unk_34;             // 0x34

    FCheckResult(FLOAT InTime, FCheckResult *InNext = 0); // 0x927b0
};

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    return (!SomeBase || Class == SomeBase) ? 1 : ((Class->PrimeProduct % SomeBase->Prime) == 0);
}

class ULevel
{
public:
    UBOOL MoveActor(AActor *Actor, const FVector &Delta, const FRotator &NewRotation,
                    FCheckResult &Hit, UBOOL Test = 0, UBOOL IgnorePawns = 0,
                    UBOOL bIgnoreBases = 0, UBOOL bNoFail = 0, UBOOL bUnused = 0); // 0x11b780
    UBOOL SingleLineCheck(FCheckResult &Hit, AActor *SourceActor, const FVector &End,
                          const FVector &Start, DWORD TraceFlags,
                          const FVector &Extent = GMath_Zero); // 0x11d200
};

struct AActor_eventHitWall_Parms
{
    FVector HitNormal;
    AActor *HitWall;
};

// AActor::processHitWall, 0x12cd80
__declspec(noinline) void AActor::processHitWall(FVector &HitNormal, AActor *HitActor)
{
    if (!HitActor->IsA(APawn::StaticClass()))
        eventHitWall(HitNormal, HitActor);
}

// Callees defined here so LTCG assigns their retail register conventions.

// RVA 0x12f760
__declspec(noinline) void AActor::eventHitWall(FVector HitNormal, AActor *HitWall)
{
    AActor_eventHitWall_Parms Parms;
    Parms.HitNormal = HitNormal;
    Parms.HitWall = HitWall;
    if (!StateFrame || (StateFrame->ProbeMask & 0x200))
        ProcessEvent(FindFunctionChecked(NAME_HitWall), &Parms);
}

// Scaffolding for the link, not part of the unit.
void Driver_12cd80(AActor *Actor, FVector &HitNormal, AActor *Wall)
{
    Actor->AActor::processHitWall(HitNormal, Wall);
    Actor->eventHitWall(HitNormal, Wall);
}
