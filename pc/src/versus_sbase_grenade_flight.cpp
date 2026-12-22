// versus_sbase_grenade_flight.cpp -- the flight of the grenades of SBase: how they spin and slow
// down, and how they rebound from walls
#include "versus_sbase_devices_layout.h"

extern "C" int __cdecl abs(int Value);
#pragma intrinsic(abs)

enum { PHYS_None = 0 };
enum { NM_DedicatedServer = 1 };
enum { PF_Sky = 0x80 };                     // name invented
enum { TRACE_GrenadeBlocks = 0x86 };        // name invented

#define GRENADE_SPIN_SPEED  20.0f           // names invented
#define GRENADE_FAST_FALL   400.0f

// AProjectile::Explode
void AProjectile::Explode(const FVector &HitLocation, const FVector &HitNormal)
{
    GetLevel()->DestroyActor(this, 0);
}

// ASProjGrenade::Tick: spins the grenade while it is fast, and lays it flat once it is slow.
UBOOL ASProjGrenade::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AActor::Tick(DeltaTime, TickType))
        return 0;
    FRotator NewRotation = Rotation;
    if (ProjectileSpeed > GRENADE_SPIN_SPEED) {
        // The yaw follows the pitch, and the pitch the new yaw.
        NewRotation.Yaw = (INT)(NewRotation.Pitch - DeltaTime * fVitesseRotationYaw) % 65536;
        NewRotation.Pitch = (INT)(NewRotation.Yaw - DeltaTime * fVitesseRotationPitch) % 65536;
        Rotation = NewRotation;
    } else {
        NewRotation.Pitch /= 2;
        Rotation = NewRotation;
        if (Physics != PHYS_None && abs(NewRotation.Pitch) < 2)
            Velocity = GMath_Zero;
    }
    return 1;
}

// ASProjGrenade::HitWall: the grenade explodes where the level is open sky, or where it comes to
// rest without a timer; otherwise it rebounds, and stops on a mover that pushes it.
void ASProjGrenade::HitWall(const FVector &HitNormal, AActor *Wall)
{
    if (Wall == GetLevel()->Actors(0)) {
        FCheckResult Hit(1.0f, 0);
        const FVector &Start = Location;
        GetLevel()->SingleLineCheck(Hit, this, Velocity + Start, Start, TRACE_GrenadeBlocks,
                                    GMath_Zero);
        if (!Hit.Actor
            || (Hit.Actor == Wall
                && (((UModel *)Hit.Primitive)->Surfs(
                        ((UModel *)Hit.Primitive)->Nodes(Hit.Item).iSurf).PolyFlags & PF_Sky))) {
            bBounce = 1;
            SetPhysics(PHYS_None, 0, GMath_UnitZ);
            if (Role == ROLE_Authority)
                Explode(Location, GMath_Zero);
            else
                GetLevel()->DestroyActor(this, 0);
        }
    }
    bAlreadyRebounded = 1;
    Velocity = (HitNormal * (HitNormal | Velocity) * -2.0f + Velocity) * WallReboundFactor;
    // FAKEMATCH: the original has no such parentheses; without them the compiler orders this
    // statement differently, for a reason not found.
    ProjectileSpeed = (Velocity.Size());
    if (ProjectileSpeed > GRENADE_SPIN_SPEED && Level->NetMode != NM_DedicatedServer
        && GetLevel()->Engine->Audio)
        GetLevel()->Engine->Audio->PlaySound(this, 1, SoundImpact, Location, 1.5f, 150.0f, 1.0f,
                                             0, 0, 0, -1);
    if (Velocity.Z > GRENADE_FAST_FALL) {
        Velocity.Z = (Velocity.Z + GRENADE_FAST_FALL) * 0.5;
    } else if (ProjectileSpeed < GRENADE_SPIN_SPEED && !TempsExplosion) {
        bBounce = 1;
        SetPhysics(PHYS_None, 0, GMath_UnitZ);
        if (Role == ROLE_Authority)
            Explode(Location, GMath_Zero);
        else
            GetLevel()->DestroyActor(this, 0);
    }
    if (Wall->bCollideActors && Wall->StaticMesh && Wall->bIsAMover && !bIgnoreEncroachers) {
        FVector Direction = Wall->Velocity;
        Direction.Normalize();
        if (appAbs(Direction | HitNormal) > 0.9f) {
            Velocity = GMath_Zero;
            bBounce = 0;
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *);
extern const FVector *GMathZero;
void Driver_GrenadeFlight(ASProjGrenade *Grenade, FVector *V)
{
    Escape(&GMathZero);
    Escape(&GMath);
    Grenade->AProjectile::Explode(V[0], V[1]);
    Grenade->ASProjGrenade::Tick(V->X, LEVELTICK_All);
    Grenade->ASProjGrenade::HitWall(V[0], Grenade);
}
