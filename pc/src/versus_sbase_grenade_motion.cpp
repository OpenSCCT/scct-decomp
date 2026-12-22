// versus_sbase_grenade_motion.cpp -- how the grenades of SBase are launched and how they rebound
#include "versus_sbase_devices_layout.h"

#define MIN_LAUNCH_SPEED 210                // added to the speed the script passes

// ASProjGrenade::Launch: throws the grenade ahead of its bearer, whose own speed counts, or drops
// it from whatever the bearer stands on.
void ASProjGrenade::execLaunch(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Speed);
    P_GET_UBOOL(bQuick);
    P_FINISH;

    if (!bQuick) {
        FVector Direction = Rotation.Vector();
        FVector BearerDirection = Owner->Velocity;
        FLOAT BearerSpeed = BearerDirection.Size();
        if (BearerSpeed > 0.0f)
            BearerDirection *= 1.0f / BearerSpeed;
        Velocity = Direction
            * ((BearerDirection | Direction) * BearerSpeed + (Speed + MIN_LAUNCH_SPEED));
    } else if (Owner && Owner->Base) {
        if (Owner->Base->Velocity.Z > 100.0f)
            Velocity = Owner->Base->Velocity * 0.1f;
        Velocity.Z += Speed;
    }
    QuickLaunch = bQuick;
}

// ASProjGrenade::HitWall
void ASProjGrenade::execHitWall(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(HitNormal);
    P_GET_OBJECT(AActor, Wall);
    P_FINISH;

    HitWall(HitNormal, Wall);
}

// ASProjGrenade::ProcessTouch: rebounds from anything but the bearer that has just thrown it.
void ASProjGrenade::ProcessTouch(AActor *Other, const FVector &HitLocation,
                                 const FVector &HitNormal)
{
    if (!bAlreadyRebounded && Owner && Owner == Other)
        return;
    Velocity = (HitNormal * (Velocity | HitNormal) * -2.0f + Velocity) * ActorReboundFactor;
    Location = HitLocation;
    // FAKEMATCH: the original has no such parentheses; without them the compiler orders this
    // statement differently, for a reason not found.
    ProjectileSpeed = (Velocity.Size());
    bAlreadyRebounded = 1;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_GrenadeMotion(ASProjGrenade *Grenade, Native *Natives, FVector *V)
{
    Escape(GNatives);
    Escape(&GMath);
    Natives[0] = (Native)&ASProjGrenade::execLaunch;
    Natives[1] = (Native)&ASProjGrenade::execHitWall;
    Grenade->ASProjGrenade::ProcessTouch(Grenade, V[0], V[1]);
}
