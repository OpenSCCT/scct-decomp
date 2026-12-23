// grenades.cpp -- the grenades and the clouds that they leave
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "effect_projectiles.h"
#include "../hud/damage_hud.h"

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

enum { TRACE_SprayBlocks = 0x86 };   // name invented
enum { SPAWNOFFENSE = 0, SPAWNDEFENSE = 1 };

// ASExtincteurEmitter::Tick: a defender who stands in the spray with nothing in between sees its
// effect on the screen.
UBOOL ASExtincteurEmitter::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AEmitter::Tick(DeltaTime, TickType))
        return 0;

    FCheckResult Hit(1.0f, 0);
    Level->FindLocalPlayerController();
    if (Level->LocalPlayerController
        && ((ASPlayerController *)Level->LocalPlayerController)->SPawnType == SPAWNDEFENSE
        && Level->LocalPlayerController->Pawn) {
        if ((Level->LocalPlayerController->Pawn->Location
             - (Location + Rotation.Vector() * 150.0f)).Size() < 130.0f) {
            XLevel->SingleLineCheck(Hit, this, Level->LocalPlayerController->Pawn->Location,
                                    Location + Rotation.Vector() * 180.0f, TRACE_SprayBlocks,
                                    GMath_Zero);
            if (Hit.Time == 1.0f)
                ((ASPlayerControllerDamageHud *)Level->LocalPlayerController)
                    ->ClientDamageHudEffect(7);
        }
    }
    return 1;
}
