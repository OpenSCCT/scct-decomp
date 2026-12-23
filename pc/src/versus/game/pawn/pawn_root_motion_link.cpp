// pawn_root_motion_link.cpp -- link context of physRootMotion: the callees whose bodies give
// the calls their registers
#define VERSUS_VECTOR_DIVIDE_BY_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_DIVIDE_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SUBTRACT_FROM_CALLED   // retail calls the copy out of line
#include "../../math/core_math.h"

#include "pawn_root_motion.h"

INT Outside(ASBasePawn *Pawn, INT Value);

__declspec(noinline) FVector FVector::operator/(FLOAT Scale) const
{
    FLOAT RScale = 1.f / Scale;
    return FVector(X * RScale, Y * RScale, Z * RScale);
}

FVector FVector::operator/=(FLOAT V)
{
    FLOAT RV = 1.f / V;
    X *= RV;
    Y *= RV;
    Z *= RV;
    return *this;
}

// ConsumeYawDelta, retail 0xb7f30.
FRotator USkeletalMeshInstance::ConsumeYawDelta()
{
    INT Delta = OldRootRotation.Yaw - RootRotation.Yaw;
    OldRootRotation = RootRotation;
    UMeshAnimation *Anim = AnimLinkups[Channels->MeshAnimIndex].Anim;
    MotionChunk *Move;
    if (Anim && (Move = Anim->GetMovement(Channels->AnimSequence)) != 0 && Move->RootTrack.KeyPos.Num() == 0) {
        if (Channels->bMirror)
            Delta = -Delta;
    } else if (!Channels->bMirror) {
        Delta = -Delta;
    }
    return FRotator(0, Delta, 0);
}

// The movement modes below only give physRootMotion's calls their registers. Their bodies are
// invented.

// FAKEMATCH: the original is the retail body at 0x1c5db0, the walking without a controller.
__declspec(noinline) void ASBasePawn::physWalkingSimulated(FLOAT DeltaTime, INT Iterations)
{
    FVector ToTarget = vVandammePos - Location;
    FLOAT Distance = ToTarget.Size();
    FVector Step = ToTarget.SafeNormal() * (DeltaTime * 21.f);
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

// FAKEMATCH: the original is the retail body at 0x1d38d0, the falling with a turn.
__declspec(noinline) void ASBasePawn::physFallingRotated(FLOAT DeltaTime, INT Iterations,
                                                         FRotator DeltaRotation)
{
    for (INT i = Outside(0, 9); i > 0; i--) {
        Outside(this, i);
        Location.X += DeltaTime;
    }
    Rotation.Yaw = DeltaRotation.Yaw;
}

// FAKEMATCH: the original is the retail body at 0x12e960.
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

// FAKEMATCH: the original is the retail body at 0x1d10c0.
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

// FAKEMATCH: the original is the retail body at 0x1cf860.
__declspec(noinline) void ASBasePawn::physLinear(FLOAT DeltaTime, INT Iterations)
{
    for (INT i = Outside(0, 7); i > 0; i--) {
        Outside(this, i);
        Location.X += DeltaTime;
    }
}

// FAKEMATCH: the original is the retail body at 0x1cf3e0.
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

// FAKEMATCH: the original is the retail body at 0x1c9400.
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

// FAKEMATCH: the original is the retail body at 0x1d2220.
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

// FAKEMATCH: the original is the retail body at 0x1d2750.
__declspec(noinline) void ASBasePawn::physFollowParent(FLOAT DeltaTime, INT Iterations, INT Unknown)
{
    Outside(this, 1);
    Location.X += DeltaTime;
}

// FAKEMATCH: the original is the retail body at 0x1d2a40.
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

// FAKEMATCH: the original is the retail body at 0x1cff50.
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

// FAKEMATCH: the original is AActor::SetCollision (0x90130), as in actor/actor_set_collision.cpp.
// This body keeps its flag writes and has invented calls in place of the real ones.
__declspec(noinline) void AActor::SetCollision(UBOOL bNewCollideActors, UBOOL bNewBlockActors,
                                               UBOOL bNewBlockPlayers)
{
    ASBasePawn *Self = (ASBasePawn *)this;
    UBOOL bOldCollideActors = bCollideActors;
    if (bCollideActors)
        Outside(Self, 1);
    bCollideActors = bNewCollideActors;
    bBlockActors = bNewBlockActors;
    bBlockPlayers = bNewBlockPlayers;
    if (bCollideActors)
        Outside(Self, 2);
    if (!bOldCollideActors)
        Outside(Self, 3);
}
