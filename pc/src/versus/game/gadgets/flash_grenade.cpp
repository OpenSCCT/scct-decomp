// flash_grenade.cpp -- how the flash grenade of SBase meets walls and pawns, and its
// explosion

#include "flash_grenade.h"
#include "../../math/core_math.h"
#include "../../actor/event_parms.h"
#include "../objects/devices_layout.h"
#include "grenade_script_call.cpp"

enum { PHYS_None = 0 };
enum { SPAWNOFFENSE, SPAWNDEFENSE };
enum { TRACE_FlashBlocks = 0x80086 };       // name invented
enum { DAMAGE_Flash = 8 };                  // name invented

// ASProjFlashBang::Explode: tells every defender who can see the grenade and faces it.
void ASProjFlashBang::Explode(const FVector &HitLocation, const FVector &HitNormal)
{
    INT i = 0;

    if (SmokeLaunchEmitter) {
        GetLevel()->DestroyActor(SmokeLaunchEmitter, 0);
        SmokeLaunchEmitter = 0;
    }

    APlayerController_eventPawnTakeDamage_Parms Parms;
    Parms.Damage = 0;
    Parms.Momentum = GMath_Zero;
    Parms.InstigatedBy = Instigator;
    Parms.DamageType = DAMAGE_Flash;
    Parms.PillTag = 0;
    Parms.HitLocation = Location;
    Parms.PercentDamageRefillable = PercentDamageRefillable;

    while (i < GetLevel()->NetworkActors.Num()) {
        AActor *Actor = GetLevel()->NetworkActors(i++);
        if (!Actor || !IsKindOf(Actor, ASPlayerController::StaticClass()))
            continue;
        ASPlayerController *Controller = (ASPlayerController *)Actor;
        if (Controller->SPawnType != SPAWNDEFENSE || !Controller->SBPawn)
            continue;
        if ((Controller->SBPawn->Location - Location).Size() < Range) {
            ASBasePawn *Pawn = Controller->SBPawn;
            FVector Eye = Pawn->Location + GMath_UnitZ * Pawn->EyeHeight + Pawn->WalkBob;
            FCoords Coords = GMath.UnitCoords / Pawn->Rotation;
            FVector Direction = (Location - Eye).SafeNormalInPlace();
            if ((Direction | Coords.XAxis) > Controller->DES_fSeuilFlashBang_Cos) {
                FCheckResult Hit(1.0f, 0);
                GetLevel()->SingleLineCheck(Hit, Pawn, Pawn->Location, Location,
                                            TRACE_FlashBlocks, GMath_Zero);
                if (Hit.Time == 1.0)
                    CallScriptFunc(Controller, NAME_PawnTakeDamage, &Parms);
            }
        }
    }

    for (AController *C = Level->ControllerList; C; C = C->nextController)
        if (C->bIsPlayer)
            C->CheckHearSound(this, 1, SoundExplode, FVector(1.0f, 100.0f, 1.0f), 100.0f, 1, 0);

    // The rotation is that of the place, not of the normal.
    GetLevel()->SpawnActor(ASFlashBang::StaticClass(), NAME_None, HitLocation,
                           ((FVector &)HitLocation).Rotation(), 0, 0, 0, Owner, Instigator);
    GetLevel()->DestroyActor(this, 0);
}

// ASProjFlashBang::HitWall: a quick launch explodes at the first wall.
void ASProjFlashBang::HitWall(const FVector &HitNormal, AActor *Wall)
{
    if (QuickLaunch) {
        if (Role == ROLE_Authority)
            Explode(Location, GMath_Zero);
        else
            GetLevel()->DestroyActor(this, 0);
    } else {
        ASProjGrenade::HitWall(HitNormal, Wall);
    }
}

// ASProjFlashBang::ProcessTouch: explodes in front of a pawn and rebounds from anything else.
void ASProjFlashBang::ProcessTouch(AActor *Other, const FVector &HitLocation,
                                   const FVector &HitNormal)
{
    if (!Owner || Owner == Other)
        return;
    bAlreadyRebounded = 1;
    if (IsKindOf(Other, APawn::StaticClass())) {
        if (Role == ROLE_Authority) {
            bBounce = 0;
            SetPhysics(PHYS_None, 0, GMath_UnitZ);
            FVector Direction = Velocity.SafeNormal();
            Explode(Location - Direction * 100.0f, GMath_Zero);
        } else {
            GetLevel()->DestroyActor(this, 0);
        }
    } else {
        ASProjGrenade::ProcessTouch(Other, HitLocation, HitNormal);
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *);
void Driver_FlashGrenade(ASProjFlashBang *Grenade, FVector *V)
{
    Escape((void *)&GMath_UnitZ);
    Escape(&GMath);
    Grenade->ASProjFlashBang::Explode(V[0], V[1]);
    Grenade->ASProjFlashBang::HitWall(V[0], Grenade);
    Grenade->ASProjFlashBang::ProcessTouch(Grenade, V[0], V[1]);
}

// The link reads the functions below as context. Other sources record them.

// FVector::SafeNormalInPlace (retail 0x140e00)
__declspec(noinline) FVector FVector::SafeNormalInPlace()
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum >= 1.e-8f) {
        FLOAT Scale = 1.0f / appSqrt(SquareSum);
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return *this;
    }
    return GMath_Zero;
}

// FVector::SafeNormal (retail 0x50d30)
__declspec(noinline) FVector FVector::SafeNormal() const
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum < 1.e-8f)
        return GMath_Zero;
    FLOAT Scale = 1.0f / appSqrt(SquareSum);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

