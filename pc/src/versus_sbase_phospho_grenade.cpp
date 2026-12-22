// versus_sbase_phospho_grenade.cpp -- how the phosphorus grenade of SBase bursts, and the tick of
// the cloud it leaves

// ULevel::SpawnActor was compiled with FName declared a structure.
struct FName;

#include "versus_sbase_effect_projectiles.h"

// ASProjPhospho::Explode: replaces the launch smoke with a phosphorus cloud and tells every player
// controller of the bang. The cloud is turned by the place of the hit, not by its normal.
void ASProjPhospho::Explode(const FVector &HitLocation, const FVector &HitNormal)
{
    if (Exploded)
        return;
    Exploded = 1;
    if (SmokeLaunchEmitter) {
        GetLevel()->DestroyActor((AActor *)SmokeLaunchEmitter, 0);
        SmokeLaunchEmitter = 0;
    }
    if (Role == ROLE_Authority) {
        Smoke = (ASPhosphoEmitter *)GetLevel()->SpawnActor(
            ASPhosphoEmitter::StaticClass(), NAME_None, HitLocation,
            ((FVector &)HitLocation).Rotation(), 0, 0, 0, Owner, Instigator);
        FVector Parameters(1.0f, 150.0f, 1.0f);
        for (AController *C = Level->ControllerList; C; C = C->nextController)
            if (C->bIsPlayer)
                C->CheckHearSound(this, 1, SoundExplode, Parameters, 150.0f, 1, 0);
    }
    GetLevel()->DestroyActor(this, 0);
}

// ASProjPhospho::HitWall: bursts where it is on the server, vanishes on a client.
void ASProjPhospho::HitWall(const FVector &HitNormal, AActor *Wall)
{
    if (Exploded)
        return;
    if (Role == ROLE_Authority)
        Explode(Location, GMath_Zero);
    else
        XLevel->DestroyActor(this, 0);
}

// ASPhosphoEmitter::Tick
UBOOL ASPhosphoEmitter::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AEmitter::Tick(DeltaTime, TickType))
        return 0;
    AffectPawns();
    return 1;
}
