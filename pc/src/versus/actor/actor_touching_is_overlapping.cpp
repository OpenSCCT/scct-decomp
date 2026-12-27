// Work item w3 0056: Versus RVA 0x905c0, reflected vtable slot 45 of AActor
// and its subclasses. The body follows Unreal Engine 2's
// AActor::IsOverlapping(AActor* Other, FCheckResult* Hit): brush/level/self
// rejection, owner and collision-class filters, a primitive encroachment
// test when either actor is an encroacher, otherwise the cylinder test.
// Compiled with VC7.0 /GL and linked with /LTCG (its small callees take their
// arguments in EAX/EDX). Field names past Unreal's known ones are neutral.
#include "../build.h"
#include "../../unreal_types.h"
#include "../math/core_math.h"
#include "../object/stock_class_objects.h"
#include "../level/primitive.h"
#include "actor.h"
#include "info.h"
#include "actor_moving_mesh.h"
#include "actor_volume_brush.h"
#include "actor_is_brush.h"
#include "../object/uclass.h"


// The check result; only the three dwords at +0x2c are set by its
// constructor in this build.
struct FCheckResult
{
    DWORD Unk00[11];
    DWORD Unk2c;
    DWORD Unk30;
    DWORD Unk34;
    FCheckResult() : Unk2c(0), Unk30(0), Unk34(0) {}
};

// UClass; this build tests class inheritance with per-class numbers: a class
// derives from another when its +0x110 value is a multiple of the other's
// +0x10c value.

// Static class objects passed to IsA (0x10cc1568 and 0x10cc03e8).
extern UClass Unnamed_10cc1568;

__declspec(noinline) UBOOL UObject::IsA(UClass*SomeBase) const
{
    if (!SomeBase || Class == SomeBase)
        return 1;
    return Class->PrimeProduct % SomeBase->Prime == 0;
}

static inline UBOOL SharesUnk200(const AActor* A, const AActor* B)
{
    return A && B && A->JoinedTag == B->JoinedTag && A->JoinedTag;
}

UBOOL AActor::IsJoinedTo(const AActor* TestOwner) const
{
    for (const AActor* Arg = this; Arg; Arg = Arg->Base)
    {
        if (Arg == TestOwner || SharesUnk200(Arg, TestOwner))
            return 1;
    }
    return 0;
}

UBOOL AActor::IsOverlapping(AActor* Other, FCheckResult* Hit)
{
    if ((IsBrush() && Other->IsBrush()) || Other == (AActor *)Level)
        return false;
    if (this == Other)
        return 0;

    if (IsMovingMesh() && Other->IsMovingMesh())
        return 0;
    if (IsJoinedTo(Other) || Other->IsJoinedTo(this))
        return 0;

    if (bOnlyAffectPawns && !Other->IsA(&Unnamed_10cc1568))
        return 0;
    if (Other->bOnlyAffectPawns && !IsA(&Unnamed_10cc1568))
        return 0;

    if (!bBlockNonZeroExtentTraces && !(Class->ClassFlags & 0x400000))
        return 0;
    if (!Other->bBlockNonZeroExtentTraces && !(Other->Class->ClassFlags & 0x400000))
        return 0;

    AActor* PrimitiveActor;
    AActor* BoxActor;
    if (IsA(&AProjector_PrivateStaticClass))
    {
        PrimitiveActor = this;
        BoxActor = Other;
    }
    else if (Other->IsA(&AProjector_PrivateStaticClass))
    {
        PrimitiveActor = Other;
        BoxActor = this;
    }
    else if (IsVolumeBrush())
    {
        PrimitiveActor = this;
        BoxActor = Other;
    }
    else if (Other->IsVolumeBrush())
    {
        PrimitiveActor = Other;
        BoxActor = this;
    }
    else if (IsMovingMesh())
    {
        PrimitiveActor = this;
        BoxActor = Other;
    }
    else if (Other->IsMovingMesh())
    {
        PrimitiveActor = Other;
        BoxActor = this;
    }
    else
    {
        // Cylinder overlap.
        FLOAT DZ = Location.Z - Other->Location.Z;
        FLOAT H = Other->CollisionHeight + CollisionHeight;
        if (!(DZ * DZ < H * H))
            return 0;
        FLOAT DX = Location.X - Other->Location.X;
        FLOAT DY = Location.Y - Other->Location.Y;
        FLOAT R = Other->CollisionRadius + CollisionRadius;
        if (!(DX * DX + DY * DY < R * R))
            return 0;
        return 1;
    }

    FCheckResult TestHit;
    if (Hit == 0)
        Hit = &TestHit;
    FVector Extent = BoxActor->GetPrimitive()->GetEncroachExtent(BoxActor);
    if (Extent.Z == 0.f)
        Extent.Z = 1.f;
    return PrimitiveActor->GetPrimitive()->PointCheck(*Hit, PrimitiveActor,
        BoxActor->GetPrimitive()->GetEncroachCenter(BoxActor), Extent, 0) == 0;
}

// Scaffolding for the link, not part of the unit: retail calls the function
// through the vtable; constructing an actor here makes the unit emit it.
inline void* operator new(unsigned int, void* Where) { return Where; }
void Escape(void*);
#pragma inline_depth(0)
void Keep_IsOverlapping(AActor *Object, AActor *Other, FCheckResult *Hit)
{
    Object->AActor::IsOverlapping(Other, Hit);
}
#pragma inline_depth()

void Driver_905c0(void* Mem, AActor* B, FCheckResult* Hit)
{
    // IsA is called from code the linker cannot see, which keeps it thiscall.
    UBOOL (UObject::*IsAPtr)(UClass *) const = &UObject::IsA;
    Escape(&IsAPtr);
    Escape((void *)&Keep_IsOverlapping);
    AActor* A = (AActor *)Mem;
    A->IsOverlapping(B, Hit);
}
