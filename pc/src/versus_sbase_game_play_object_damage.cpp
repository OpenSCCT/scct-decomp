// versus_sbase_game_play_object_damage.cpp -- what damage does to a game play object: at no hit
// points left it hurts and shakes those near it, and with the damage its look changes

// ULevel::SpawnActor was compiled with FName declared a structure.
struct FName;

#define VECTOR_MINUS_OUT_OF_LINE
#include "versus_sbase_game_play_object_events.h"

extern "C" double __cdecl fabs(double);
extern "C" int __cdecl abs(int);
#pragma intrinsic(sqrt, fabs, abs)

inline FLOAT appSqrt(FLOAT Value) { return (FLOAT)sqrt(Value); }
extern "C" __declspec(dllimport) int __cdecl rand();
extern const FLOAT InvRandMax;      // 1 / 32768, kept in a variable; name invented
inline FLOAT appFrand() { return rand() * InvRandMax; }
inline INT Square(INT A) { return A * A; }
inline FLOAT Square(FLOAT A) { return A * A; }

// The distance between two points, squared and not.
inline FLOAT DistanceSquared(const FVector &A, const FVector &B)
{
    FVector D(A.X - B.X, A.Y - B.Y, A.Z - B.Z);
    return D.Y * D.Y + D.Z * D.Z + D.X * D.X;
}
inline FLOAT Distance(const FVector &A, const FVector &B)
{
    FVector Delta(A.X - B.X, A.Y - B.Y, A.Z - B.Z);
    return appSqrt(Delta.SizeSquared());
}

enum { TRACE_MineBlocks = 0x286 };      // name invented
enum { SPAWNOFFENSE, SPAWNDEFENSE };
enum { DT_None = 0, DT_StaticMesh = 8 };
enum { EVT_Trigger, EVT_Untrigger, EVT_TriggerUntrigger, EVT_UntriggerTrigger };

// The parameters of the controllers' PawnTakeDamage, which begin as TakeDamage's do.
struct APlayerController_eventPawnTakeDamage_Parms {
    INT     Damage;
    APawn  *InstigatedBy;
    FVector HitLocation;
    FVector Momentum;
    DWORD   DamageType;
    INT     PillTag;
    INT     PercentDamageRefillable;
};

inline void AActor::SetDrawType(BYTE NewDrawType)
{
    if (bCollideActors && GetLevel()->Hash)
        GetLevel()->Hash->RemoveActor(this);
    DrawType = NewDrawType;
    if (bCollideActors && GetLevel()->Hash)
        GetLevel()->Hash->AddActor(this);
    bNetDirty = 1;
}

inline void AActor::SetStaticMesh(UStaticMesh *NewStaticMesh)
{
    if (bCollideActors && GetLevel()->Hash)
        GetLevel()->Hash->RemoveActor(this);
    StaticMesh = NewStaticMesh;
    if (bCollideActors && GetLevel()->Hash)
        GetLevel()->Hash->AddActor(this);
    bNetDirty = 1;
    UnkFunc_10990de0();
}

// ASGamePlayObject::execProcessDamage
void ASGamePlayObject::execProcessDamage(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Damage);
    P_FINISH;

    ProcessDamage(Damage);
}

// ASGamePlayObject::ProcessDamage
void ASGamePlayObject::ProcessDamage(INT Damage)
{
    if (!bDamageable || bAlreadyDestroyed)
        return;

    HitPoints = Max(0, HitPoints - Damage);
    if (HitPoints == 0) {
        bAlreadyDestroyed = 1;
        for (AController *C = Level->ControllerList; C; C = C->nextController)
            if (C->bIsPlayer)
                C->CheckHearSound(this, 1, DestroySound, FVector(1.0f, 200.0f, 1.0f), 200.0f, 1, 0);
        if (DestroySound)
            eventNotifyNoise(0.5f);

        if (bCanDamageActor && DamageActorRange > 0) {
            INT i = 0;
            TTransArray<AActor *> Actors = GetLevel()->Actors;
            while (i < Actors.Num()) {
                AActor *Actor = Actors(i);
                i++;
                if (!Actor || Actor->bHidden || Actor == this)
                    continue;
                INT DistSquared = DistanceSquared(Actor->Location, Location);
                if (DistSquared < Square(DamageActorRange)) {
                    FCheckResult Hit(1.0f, 0);
                    GetLevel()->SingleLineCheck(Hit, this, Location, Actor->Location,
                                                TRACE_MineBlocks, GMath_Zero);
                    if (Hit.Actor && Hit.Actor != Actor)
                        continue;
                    FLOAT Dist = Distance(Actor->Location, Location);
                    INT ActorDamage = DamageActorPoints * (DamageActorRange - Dist)
                        / DamageActorRange;
                    if (!Actor->IsA(ASBasePawn::StaticClass())) {
                        Actor->eventTakeDamage(ActorDamage, 0, Actor->Location,
                                               Actor->Location - Location, DamageActorType, 0);
                    } else {
                        APlayerController_eventPawnTakeDamage_Parms Parms;
                        Parms.InstigatedBy = 0;
                        Parms.PercentDamageRefillable = PercentDamageRefillable;
                        Parms.Damage = ActorDamage;
                        Parms.HitLocation = Actor->Location;
                        Parms.PillTag = 0;
                        Parms.Momentum = Actor->Location - Location;
                        Parms.DamageType = DamageActorType;
                        ASBasePawn *Pawn = (ASBasePawn *)Actor;
                        ASPlayerController *Controller = Cast<ASPlayerController>(Pawn->Controller);
                        if (!Controller)
                            continue;
                        if (Pawn->SPawnType == SPAWNOFFENSE && Pawn->m_AttackTarget
                            && (FLOAT)fabs(Pawn->m_AttackTarget->Location.Z - Pawn->Location.Z)
                                < 30.0f) {
                            CallScriptFunc(Controller, NAME_PawnTakeDamage, &Parms);
                            Controller = Cast<ASPlayerController>(
                                ((ASBasePawn *)Actor)->m_AttackTarget->Controller);
                            CallScriptFunc(Controller, NAME_PawnTakeDamage, &Parms);
                        } else if (Pawn->SPawnType == SPAWNDEFENSE && Pawn->m_AttackedBy
                                   && (FLOAT)fabs(Pawn->m_AttackedBy->Location.Z
                                                  - Pawn->Location.Z) < 30.0f) {
                            continue;
                        } else {
                            CallScriptFunc(Controller, NAME_PawnTakeDamage, &Parms);
                        }
                    }
                } else if (DistSquared < Square(ShakeRange)
                           && Actor->IsKindOfClass(ASBasePawn::StaticClass())) {
                    ((ASPlayerController *)((APawn *)Actor)->Controller)
                        ->eventClientShake(50 * Square(ShakeRange) / DistSquared,
                                           Square(ShakeRange) / DistSquared * 2000, 500, 1, 1, 1);
                }
            }
        }
        for (INT i = 0; i < ObjectLights.Num(); i++)
            if (ObjectLights(i))
                ObjectLights(i)->eventLightOff(1);
        if (ResetDamageTime > 0)
            eventWaitReset();
    }

    INT Percent = InitialHitPoints > 0
        ? (INT)((1.0f - (FLOAT)HitPoints / InitialHitPoints) * 100.0f) : 100;
    for (INT i = 0; i < SpawnableObjects.Num(); i++) {
        if (!SpawnableObjects(i).SpawnedActor && Percent >= SpawnableObjects(i).MinPercent
            && Percent <= SpawnableObjects(i).MaxPercent) {
            if (SpawnableObjects(i).SpawnParticle) {
                eventSpawnDamageEmitter(i);
            } else {
                AActor *Spawned = 0;
                if (SpawnableObjects(i).SpawnClass)
                    Spawned = XLevel->SpawnActor(SpawnableObjects(i).SpawnClass, NAME_None,
                                                     Location, Rotation, 0, 0, 0, Owner,
                                                     Instigator);
                SpawnableObjects(i).SpawnedActor = Spawned;
                AEmitter *Emitter = Cast<AEmitter>(Spawned);
                if (Emitter && SpawnableObjects(i).Scaled) {
                    // BUG: the inner loop counts in the variable of the outer one, which goes on
                    // from the number of emitters.
                    for (i = 0; i < Emitter->Emitters.Num(); i++) {
                        Emitter->Emitters(i)->StartLocationRange.X.Min *= DrawScale3D.X;
                        Emitter->Emitters(i)->StartLocationRange.X.Max *= DrawScale3D.X;
                        Emitter->Emitters(i)->StartLocationRange.Y.Min *= DrawScale3D.Y;
                        Emitter->Emitters(i)->StartLocationRange.Y.Max *= DrawScale3D.Y;
                        Emitter->Emitters(i)->StartLocationRange.Z.Min *= DrawScale3D.Z;
                        Emitter->Emitters(i)->StartLocationRange.Z.Max *= DrawScale3D.Z;
                    }
                }
            }
        } else if (SpawnableObjects(i).SpawnedActor && Percent > SpawnableObjects(i).MaxPercent) {
            if (SpawnableObjects(i).SpawnParticle) {
                eventKillDamageEmitter(i);
            } else {
                SpawnableObjects(i).SpawnedActor->Destroy();
                SpawnableObjects(i).SpawnedActor = 0;
            }
        }
    }

    INT Best = -1;
    INT BestPercent = -1;
    for (INT i = 0; i < DamagedMeshes.Num(); i++) {
        if (Percent >= DamagedMeshes(i).Percent && DamagedMeshes(i).Percent > BestPercent) {
            BestPercent = DamagedMeshes(i).Percent;
            Best = i;
        }
    }
    if (Best > -1) {
        if (DamagedMeshes(Best).Skin) {
            RepSkin = DamagedMeshes(Best).Skin;
            if (!Skins.Num())
                Skins.Insert(0, 1);
            Skins(0) = RepSkin;
        } else if (!DamagedMeshes(Best).StaticMesh) {
            SetDrawType(DT_None);
        } else {
            SetDrawType(DT_StaticMesh);
            SetStaticMesh(DamagedMeshes(Best).StaticMesh);
        }
        if (!DamagedMeshes(Best).Skin && !DamagedMeshes(Best).StaticMesh && !HitPoints) {
            SetCollision(0, 0, 0);
            for (INT i = 0; i < Attached.Num(); i++)
                if (Attached(i) && !IsKindOf(Attached(i), APawn::StaticClass()))
                    GetLevel()->DestroyActor(Attached(i), 0);
        } else if (DamagedMeshes(Best).bDisableCollision) {
            SetCollision(0, 0, 0);
            for (INT i = 0; i < Attached.Num(); i++)
                if (Attached(i))
                    GetLevel()->DestroyActor(Attached(i), 0);
        } else {
            SetCollision(1, InitialBlockActors, InitialBlockPlayers);
        }
        if (!bBlockActors && !bBlockPlayers) {
            bBlockZeroExtentTraces = 0;
            bBlockNonZeroExtentTraces = 0;
        }
        if (DamagedMeshes(Best).Event != NAME_None) {
            if (DamagedMeshes(Best).EventType == EVT_Trigger) {
                eventTriggerEvent(DamagedMeshes(Best).Event, this, 0);
            } else if (DamagedMeshes(Best).EventType == EVT_Untrigger) {
                eventUntriggerEvent(DamagedMeshes(Best).Event, this, 0);
            } else if (DamagedMeshes(Best).EventType == EVT_TriggerUntrigger) {
                eventTriggerEvent(DamagedMeshes(Best).Event, this, 0);
                DamagedMeshes(Best).EventType = EVT_UntriggerTrigger;
            } else if (DamagedMeshes(Best).EventType == EVT_UntriggerTrigger) {
                eventUntriggerEvent(DamagedMeshes(Best).Event, this, 0);
                DamagedMeshes(Best).EventType = EVT_TriggerUntrigger;
            }
        }
    }
}

enum { SDTBase = 5 };
enum { PHYS_Rotating = 3 };

// ASGamePlayObject::execNativeHitWall: the object bounces off what it hit, hurting both, and once
// it is slow enough it lies down along the surface.
void ASGamePlayObject::execNativeHitWall(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(HitNormal);
    P_GET_OBJECT(AActor, Wall);
    P_FINISH;

    FLOAT Speed = appSqrt(Velocity.SizeSquared());
    if (Speed > 100.0f && bDamageable)
        ProcessDamage(Speed * 0.02f);
    if (!Wall->IsAInline(APawn::StaticClass())) {
        APawn *Holder = 0;
        if (Owner && Owner->IsAInline(APawn::StaticClass()))
            Holder = (APawn *)Owner;
        Wall->eventTakeDamage(appSqrt(Velocity.SizeSquared()) * Mass * 0.002f, Holder, Location,
                              Velocity, SDTBase, 0);
        if (Wall->IsAInline(ASBasicGamePlayObject::StaticClass())
            && ((ASBasicGamePlayObject *)Wall)->bDamageable && !Wall->bBlockActors)
            return;
    }

    Velocity = (HitNormal * (Velocity | HitNormal) * -2.0f + Velocity) * 0.5f;
    FLOAT NewSpeed = appSqrt(Velocity.SizeSquared());
    RotationRate.Yaw = RotationRate.Yaw * 0.75;
    RotationRate.Roll = RotationRate.Roll * 0.75;
    RotationRate.Pitch = RotationRate.Pitch * 0.75;
    if (!Wall->IsAInline(APawn::StaticClass())
        && ((NewSpeed < 60.0f && HitNormal.Z > 0.7) || !bBounce)) {
        bRotateToDesired = 1;
        RotationRate.Yaw = 32767;
        RotationRate.Pitch = 32767;
        RotationRate.Roll = 32767;
        DesiredRotation = HitNormal.Rotation();
        if (Rotation.Pitch * DesiredRotation.Pitch != 0)
            DesiredRotation.Pitch = Rotation.Pitch / abs(Rotation.Pitch) * abs(DesiredRotation.Pitch);
        if (DesiredRotation.Pitch < Rotation.Pitch - 32768)
            DesiredRotation.Pitch += 32768;
        if (Rotation.Roll * DesiredRotation.Roll != 0)
            DesiredRotation.Roll = Rotation.Roll / abs(Rotation.Roll) * abs(DesiredRotation.Roll);
        if (DesiredRotation.Roll < Rotation.Roll - 32768)
            DesiredRotation.Roll += 32768;
        DesiredRotation.Yaw = Rotation.Yaw;
        RotationRate.Yaw = 0;
        if (CollisionHeight <= CollisionRadius) {
            Velocity = FVector(0, 0, 0);
            SetPhysics(PHYS_Rotating, 0, GMath_UnitZ);
            bBounce = 0;
            bFixedRotationDir = 0;
            SetCollisionSize(CollisionRadius, OriginalColHeight);
            eventStoppedMoving();
        } else {
            SetCollisionSize(CollisionRadius, CollisionRadius);
            Velocity.Z = 60.0f;
        }
    } else if (NewSpeed > 40.0f && StaticMesh) {
        for (AController *C = Level->ControllerList; C; C = C->nextController)
            if (C->bIsPlayer)
                C->CheckHearSound(this, 1, BounceSound, FVector(1.0f, 100.0f, 1.0f), 100.0f, 1, 0);
        eventNotifyNoise(0.5f);
        DesiredRotation.Yaw = rand() * 2 % 65535;
        DesiredRotation.Pitch = rand() * 2 % 65535;
        DesiredRotation.Roll = 0;
        RotationRate.Yaw = 800000.0f / Mass * appFrand() * 2 - 800000.0f / Mass;
        RotationRate.Pitch = 0;
        RotationRate.Roll = 800000.0f / Mass * appFrand() * 2 - 800000.0f / Mass;
    }
}

// Scaffolding for the link, not part of the unit.
void RegisterNative(Native Function);
void Driver_ProcessDamage()
{
    RegisterNative((Native)&ASGamePlayObject::execProcessDamage);
    RegisterNative((Native)&ASGamePlayObject::execNativeHitWall);
}
