// versus_actor_physics_link.cpp -- small callees of the actor movement code, linked in as context
//
// Their own units match elsewhere. Here they give the link the register conventions and the clobbered
// registers retail's callers rely on.
#define VERSUS_SCALE_VECTOR_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_PLUS_CALLED   // retail calls the copy out of line
#include "versus_actor_physics_layout.h"

// 0x50d30
__declspec(noinline) FVector FVector::SafeNormal() const
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum < 1.e-8f)
        return GMath_Zero;
    FLOAT Scale = 1.f / (FLOAT)sqrt(SquareSum);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

// 0xb0630. No evidence is recorded for the name TwoWallAdjust or for its parameters' names: neither
// the executable nor the script packages have it.
__declspec(noinline) void AActor::TwoWallAdjust(const FVector &DesiredDir, FVector &Delta,
                                                const FVector &HitNormal,
                                                const FVector &OldHitNormal, FLOAT HitTime)
{
    if ((OldHitNormal | HitNormal) <= 0.f) {
        FVector Dir = HitNormal ^ OldHitNormal;
        Dir = Dir.SafeNormal();
        Delta = Dir * ((Dir | Delta) * (1.f - HitTime));
        if ((Delta | DesiredDir) < 0.f)
            Delta = Delta * -1.f;
    } else {
        Delta = (Delta - HitNormal * (HitNormal | Delta)) * (1.f - HitTime);
        if ((Delta | DesiredDir) <= 0.f)
            Delta = GMath_Zero;
    }
}

// 0x12f760
__declspec(noinline) void AActor::eventHitWall(FVector HitNormal, AActor *HitWall)
{
    if (IsProbing(NAME_HitWall)) {
        struct FHitWallParms {
            FVector  HitNormal;
            AActor  *HitWall;
        } Parms;
        Parms.HitNormal = HitNormal;
        Parms.HitWall = HitWall;
        ProcessEvent(FindFunctionChecked(NAME_HitWall, 0), &Parms, 0);
    }
}

// 0x12f6f0
__declspec(noinline) UBOOL AController::eventNotifyHitWall(FVector HitNormal, AActor *HitActor)
{
    struct FNotifyHitWallParms {
        FVector  HitNormal;
        AActor  *HitActor;
        UBOOL    ReturnValue;
    } Parms;
    Parms.ReturnValue = 0;
    if (IsProbing(NAME_NotifyHitWall)) {
        Parms.HitNormal = HitNormal;
        Parms.HitActor = HitActor;
        ProcessEvent(FindFunctionChecked(NAME_NotifyHitWall, 0), &Parms, 0);
    }
    return Parms.ReturnValue;
}

// 0xafdf0
__declspec(noinline) UBOOL APawn::IsHumanControlled() const
{
    return Controller && Controller->bIsAPlayerController;
}
