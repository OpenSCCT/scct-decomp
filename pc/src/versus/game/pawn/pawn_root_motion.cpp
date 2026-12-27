// pawn_root_motion.cpp -- movement of a pawn by the root bone of its animation

#define VERSUS_VECTOR_DIVIDE_BY_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_DIVIDE_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SUBTRACT_FROM_CALLED   // retail calls the copy out of line
#include "pawn_root_motion.h"
#include "../../math/core_math.h"

enum { LOCKROOT_Rotation = 2 };         // name invented

// ASBasePawn::physRootMotion
void ASBasePawn::physRootMotion(FLOAT DeltaTime)
{
    USkeletalMesh *SkelMesh = Cast<USkeletalMesh>(Mesh);
    USkeletalMeshInstance *Instance = 0;
    if (SkelMesh) {
        SkelMesh->MeshGetInstance(this);
        Instance = Cast<USkeletalMeshInstance>(MeshInstance);
    }
    if (!Instance) {
        Velocity = GMath_Zero;
        Acceleration = GMath_Zero;
        return;
    }

    if (!Instance->bLockRoot)
        Instance->LockRootMotion(iLockRootMotionType);

    FLOAT Now = GetLevel()->TimeSeconds;
    if (Now < fLastRootMotionTimeCalled + 0.0001f)
        return;

    FVector OldLocation = Location;
    UBOOL bOldCollideWorld = bCollideWorld;
    UBOOL bOldCollideActors = bCollideActors;
    FCheckResult Hit(1.f);
    Instance->UpdateRootMotion(this, 0);
    vDeltaMove = Instance->ConsumeDelta();

    if (bUseRootMotionAdditionnalPhysics) {
        FRotator DeltaRotation;
        DeltaRotation = Instance->ConsumeYawDelta();
        switch (RootMotionAdditionnalPhysics) {
        case PHYS_Walking:
            if (iLockRootMotionType & LOCKROOT_Rotation)
                GetLevel()->MoveActor(this, FVector(0.f, 0.f, 0.f), Rotation + DeltaRotation, Hit);
            Rotation.Roll = 0;
            vDeltaMove.Z = 0.f;
            vDeltaMove /= DeltaTime;
            if (!Controller)
                physWalkingSimulated(DeltaTime, 0);
            else
                physWalking(DeltaTime, 0);
            break;
        case PHYS_Falling:
            if (!(iLockRootMotionType & LOCKROOT_Rotation))
                physFallingRotated(DeltaTime, 0, FRotator(0, 0, 0));
            else
                physFallingRotated(DeltaTime, 0, DeltaRotation);
            break;
        case PHYS_Flying:
            physFlying(DeltaTime, 0);
            break;
        case PHYS_OnPipe:
            Acceleration = GMath_Zero;
            physOnPipe(DeltaTime);
            bCollideActors = 0;
            bCollideWorld = 0;
            GetLevel()->MoveActor(this, vDeltaMove, Rotation + DeltaRotation, Hit);
            bCollideActors = bOldCollideActors;
            bCollideWorld = bOldCollideWorld;
            break;
        case PHYS_Linear:
            physLinear(DeltaTime, 0);
            break;
        case PHYS_OnVerticalPlane:
            physOnVerticalPlane(DeltaTime, 0);
            break;
        case PHYS_Ledge:
            physLedge(DeltaTime, 0);
            break;
        case PHYS_Vandamme:
            physVandamme(DeltaTime, 0);
            break;
        case PHYS_OnLadder:
            physOnLadder(DeltaTime);
            break;
        case PHYS_OnPipeH:
            physOnPipeH(DeltaTime);
            break;
        case PHYS_None:
            GetLevel()->MoveActor(this, FVector(0.f, 0.f, vDeltaMove.Z), Rotation, Hit);
            if (iLockRootMotionType & LOCKROOT_Rotation)
                GetLevel()->MoveActor(this, FVector(vDeltaMove.X, vDeltaMove.Y, 0.f),
                                      Rotation + DeltaRotation, Hit);
            else
                GetLevel()->MoveActor(this, FVector(vDeltaMove.X, vDeltaMove.Y, 0.f), Rotation,
                                      Hit);
            break;
        }
    } else {
        SetCollision(0, bBlockActors, bBlockPlayers);
        bCollideWorld = 0;
        if (!(iLockRootMotionType & LOCKROOT_Rotation)) {
            GetLevel()->MoveActor(this, vDeltaMove, Rotation, Hit);
        } else {
            FRotator DeltaRotation;
            DeltaRotation = Instance->ConsumeYawDelta();
            GetLevel()->MoveActor(this, vDeltaMove, Rotation + DeltaRotation, Hit);
        }
        bCollideWorld = bOldCollideWorld;
        SetCollision(bOldCollideActors, bBlockActors, bBlockPlayers);
    }

    if (!bJustTeleported && (Role != ROLE_SimulatedProxy || bUseRootMotionAdditionnalPhysics))
        Velocity = (Location - OldLocation) / (Now - fLastRootMotionTimeCalled);
    fLastRootMotionTimeCalled = Now;
}

void Escape(void *);

// Scaffolding for the link, not part of the unit.
void Driver_RootMotion(ASBasePawn *Pawn, FLOAT DeltaTime)
{
    Escape((void *)&GMath_Zero);
    Pawn->physRootMotion(DeltaTime);
}

// The link reads the functions below as context. Other sources record them.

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
