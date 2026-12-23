// fire_trace.cpp -- the visible trace a shot leaves on its way to the impact point
#define VERSUS_SCALE_VECTOR_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "effect_projectiles.h"

// The scaled vector, 0x40570.
FVector operator*(FLOAT Scale, const FVector &V);

// Distance: how far apart two points are. The name is ours; retail expands the function here.
inline FLOAT Distance(const FVector &To, const FVector &From)
{
    FLOAT X = To.X - From.X;
    FLOAT Y = To.Y - From.Y;
    FLOAT Z = To.Z - From.Z;
    return (FLOAT)sqrt(X * X + Y * Y + Z * Z);
}

// ASFireTrace::Tick: hides the trace when it has no impact point, has nearly reached it or has
// turned back. Otherwise the trace faces the impact point and flies on to it.
UBOOL ASFireTrace::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AActor::Tick(DeltaTime, TickType))
        return 0;

    if (ImpactLoc.X == 0.0 && ImpactLoc.Y == 0.0 && ImpactLoc.Z == 0.0) {
        bHidden = 1;
    } else if (Distance(ImpactLoc, Location) < 502.0f || Velocity.X * InitVelocity.X < 0.0f
        || Velocity.Y * InitVelocity.Y < 0.0f || Velocity.Z * InitVelocity.Z < 0.0f) {
        bHidden = 1;
        Velocity.X = 0.0f;
        Velocity.Y = 0.0f;
        Velocity.Z = 0.0f;
    } else {
        bHidden = 0;
        FCheckResult Hit(1.0f, 0);
        XLevel->MoveActor(this, *GMath_Zero.Vector, (ImpactLoc - Location).Rotation(), Hit, 0, 0, 0, 0,
                          0);
        InitVelocity = Velocity = FTSpeed * (ImpactLoc - Location).SafeNormal();
    }
    return 1;
}
