// pawn_start_physics_link.cpp -- link context of startNewPhysics: a stand-in body for each
// movement mode, which gives the call the register that the retail function takes the pawn in
//
// None of the bodies is a reconstruction. Their statements are invented.
#define VERSUS_VECTOR_DIVIDE_BY_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_DIVIDE_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SUBTRACT_FROM_CALLED   // retail calls the copy out of line
#include "pawn_modes_layout.h"

INT Outside(ASBasePawn *Pawn, INT Value);

// FAKEMATCH: the original is 0x12e960, matched in actor/pawn_flying_physics.cpp.
__declspec(noinline) void ASBasePawn::physFlying(FLOAT DeltaTime, INT Iterations)
{
    INT Sum = 0;
    INT Product = 1;
    for (INT i = 0; i < Iterations; i++) {
        Sum += Outside(0, i);
        Product *= Outside(0, Sum);
        for (INT j = 0; j < Sum; j++)
            Product += Outside(0, i * j);
    }
    Outside(this, Sum - Product);
    Location.X += DeltaTime;
}

// FAKEMATCH: the original is 0x1cac40, matched in game/pawn/pawn_root_motion.cpp.
void ASBasePawn::physRootMotion(FLOAT DeltaTime)
{
    FVector ToTarget = vVandammePos - Location;
    FLOAT Distance = ToTarget.Size();
    FVector Step = ToTarget.SafeNormal() * (DeltaTime * 11.f);
    FVector Delta;
    if (Step.Size() < Distance && Distance > 0.1f)
        Delta = Step;
    else
        Delta = ToTarget;
    FVector OldLocation = Location;
    FCheckResult Hit(1.f);
    GetLevel()->MoveActor(this, Delta, Rotation, Hit);
    Velocity = (Location - OldLocation) * DeltaTime;
}

// FAKEMATCH: the original is 0x1d10c0, 4438 bytes, not matched.
void ASBasePawn::physOnPipe(FLOAT DeltaTime)
{
    FVector ToTarget = vVandammePos - Location;
    FLOAT Distance = ToTarget.Size();
    FVector Step = ToTarget.SafeNormal() * (DeltaTime * 12.f);
    FVector Delta;
    if (Step.Size() < Distance && Distance > 0.1f)
        Delta = Step;
    else
        Delta = ToTarget;
    FVector OldLocation = Location;
    FCheckResult Hit(1.f);
    GetLevel()->MoveActor(this, Delta, Rotation, Hit);
    Velocity = (Location - OldLocation) * DeltaTime;
}

// FAKEMATCH: the original is 0x1cf860, 1762 bytes, not matched.
__declspec(noinline) void ASBasePawn::physLinear(FLOAT DeltaTime, INT Iterations)
{
    for (INT i = Outside(0, 7); i > 0; i--) {
        Outside(this, i);
        Location.X += DeltaTime;
    }
}

// FAKEMATCH: the original is 0x1cf3e0, 997 bytes, not matched.
void ASBasePawn::physOnVerticalPlane(FLOAT DeltaTime, INT Iterations)
{
    FVector ToTarget = vVandammePos - Location;
    FLOAT Distance = ToTarget.Size();
    FVector Step = ToTarget.SafeNormal() * (DeltaTime * 14.f);
    FVector Delta;
    if (Step.Size() < Distance && Distance > 0.1f)
        Delta = Step;
    else
        Delta = ToTarget;
    FVector OldLocation = Location;
    FCheckResult Hit(1.f);
    GetLevel()->MoveActor(this, Delta, Rotation, Hit);
    Velocity = (Location - OldLocation) * DeltaTime;
}

// FAKEMATCH: the original is 0x1c9400, 5846 bytes, not matched.
__declspec(noinline) void ASBasePawn::physLedge(FLOAT DeltaTime, INT Iterations)
{
    INT Sum = 0;
    INT Product = 1;
    for (INT i = 0; i < Iterations; i++) {
        Sum += Outside(0, i);
        Product *= Outside(0, Sum);
        for (INT j = 0; j < Sum; j++)
            Product += Outside(0, i * j);
    }
    Outside(this, Sum + Product);
    Location.X += DeltaTime;
}

// FAKEMATCH: the original is 0x1d2220, matched in game/pawn/pawn_reposition_physics.cpp.
void ASBasePawn::physRepositionnal(FLOAT DeltaTime)
{
    FVector ToTarget = vVandammePos - Location;
    FLOAT Distance = ToTarget.Size();
    FVector Step = ToTarget.SafeNormal() * (DeltaTime * 16.f);
    FVector Delta;
    if (Step.Size() < Distance && Distance > 0.1f)
        Delta = Step;
    else
        Delta = ToTarget;
    FVector OldLocation = Location;
    FCheckResult Hit(1.f);
    GetLevel()->MoveActor(this, Delta, Rotation, Hit);
    Velocity = (Location - OldLocation) * DeltaTime;
}

// FAKEMATCH: the original is 0x1d2750, matched in game/pawn/pawn_follow_attacker.cpp.
__declspec(noinline) void ASBasePawn::physFollowParent(FLOAT DeltaTime, INT Iterations, INT Unknown)
{
    Outside(this, 1);
    Location.X += DeltaTime;
}

// FAKEMATCH: the original is 0x1d2a40, 2148 bytes, not matched.
void ASBasePawn::physOnLadder(FLOAT DeltaTime)
{
    FVector ToTarget = vVandammePos - Location;
    FLOAT Distance = ToTarget.Size();
    FVector Step = ToTarget.SafeNormal() * (DeltaTime * 18.f);
    FVector Delta;
    if (Step.Size() < Distance && Distance > 0.1f)
        Delta = Step;
    else
        Delta = ToTarget;
    FVector OldLocation = Location;
    FCheckResult Hit(1.f);
    GetLevel()->MoveActor(this, Delta, Rotation, Hit);
    Velocity = (Location - OldLocation) * DeltaTime;
}

// FAKEMATCH: the original is 0x1cff50, 4452 bytes, not matched.
void ASBasePawn::physOnPipeH(FLOAT DeltaTime)
{
    FVector ToTarget = vVandammePos - Location;
    FLOAT Distance = ToTarget.Size();
    FVector Step = ToTarget.SafeNormal() * (DeltaTime * 19.f);
    FVector Delta;
    if (Step.Size() < Distance && Distance > 0.1f)
        Delta = Step;
    else
        Delta = ToTarget;
    FVector OldLocation = Location;
    FCheckResult Hit(1.f);
    GetLevel()->MoveActor(this, Delta, Rotation, Hit);
    Velocity = (Location - OldLocation) * DeltaTime;
}
