// soft_body_actor_methods.cpp -- AESoftBodyActor: passing calls on to its body
#include "soft_body_actor_views.h"
#include "soft_body.h"

// AESoftBodyActor::Tick: moves the body when it was drawn lately
UBOOL AESoftBodyActor::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (SoftBody)
        SoftBody->UpdateIfRendered();
    return AActor::Tick(DeltaTime, TickType);
}

// AESoftBodyActor::VirtualSlot167: an actor that hangs on the body was hit
void AESoftBodyActor::VirtualSlot167(AActor *Other, const FVector &Momentum)
{
    if (SoftBody)
        SoftBody->HitAttachedActor(Other, Momentum);
}

// AESoftBodyActor::execSBBulletHit: the script's door to a bullet hitting the body. The name comes
// from the native table.
void AESoftBodyActor::execSBBulletHit(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(Momentum);
    P_FINISH;
    if (SoftBody)
        SoftBody->BulletHit(Momentum);
}

// AESoftBodyActor::execSBExplosionHit: the script's door to an explosion near the body. The name
// comes from the native table.
void AESoftBodyActor::execSBExplosionHit(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(Center);
    P_GET_VECTOR(Momentum);
    P_FINISH;
    if (SoftBody)
        SoftBody->ExplosionHit(Center, (INT)&Momentum);
}

// AESoftBodyActor::PostLoad: the actors it tells about a cut take no part in Havok's collisions
void AESoftBodyActor::PostLoad()
{
    AActor::PostLoad();
    for (INT i = 0; i < NotifyWhenCut.Num(); i++) {
        if (NotifyWhenCut(i))
            NotifyWhenCut(i)->ColFlagHavok = ECF_None;
    }
}

// AESoftBodyActor::GetEnvironmentBrightness: the script's 0..255 as 0..1
FLOAT AESoftBodyActor::GetEnvironmentBrightness() const { return EnvironmentBrightness / 255.f; }

// AESoftBodyActor::GetHDRBrightness: the script's 64 is 1
FLOAT AESoftBodyActor::GetHDRBrightness() const { return HDRBrightness / 64.f; }
