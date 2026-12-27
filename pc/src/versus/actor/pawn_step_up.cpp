// pawn_step_up.cpp -- APawn::stepUp (Versus)
//
// The step height is Engine.Actor.MAXSTEPHEIGHT of the script package.

#include "../game/pawn/pawn_step_up.h"
#include "controller.h"

#define MAXSTEPHEIGHT 34.f

// APawn::stepUp: lifts the pawn over a low obstacle, moves it on and sets it down again, or
// slides it along the wall that stopped it. A pushable decoration slows a player by its mass.
void APawn::stepUp(const FVector &GravDir, const FVector &DesiredDir, FVector Delta,
                   FCheckResult &Hit)
{
    FVector Down = GravDir * MAXSTEPHEIGHT;

    if (Abs(Hit.Normal.Z) < 0.08f || Hit.Normal.Z >= 0.7f) {
        GetLevel()->MoveActor(this, -Down, Rotation, Hit);
        if (Delta.SizeSquared() < 0.009f)
            Delta = GMath_Zero;
        GetLevel()->MoveActor(this, Delta, Rotation, Hit);
    } else if (Physics != PHYS_Walking) {
        FVector Climb = Delta;
        Climb.Z += (FLOAT)sqrt(Delta.SizeSquared()) * Hit.Normal.Z;
        if (Climb.SizeSquared() < 0.009f)
            Climb = GMath_Zero;
        GetLevel()->MoveActor(this, Climb, Rotation, Hit);
    }

    if (Hit.Time < 1.f) {
        ADecoration *Decoration;
        if (Controller && Controller->bIsAPlayerController
            && (Decoration = (ADecoration *)Hit.Actor) != 0
            && ::IsA(Decoration, ADecoration::StaticClass()) && Decoration->bPushable
            && (Hit.Normal | DesiredDir) < -0.9f) {
            bNoVelocityUpdate = 1;
            Velocity *= Mass / (Mass + Decoration->Mass);
            processHitWall(Hit.Normal, Decoration);
            if (Physics == PHYS_Falling)
                return;
        } else if (Abs(Hit.Normal.Z) < 0.08f && Hit.Time * Delta.SizeSquared() > 144.f) {
            GetLevel()->MoveActor(this, Down, Rotation, Hit);
            stepUp(GravDir * (1.f - Hit.Time), DesiredDir, Delta * (1.f - Hit.Time), Hit);
            return;
        }

        processHitWall(Hit.Normal, Hit.Actor);
        if (Physics == PHYS_Falling)
            return;

        Hit.Normal.Z = 0.f;
        Hit.Normal = Hit.Normal.SafeNormal();
        FVector OldHitNormal = Hit.Normal;
        FVector OldDelta = Delta;
        Delta = (Delta - Hit.Normal * (Delta | Hit.Normal)) * (1.f - Hit.Time);
        if ((Delta | OldDelta) >= 0.f) {
            if (Delta.SizeSquared() < 0.009f)
                Delta = GMath_Zero;
            GetLevel()->MoveActor(this, Delta, Rotation, Hit);
            if (Hit.Time < 1.f) {
                processHitWall(Hit.Normal, Hit.Actor);
                if (Physics == PHYS_Falling)
                    return;
                TwoWallAdjust(DesiredDir, Delta, Hit.Normal, OldHitNormal, Hit.Time);
                if (Delta.SizeSquared() < 0.009f)
                    Delta = GMath_Zero;
                GetLevel()->MoveActor(this, Delta, Rotation, Hit);
            }
        }
    }
    GetLevel()->MoveActor(this, Down, Rotation, Hit);
}

// Scaffolding for the link, not part of the unit.
void Escape(const void *);
void Driver_StepUp(APawn *A, const FVector *G, const FVector *D, FVector Delta, FCheckResult *H)
{
    Escape(GMath_Zero.Vector);
    A->APawn::stepUp(*G, *D, Delta, *H);
    A->APawn::stepUp(*D, *G, Delta, *H);
    A->TwoWallAdjust(*D, Delta, *G, *D, 0.5f);
    A->TwoWallAdjust(*D, Delta, *D, *G, 0.5f);
}

// AActor::TwoWallAdjust has the body of the recorded unit at 0xb0630.

// The link reads the functions below as context. Other sources record them.

// AActor::TwoWallAdjust (0xb0630)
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
