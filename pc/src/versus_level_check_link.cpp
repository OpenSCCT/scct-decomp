// versus_level_check_link.cpp -- bodies the level's line and point checks need in the link
//
// Not a reconstruction and never a unit: the link takes register conventions from these bodies.
#define VERSUS_ROTATOR_ADD_TO_CALLED   // retail calls the copy out of line
#define VERSUS_ROTATOR_EQUAL_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SUBTRACT_FROM_CALLED   // retail calls the copy out of line
#include "versus_level_collision_layout.h"

extern "C" double sqrt(double);
#pragma intrinsic(sqrt)

struct AActor_eventBulletWentTru_Parms {
    AActor *Instigator;
    FVector HitLocation;
    FVector HitNormal;
    FVector Momentum;
};

extern FName ENGINE_BulletWentTru;

// 0x50d30
__declspec(noinline) FVector FVector::SafeNormal() const
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum < 1.e-8f)
        return GMath_Zero;
    FLOAT Scale = 1.f / (FLOAT)sqrt(SquareSum);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

// 0x11db70
__declspec(noinline) void AActor::eventBulletWentTru(AActor *Instigator, FVector HitLocation,
                                                     FVector HitNormal, FVector Momentum)
{
    AActor_eventBulletWentTru_Parms Parms;
    Parms.Instigator = Instigator;
    Parms.HitLocation = HitLocation;
    Parms.HitNormal = HitNormal;
    Parms.Momentum = Momentum;
    ProcessEvent(FindFunctionChecked(ENGINE_BulletWentTru, 0), &Parms, 0);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_LevelCheckLink(AActor *Actor, const FVector *V, FVector *Out)
{
    Out[0] = V[4].SafeNormal();
    Escape(Out);
    Out[1] = V[5].SafeNormal();
    Actor->eventBulletWentTru(Actor, V[0], V[1], V[2]);
    Actor->eventBulletWentTru(0, V[3], V[4], V[5]);
}
