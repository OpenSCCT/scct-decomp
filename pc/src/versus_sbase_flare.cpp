// versus_sbase_flare.cpp -- how the flare of SBase rebounds and what it does to what it hits
#include "versus_sbase_effect_projectiles.h"

// The parameters of the controllers' PawnTakeDamage, which begin as TakeDamage's do. The flare
// passes them to TakeDamage and leaves the last one unset.
struct APlayerController_eventPawnTakeDamage_Parms {
    INT     Damage;
    APawn  *EventInstigator;
    FVector HitLocation;
    FVector Momentum;
    DWORD   DamageType;
    INT     PillTag;
    INT     PercentDamageRefillable;
};

struct AActor_eventMakeNoise_Parms {
    FLOAT Loudness;
};

struct AProjectile_eventExplode_Parms {
    FVector HitLocation;
    FVector HitNormal;
};

// Has a grenade run MakeNoise on an object. The helper and its name are invented: retail keeps the
// parameter block in a slot of its own scope.
inline void CallMakeNoise(ASProjGrenade *Grenade, UObject *Object, FLOAT Loudness)
{
    AActor_eventMakeNoise_Parms Parms;
    Parms.Loudness = Loudness;
    Grenade->CallScriptFunc(Object, NAME_MakeNoise, &Parms);
}

// ASProjFlare::HitWall: hurts what it hits, makes it sound and bursts just off the wall.
void ASProjFlare::HitWall(const FVector &HitNormal, AActor *Wall)
{
    bAlreadyRebounded = 1;
    if (Role == ROLE_Authority) {
        if (Wall) {
            APlayerController_eventPawnTakeDamage_Parms Parms;
            Parms.Damage = (INT)Damage;
            Parms.Momentum = Velocity;
            Parms.Momentum.Normalize();
            Parms.Momentum = Parms.Momentum * MomentumTransfer;
            Parms.DamageType = MyDamageType;
            Parms.EventInstigator = Instigator;
            Parms.HitLocation = Location;
            Parms.PillTag = 0;
            CallScriptFunc(Wall, NAME_TakeDamage, &Parms);
        }
        CallMakeNoise(this, Wall, 1.0f);
    }
    if (Wall)
        BaseToFollow = Wall;
    AProjectile_eventExplode_Parms ExplodeParms;
    ExplodeParms.HitLocation = Location + HitNormal * ExploWallOut;
    ExplodeParms.HitNormal = HitNormal;
    CallScriptFunc(this, NAME_Explode, &ExplodeParms);
}

// ASProjFlare::ProcessTouch: rebounds from anything but the bearer that has just thrown it, and
// keeps no sideways speed.
void ASProjFlare::ProcessTouch(AActor *Other, const FVector &HitLocation, const FVector &HitNormal)
{
    if (!bAlreadyRebounded && Owner && Owner == Other)
        return;
    Velocity = (HitNormal * (Velocity | HitNormal) * -2.0f + Velocity) * ActorReboundFactor;
    Velocity.X = 0.0f;
    Velocity.Y = 0.0f;
    // FAKEMATCH: the original has no such parentheses; without them the compiler orders this
    // statement differently, as in ASProjGrenade::ProcessTouch (0x1b90f0).
    ProjectileSpeed = (Velocity.Size());
}
