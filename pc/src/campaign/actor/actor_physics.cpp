// actor_physics.cpp -- AActor, APawn and AMover: how actors move by themselves, one function for each kind of physics
#include "../level/check_result.h"
#include "../level/level.h"
#include "../math/app_math.h"
#include "../mesh/skeletal_mesh.h"
#include "../object/class.h"
#include "../engine/rotation_component.h"
#include "controllers.h"
#include "level_infos.h"
#include "movers.h"
#include "pawns.h"
#include "volumes.h"

// AMover::physMover: carries a mover from its old place to that of the key frame it goes to. It goes on with the time
// that is left when it reaches the key. The name is that of Versus.
void AMover::physMover(FLOAT DeltaTime)
{
    FVector OldLocation = Location;
    INT KeyIndex = Clamp<INT>(KeyNum, 0, 8);
    FLOAT InitialTime = DeltaTime;

    while (bInterpolating && DeltaTime > 0.0f) {
        FLOAT NewAlpha = PhysAlpha + DeltaTime * PhysRate;
        if (NewAlpha > 1.0f) {
            DeltaTime *= (NewAlpha - 1.0f) / (NewAlpha - PhysAlpha);
            NewAlpha = 1.0f;
        } else {
            DeltaTime = 0.0f;
        }

        FLOAT GlideAlpha;
        if (MoverGlideType == MV_GlideByTime) {
            GlideAlpha = 3.0f * NewAlpha * NewAlpha - 2.0f * NewAlpha * NewAlpha * NewAlpha;
        } else {
            GlideAlpha = NewAlpha;
        }

        FCheckResult Hit(1.0f);
        if (GetLevel()->MoveActor(this,
                OldPos + (eventGetBasePos() + KeyPos[KeyIndex] - OldPos) * GlideAlpha - Location,
                OldRot + (BaseRot + KeyRot[KeyIndex] - OldRot) * GlideAlpha, Hit)) {
            PhysAlpha = NewAlpha;
            if (NewAlpha == 1.0f) {
                bInterpolating = 0;
                eventKeyFrameReached();
            }
        }
    }

    Velocity = (Location - OldLocation) / InitialTime;
}

// APawn::physPawnTrailer: keeps the pawn at the place of its base.
void APawn::physPawnTrailer(FLOAT DeltaTime)
{
    if (Base) {
        FVector NewLocation = Base->Location;
        FRotator NewRotation;
        if (bTrailerSameRotation) {
            NewRotation = Base->Rotation;
        } else {
            NewRotation = Rotation;
        }
        FCheckResult Hit(1.0f);
        GetLevel()->MoveActor(this, NewLocation - Location, NewRotation, Hit);
    }
}

// APawn::FindFloorAfterMove: steps up when the move ran into something, keeps the floor and tells the controller
// about it. A walking pawn is put down to the floor. The name is invented.
void APawn::FindFloorAfterMove(FCheckResult &Hit, UBOOL bWalking, const FVector &Move)
{
    if (Hit.Time < 1.0f) {
        if (bWalking) {
            StepUp(FVector(0, 0, -1), Move.UnsafeNormal(), Move * (1.0f - Hit.Time), Hit);
        }
        Floor = Hit.Normal;
        if (Floor.Z > 0.707f) {
            if (Controller && !bWalking) {
                Controller->eventNotifyLanded(Hit.Normal, Hit.Actor);
            }
        } else if (Controller && !bWalking) {
            Controller->eventNotifyHitWall(Hit.Normal, Hit.Actor);
        }
    } else {
        Floor = FVector(0, 0, 1);
    }

    UBOOL bNoFloor = GetLevel()->SingleLineCheck(Hit, this, Location - FVector(0, 0, 35), Location, 0x1f,
                                                 GetCylinderExtent());
    if (bWalking && !bNoFloor) {
        GetLevel()->MoveActor(this, FVector(0, 0, -35), Rotation, Hit);
    } else if (Controller && bWalking) {
        Controller->eventNoMoreFloor();
    }
}

// APawn::physLinear: moves the pawn by its acceleration, taken as a speed.
void APawn::physLinear(FLOAT DeltaTime)
{
    UBOOL bWalking = Controller && Controller->bWalkingBehaviour;
    if (Acceleration.IsZero()) {
        Velocity.X = Velocity.Y = Velocity.Z = 0.0f;
        FCheckResult Hit(1.0f);
        FVector Move = GDefaultVector;
        FindFloorAfterMove(Hit, bWalking, Move);
        return;
    }

    FVector Move = Acceleration * DeltaTime;
    FVector OldLocation = Location;
    FCheckResult Hit(1.0f);
    GetLevel()->MoveActor(this, Move, Rotation, Hit);
    FindFloorAfterMove(Hit, bWalking, Move);
    Velocity = (Location - OldLocation) / DeltaTime;
}

// APawn::IsCrouch: whether the cylinder of the pawn is that of a crouched one and smaller than when it stands.
UBOOL APawn::IsCrouch()
{
    return (CollisionHeight == CrouchHeight && CollisionHeight < StandHeight)
        || (CollisionRadius == CrouchRadius && CollisionRadius < StandRadius);
}

// AActor::MoveSmooth: moves the actor and lets it step up or slide along what it hits.
UBOOL AActor::MoveSmooth(FVector Delta)
{
    FCheckResult Hit(1.0f);
    UBOOL bMoved = GetLevel()->MoveActor(this, Delta, Rotation, Hit);
    if (Hit.Time < 1.0f) {
        FVector GravDir(0, 0, -1);
        if (PhysicsVolume->Gravity.Z > 0.0f) {
            GravDir.Z = 1.0f;
        }
        FVector DesiredDir = Delta.SafeNormal();
        FLOAT UpDown = DesiredDir | GravDir;
        if (Abs(Hit.Normal.Z) < 0.2f && UpDown < 0.5f && UpDown > -0.2f) {
            StepUp(GravDir, DesiredDir, Delta * (1.0f - Hit.Time), Hit);
        } else {
            FVector Adjusted = (Delta - Hit.Normal * (Delta | Hit.Normal)) * (1.0f - Hit.Time);
            if ((Delta | Adjusted) >= 0.0f) {
                FVector OldHitNormal = Hit.Normal;
                FVector DesiredDir = Delta.SafeNormal();
                GetLevel()->MoveActor(this, Adjusted, Rotation, Hit);
                if (Hit.Time < 1.0f) {
                    HitWallWhileSliding(Hit.Normal, Hit.Actor);
                    SlideAlongWalls(DesiredDir, Adjusted, Hit.Normal, OldHitNormal, Hit.Time);
                    GetLevel()->MoveActor(this, Adjusted, Rotation, Hit);
                }
            }
        }
    }
    return bMoved;
}

// AActor::fixedTurn: one angle after a turn, by the rules of the rotation component. The name is that of Versus.
INT AActor::fixedTurn(INT Current, INT Desired, INT DeltaRate)
{
    if (!RotationComponent || DeltaRate == 0) {
        return Current & 65535;
    }
    INT Result = Current & 65535;
    Current = Result;
    Desired = Desired & 65535;

    if (RotationComponent->bFixedRotationDir) {
        if (RotationComponent->bRotateToDesired) {
            if (DeltaRate > 0) {
                if (Current > Desired) {
                    Desired += 65536;
                }
                Result += Min(DeltaRate, Desired - Current);
            } else {
                if (Current < Desired) {
                    Current += 65536;
                }
                Result += Max(DeltaRate, Desired - Current);
            }
        } else {
            Result += DeltaRate;
        }
    } else if (RotationComponent->bRotateToDesired) {
        if (Current > Desired) {
            if (Current - Desired < 32768) {
                Result -= Min(Current - Desired, Abs(DeltaRate));
            } else {
                Result += Min(Desired + 65536 - Current, Abs(DeltaRate));
            }
        } else {
            if (Desired - Current < 32768) {
                Result += Min(Desired - Current, Abs(DeltaRate));
            } else {
                Result -= Min(Current + 65536 - Desired, Abs(DeltaRate));
            }
        }
    }
    return Result & 65535;
}

// AActor::physicsRotation: turns the actor by its rotation component. The name is that of Versus.
void AActor::physicsRotation(FLOAT DeltaTime)
{
    FRotator &Current = Base ? RelativeRotation : Rotation;
    FRotator OldRotation = Current;
    URotationComponent *Component = RotationComponent;
    if (!Component->bRotateToDesired && !Component->bFixedRotationDir) {
        return;
    }
    if (Component->bRotateToDesired && OldRotation == Component->DesiredRotation) {
        return;
    }

    FRotator NewRotation = Current;
    FRotator DeltaRotation = Component->RotationRate * DeltaTime;
    if (DeltaRotation.Yaw != 0
        && (!Component->bRotateToDesired || Component->DesiredRotation.Yaw != NewRotation.Yaw)) {
        NewRotation.Yaw = fixedTurn(NewRotation.Yaw, Component->DesiredRotation.Yaw, DeltaRotation.Yaw);
    }
    if (DeltaRotation.Pitch != 0
        && (!Component->bRotateToDesired || Component->DesiredRotation.Pitch != NewRotation.Pitch)) {
        NewRotation.Pitch = fixedTurn(NewRotation.Pitch, Component->DesiredRotation.Pitch, DeltaRotation.Pitch);
    }
    if (DeltaRotation.Roll != 0
        && (!Component->bRotateToDesired || Component->DesiredRotation.Roll != NewRotation.Roll)) {
        NewRotation.Roll = fixedTurn(NewRotation.Roll, Component->DesiredRotation.Roll, DeltaRotation.Roll);
    }

    if (NewRotation != OldRotation) {
        if (!Base) {
            FCheckResult Hit(1.0f);
            GetLevel()->MoveActor(this, GDefaultVector, NewRotation, Hit);
        } else {
            SetRelativeRotation(NewRotation);
        }
    }
    if (RotationComponent->bRotateToDesired && NewRotation == RotationComponent->DesiredRotation) {
        eventEndedRotation();
    }
}

// AActor::HitWallWhileSliding: tells the script about a wall that a smooth move ran into. The name is invented.
void AActor::HitWallWhileSliding(FVector HitNormal, AActor *HitActor)
{
    eventHitWall(HitNormal, HitActor);
}

// APawn::HitWallWhileSliding: asks the controller first.
void APawn::HitWallWhileSliding(FVector HitNormal, AActor *HitActor)
{
    if (Controller) {
        FVector Dir = (Controller->Destination - Location).SafeNormal();
        if (Physics == PHYS_Walking) {
            HitNormal.Z = 0.0f;
            Dir.Z = 0.0f;
        }
        if (Controller->eventNotifyHitWall(HitNormal, HitActor)) {
            return;
        }
    }
    eventHitWall(HitNormal, HitActor);
}

// APawn::startNewPhysics: goes on with the kind of physics that the pawn changed to during a move. The name is that
// of Versus.
void APawn::startNewPhysics(FLOAT DeltaTime, INT Iterations)
{
    if (DeltaTime < 0.0003f) {
        return;
    }
    switch (Physics) {
    case PHYS_Walking:
        physWalking(DeltaTime, Iterations);
        break;
    case PHYS_Falling:
        physFalling(DeltaTime, Iterations);
        break;
    case PHYS_Flying:
        physFlying(DeltaTime, Iterations);
        break;
    case PHYS_Linear:
        physLinear(DeltaTime);
        break;
    case PHYS_Fence:
        physFence(DeltaTime);
        break;
    case PHYS_Trailer:
        physPawnTrailer(DeltaTime);
        break;
    case PHYS_RootMotion:
        physRootMotion(DeltaTime);
        break;
    }
}

// AActor::processHitWall: tells the script about a wall.
void AActor::processHitWall(FVector HitNormal, AActor *HitActor)
{
    eventHitWall(HitNormal, HitActor);
}

// APawn::physRootMotion: moves the pawn as the root bone of its animation moves.
void APawn::physRootMotion(FLOAT DeltaTime)
{
    USkeletalMesh *SkelMesh = Cast<USkeletalMesh>(Mesh);
    if (!SkelMesh) {
        Velocity = GDefaultVector;
        Acceleration = Velocity;
        return;
    }
    SkelMesh->MeshGetInstance(this);
    USkeletalMeshInstance *Instance = Cast<USkeletalMeshInstance>(MeshInstance);
    if (!Instance) {
        Velocity = GDefaultVector;
        Acceleration = Velocity;
        return;
    }

    FVector OldLocation = Location;
    FVector Move;
    FRotator Turn;
    FCheckResult Hit(1.0f);
    if (Instance->GetRootMotion(Move, Turn, Instance->FrameTime != GFrameTime, 1, (INT &)DeltaTime)) {
        UBOOL bStep = Controller && Controller->bWalkingBehaviour;
        GetLevel()->MoveActor(this, Move, Rotation + Turn, Hit, 0, bIgnorePawnsCollision);
        FindFloorAfterMove(Hit, bStep, Move);
    }
    if (!bJustTeleported) {
        Velocity = (Location - OldLocation) / DeltaTime;
    }
}

// AActor::processLanded: tells the script that the actor landed and stops it.
void AActor::processLanded(FVector HitNormal, AActor *HitActor, FLOAT remainingTime, INT Iterations)
{
    eventLanded(HitNormal);
    if (Physics == PHYS_Falling) {
        SetPhysics(PHYS_None, HitActor, HitNormal, 0);
        Velocity = GDefaultVector;
    }
}

// APawn::processLanded: a pawn that landed on another character is pushed off it. Otherwise the controller and the
// script are told, and the pawn walks on.
void APawn::processLanded(FVector HitNormal, AActor *HitActor, FLOAT remainingTime, INT Iterations)
{
    FCheckResult Hit(1.0f);
    GetLevel()->SingleLineCheck(Hit, this, Location - FVector(0, 0, 0.2f * CollisionHeight + 8.0f), Location, 0x27,
                                GetCylinderExtent() * 0.95f);
    if (Hit.Time == 1.0f) {
        FVector NewLocation = Location;
        DWORD TraceFlags = 4;
        if (bIsPlayerPawn) {
            TraceFlags = 0x8004;
        } else if (bIsNPCPawn) {
            TraceFlags = 0x10004;
        }
        if (GetLevel()->FindSpot(this, GetCylinderExtent() * 1.1f, NewLocation, TraceFlags)
            && NewLocation != Location) {
            NewLocation.X += 2.0f * (appFrand() - 0.5f);
            NewLocation.Y += 2.0f * (appFrand() - 0.5f);
            GetLevel()->FarMoveActor(this, NewLocation);
            return;
        }
    }

    Floor = HitNormal;
    if (!Controller || !Controller->eventNotifyLanded(HitNormal, HitActor)) {
        eventLanded(HitNormal);
    }
    if (bIsPlayerPawn && HitActor && HitActor->bIsPawn) {
        Velocity.X *= 0.5f;
        Velocity.Y *= 0.5f;
        Velocity.Z *= 0.5f;
    } else if (Physics == PHYS_Falling) {
        if (Health > 0) {
            SetPhysics(PHYS_Walking, HitActor, HitNormal, 0);
        } else {
            SetPhysics(PHYS_None, HitActor, HitNormal, 0);
        }
    }
    if (Physics == PHYS_Walking) {
        Acceleration = Acceleration.SafeNormal();
    }
    startNewPhysics(remainingTime, Iterations);
}

// AActor::physRootMotion: moves the actor as the root bone of its animation moves.
void AActor::physRootMotion(FLOAT DeltaTime)
{
    USkeletalMesh *SkelMesh = Cast<USkeletalMesh>(Mesh);
    if (!SkelMesh) {
        return;
    }
    SkelMesh->MeshGetInstance(this);
    USkeletalMeshInstance *Instance = Cast<USkeletalMeshInstance>(MeshInstance);
    if (!Instance) {
        return;
    }
    FCheckResult Hit(1.0f);
    FVector Move;
    FRotator Turn;
    if (Instance->GetRootMotion(Move, Turn, Instance->FrameTime != GFrameTime, 1, (INT &)DeltaTime)) {
        GetLevel()->MoveActor(this, Move, Rotation + Turn, Hit, 0, 1);
    }
}

// AActor::performPhysics
void AActor::performPhysics(FLOAT DeltaSeconds)
{
    if (Physics == PHYS_None) {
        return;
    }
    switch (Physics) {
    case PHYS_Falling:
        physFalling(DeltaSeconds, 0);
        break;
    case PHYS_Trailer:
        physTrailer(DeltaSeconds);
        break;
    case PHYS_RootMotion:
        physRootMotion(DeltaSeconds);
        break;
    case PHYS_Havok:
        physHavok(DeltaSeconds);
        break;
    }
    if (RotationComponent && !RotationComponent->RotationRate.IsZero() && !bInterpolating) {
        physicsRotation(DeltaSeconds);
    }
}

// APawn::performPhysics: crouches or stands up, moves the pawn, and lets the hips follow when the feet came to another
// height.
void APawn::performPhysics(FLOAT DeltaSeconds)
{
    if (bCollides && Region.ZoneNumber == 0 && Physics != PHYS_HavokRagdoll) {
        if (!Controller || !Controller->bIsPlayer) {
            eventFellOutOfWorld();
        }
        return;
    }

    UBOOL bStayedOnFloor = Physics == PHYS_Walking;
    FVector OldFloor = Floor;
    FLOAT OldHeight = Location.Z;
    OldZ = Location.Z;
    bIsCrouched = IsCrouch();
    if (Physics != PHYS_Walking) {
        if (bIsCrouched && Physics != PHYS_Linear && Physics != PHYS_RootMotion) {
            bStayedOnFloor = 0;
            UnCrouch(0);
        }
    } else if (bWantsToCrouch && !bIsCrouched && !bIsProne) {
        bStayedOnFloor = 0;
        Crouch(0);
    }

    startNewPhysics(DeltaSeconds, 0);
    if (bIsCrouched
        && ((Physics != PHYS_Walking && Physics != PHYS_Linear && Physics != PHYS_RootMotion) || !bWantsToCrouch)) {
        UnCrouch(0);
        bStayedOnFloor = 0;
    }
    if (Controller && !Controller->bPreparingMove) {
        Controller->MoveTimer -= DeltaSeconds;
    }
    OldAcceleration = Acceleration;
    AvgPhysicsTime = 0.8f * AvgPhysicsTime + 0.2f * DeltaSeconds;

    if (Physics == PHYS_Walking && bStayedOnFloor && MeshInstance && Base) {
        FPlane FloorPlane(GDefaultVector, Floor);
        if (!(Abs((OldFloor - Floor).Size()) < 0.05f
                && Abs(FloorPlane.PlaneDot(m_prevPos) - FloorPlane.PlaneDot(Location)) < 2.0f)) {
            ((USkeletalMeshInstance *)MeshInstance)->StepDamping += OldHeight - Location.Z;
            if (Controller) {
                Controller->eventStepDampingChanged();
            }
        }
    }
}
