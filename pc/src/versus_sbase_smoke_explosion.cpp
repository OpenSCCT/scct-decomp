// versus_sbase_smoke_explosion.cpp -- how a smoke grenade opens
// ULevel::SpawnActor was compiled with FName declared a structure.
struct FName;

#include "versus_sbase_mine_types.h"

// ASProjSmoke::Explode: puts a cloud of smoke just above the spot, lets
// every player hear it, and removes the grenade.
void ASProjSmoke::Explode(const FVector &HitLocation, const FVector &HitNormal)
{
    if (Exploded)
        return;
    Exploded = 1;
    if (SmokeLaunchEmitter) {
        GetLevel()->DestroyActor(SmokeLaunchEmitter, 0);
        SmokeLaunchEmitter = 0;
    }
    FLOAT Height = ((AActor *)ASSmokeEmitter::StaticClass()->Defaults)->CollisionHeight + 1.0f;
    // FAKEMATCH: the original has some test here that generates no code. This one is a guess.
    if (Role == ROLE_Authority && ASSmokeEmitter::StaticClass()) {
        Smoke = (ASSmokeEmitter *)GetLevel()->SpawnActor(ASSmokeEmitter::StaticClass(), NAME_None,
            FVector(HitLocation.X, HitLocation.Y, HitLocation.Z + Height),
            ((FVector &)HitLocation).Rotation(), 0, 0, 0, Owner, Instigator);
        Smoke->SoundOn = 1;
        for (AController *C = Level->ControllerList; C; C = C->nextController)
            if (C->bIsPlayer)
                C->CheckHearSound(this, 1, SoundExplode, FVector(1.5f, 150.0f, 1.0f), 150.0f, 1, 0);
    }
    GetLevel()->DestroyActor(this, 0);
}

// ASProjSmoke::HitWall: a grenade that was only dropped opens where it lands.
void ASProjSmoke::HitWall(const FVector &HitNormal, AActor *Wall)
{
    if (QuickLaunch) {
        if (!Exploded) {
            if (Role == ROLE_Authority)
                Explode(Location, GMath_Zero);
            else
                GetLevel()->DestroyActor(this, 0);
        }
    } else {
        ASProjGrenade::HitWall(HitNormal, Wall);
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_Smoke(ASProjSmoke *Grenade, FVector *V)
{
    Grenade->ASProjSmoke::Explode(V[0], V[1]);
    Grenade->ASProjSmoke::HitWall(V[0], Grenade);
}
