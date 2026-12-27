// mine_laser.cpp -- the laser mines: the beam, where it ends and the pawn that crosses it
#include "../objects/devices_layout.h"
#include "../../actor/draw_type.h"

#define LASER_END_TRACE_FLAGS 0x80096
#define PRESENCE_TRACE_FLAGS 0x40001

// The beam's trace starts this far from the mine.
#define LASER_START_DISTANCE 1.0f

// UObject::StaticConstructObject
inline UObject *UObject::StaticConstructObject(UClass *ObjectClass, UObject *InOuter, FName InName,
                                               DWORD SetFlags, UObject *Template, FOutputDevice *Error,
                                               UObject *SubobjectRoot)
{
    UObject *Result = StaticAllocateObject(ObjectClass, InOuter, InName, SetFlags, Template, Error,
                                           0, SubobjectRoot);
    if (Result)
        (*ObjectClass->ClassConstructor)(Result);
    return Result;
}

// Makes an object of class T in the transient package.
template<class T> inline T *ConstructTransientObject(FFrame &Error)
{
    return (T *)UObject::StaticConstructObject(T::StaticClass(), UObject::GObjTransientPkg, NAME_None, 0, 0,
                                               (FOutputDevice *)&Error, 0);
}

// ASMinePiegeSpy::CheckPresence: tells the script about the first attacker the beam meets.
void ASMinePiegeSpy::execCheckPresence(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    for (INT i = 0; i < GetLevel()->DynamicActors.Num(); i++) {
        ASBasePawn *Pawn = (ASBasePawn *)GetLevel()->DynamicActors(i);
        if (Pawn && IsKindOf(Pawn, ASPawnAttaque::StaticClass())) {
            if ((Pawn->Location - Location).Size()
                < (LaserEndLocation - Location).Size() + Pawn->CollisionRadius) {
                FVector ToPawn = Pawn->Location - Location;
                ToPawn.Normalize();
                FVector Beam = LaserEndLocation - Location;
                Beam.Normalize();
                if ((Beam | ToPawn) >= 0.0f) {
                    FCheckResult Hit(1.0f, 0);
                    if (Pawn->GetPrimitive()->LineCheck(Hit, Pawn, LaserEndLocation, Location,
                                                        GMath_Zero, 0, PRESENCE_TRACE_FLAGS) == 0) {
                        ASBasePawn *HitPawn = (ASBasePawn *)Hit.Actor;
                        if (HitPawn == Pawn) {
                            eventDetectedPawn(HitPawn);
                            break;
                        }
                    }
                }
            }
        }
    }
}

// ASMinePiegeSpy::FindLaserEnd: the beam ends where the trace meets something that is not a soft
// body.
void ASMinePiegeSpy::FindLaserEnd()
{
    FCoords Coords = GMath.UnitCoords / Rotation;
    FVector End = Location + Coords.XAxis * fDistanceMax;
    FVector Start = Location + Coords.XAxis * LASER_START_DISTANCE;
    const FVector &Zero = GMath_Zero;
    FCheckResult Hit;
    Hit.Next = 0;
    Hit.Actor = 0;
    Hit.Location = Zero;
    Hit.Time = 1.0f;
    GetLevel()->SingleLineCheck(Hit, this, End, Start, LASER_END_TRACE_FLAGS, FVector(0, 0, 0));
    while (Hit.Actor && IsKindOf(Hit.Actor, AESoftBodyActor::StaticClass())) {
        if (!Hit.Next)
            break;
        Hit = *Hit.Next;
    }
    if (Hit.Time != 1.0f)
        LaserEndLocation = Hit.Location;
    else
        LaserEndLocation = Location;
    if (Laser)
        Laser->fTailleFaisceau = (Location - LaserEndLocation).Size() + 0.1;
    fLastUpadtedLaser = Level->TimeSeconds;
}

// ASMinePiegeSpy::SpawnLaser
void ASMinePiegeSpy::execSpawnLaser(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    FindLaserEnd();
    if (!Laser) {
        Laser = (ASLaserBeam_MineLaser *)GetLevel()->SpawnActor(
            ASLaserBeam_MineLaser::StaticClass(), NAME_None, Location,
            (LaserEndLocation - Location).Rotation(), 0, 0, 0, this, Instigator);
        bLaserHidden = 0;
        Laser->SetStaticMesh(LaserStaticmesh);
        Laser->SetCollision(0, bBlockActors, bBlockPlayers);
        Laser->SetDrawType(DT_StaticMesh);
        Laser->bHidden = 0;
        Laser->HeatIntensity = 0.4f;
        Laser->bUnlit = 1;
        Laser->bHideInNormalVision = 1;
        Laser->bDynamicLight = 0;
    }
    if (Laser) {
        LaserScaler = ConstructTransientObject<UTexScaler>(Stack);
        LaserScaler->Material = LaserSkin;
        Laser->Skins.InsertZeroed(0, 1);
        Laser->Skins(0) = LaserScaler;
        Laser->SetDrawScale3D(FVector(1, 0, 0) * (Location - LaserEndLocation).Size()
                              + FVector(0, 1, 0) * DrawScale3D.Y
                              + FVector(0, 0, 1) * DrawScale3D.Y - FVector(1, 0, 0));
        LaserScaler->UScale = 1.0f / (Location - LaserEndLocation).Size();
        Laser->Location = Location;
    }
}

// ASMinePoison::CheckPresence: gasses the first attacker near the mine or in front of it.
void ASMinePoison::execCheckPresence(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    FCoords Coords = GMath.UnitCoords / Rotation;
    for (INT i = 0; i < GetLevel()->DynamicActors.Num(); i++) {
        ASBasePawn *Pawn = (ASBasePawn *)GetLevel()->DynamicActors(i);
        if (Pawn && IsKindOf(Pawn, ASPawnAttaque::StaticClass())) {
            if ((Pawn->Location - Location).Size()
                < (LaserEndLocation - Location).Size() + Pawn->CollisionRadius) {
                FVector Beam = LaserEndLocation - Location;
                Beam.Normalize();
                FVector ToPawn = Pawn->Location - Location;
                FLOAT Distance = ToPawn.Size();
                ToPawn = ToPawn / Distance;
                FLOAT Facing = ToPawn | Coords.XAxis;
                if (Distance < 200.0 && Facing >= 0.0 || Facing > 0.9) {
                    FCheckResult Hit(1.0f, 0);
                    if (Pawn->GetPrimitive()->LineCheck(Hit, Pawn, LaserEndLocation, Location,
                                                        GMath_Zero, 0, PRESENCE_TRACE_FLAGS) == 0
                        && Hit.Actor == Pawn) {
                        if (GetLevel()->Engine->Audio) {
                            GetLevel()->Engine->Audio->PlaySound(this, 1, GasSnd, Location, 1.0f,
                                                                 100.0f, 1.0f, 0, 0, 0, -1);
                            GetLevel()->Engine->Audio->PlaySound(this, 1, ProjectileSnd, Location,
                                                                 1.0f, 100.0f, 1.0f, 0, 0, 0, -1);
                        }
                        if (!PcOwner && Owner && ((APawn *)Owner)->Controller)
                            PcOwner = (ASPlayerController *)((APawn *)Owner)->Controller;
                        ((APawn *)Hit.Actor)->Controller->eventPawnTakeDamage(
                            0, PcOwner ? PcOwner->Pawn : 0, Hit.Location,
                            (Hit.Location - Location) * 1000.0f, MyDamageType, Hit.PillTag, 0);
                        ((ASBasePawn *)Hit.Actor)->PoisonnedBy
                            = (ASBasePawn *)(PcOwner ? PcOwner->Pawn : 0);
                        GetLevel()->SpawnActor(ASPoisonEmitter::StaticClass(), NAME_None, Location,
                                               Rotation, 0, 0, 0, 0, Instigator);
                        GetLevel()->DestroyActor(this, 0);
                        break;
                    }
                }
            }
        }
    }
}

#define LASER_VISIBLE_DISTANCE 2500.0f      // beyond the laser's own length

// How often the script looks for a pawn, in seconds.
#define CHECK_EVERY_TICK 0.016f             // a pawn stands in the beam
#define MIN_CHECK_PERIOD 0.01f
#define MAX_CHECK_PERIOD 1.0f
#define PAWN_SPEED 650.0f                   // a pawn this far away needs a second to arrive

// A pawn that crosses the beam sideways at these speeds stops it whatever its pose.
#define MIN_CROSSING_SPEED 250.0f
#define MAX_CROSSING_SPEED 460.0f

#define LASER_TRACE_FLAGS 0x40093

template<class T> inline T Square(const T A) { return A * A; }

// AActor::eventTriggerEvent
struct AActor_eventTriggerEvent_Parms {
    FName   EventName;
    AActor *Other;
    APawn  *EventInstigator;
};

inline void AActor::eventTriggerEvent(FName EventName, AActor *Other, APawn *EventInstigator)
{
    AActor_eventTriggerEvent_Parms Parms;
    Parms.EventName = EventName;
    Parms.Other = Other;
    Parms.EventInstigator = EventInstigator;
    ProcessEvent(FindFunctionChecked(NAME_TriggerEvent, 0), &Parms, 0);
}

// ASLaserTrigger::AdjustScale: stretches the beam from the trigger to EndLocation.
void ASLaserTrigger::AdjustScale(FVector EndLocation)
{
    if (Laser) {
        Laser->SetDrawScale3D(FVector(1, 0, 0) * (Location - EndLocation).Size()
                              + FVector(0, 1, 0) * DrawScale3D.Y
                              + FVector(0, 0, 1) * DrawScale3D.Y - FVector(1, 0, 0));
        LaserScaler->UScale = LaserLength / (Location - EndLocation).Size();
        GetLevel()->FarMoveActor(Laser, Location, 0, 0, 0);
    }
}

// ASLaserTrigger::AdjustScale
void ASLaserTrigger::execAdjustScale(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(EndLocation);
    P_FINISH;

    AdjustScale(EndLocation);
}

// ASLaserTrigger::CheckPresence
void ASLaserTrigger::execCheckPresence(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    APawn *Detected = 0;
    FVector BeamEnd = LaserEndLocation;
    fCheckFrequency = MAX_CHECK_PERIOD;
    for (INT i = 0; i < GetLevel()->DynamicActors.Num(); i++) {
        ASBasePawn *Pawn = (ASBasePawn *)GetLevel()->DynamicActors(i);
        if (Pawn && Pawn->SPawnType == 0) {
            FVector Closest;
            ClosestPointOnSegment(Closest, Pawn->Location, Location, LaserEndLocation);
            FLOAT Distance = (Closest - Pawn->Location).Size2D() - Pawn->CollisionRadius;
            if (appAbs(Closest.Z - Pawn->Location.Z) < Pawn->CollisionHeight) {
                if (Distance < 0.0f) {
                    fCheckFrequency = CHECK_EVERY_TICK;
                    FCheckResult Hit(1.0f, 0);
                    FVector Beam = Location - LaserEndLocation;
                    Beam.Normalize();
                    FLOAT CrossingSpeed = Pawn->Velocity.Size() - appAbs(Beam | Pawn->Velocity);
                    if (CrossingSpeed > MIN_CROSSING_SPEED && CrossingSpeed < MAX_CROSSING_SPEED) {
                        Hit.Location = Closest;
                    } else {
                        UBOOL bHit = Pawn->GetPrimitive()->LineCheck(Hit, Pawn, LaserEndLocation,
                            Location, GMath_Zero, 0, LASER_TRACE_FLAGS) == 0;
                        if (!bHit)
                            continue;
                    }
                    if ((Hit.Location - Location).SizeSquared()
                        < (BeamEnd - Location).SizeSquared()) {
                        Detected = Pawn;
                        BeamEnd = Hit.Location;
                    }
                } else {
                    Distance *= 1.0f / PAWN_SPEED;
                    FLOAT Period = Distance < MIN_CHECK_PERIOD ? MIN_CHECK_PERIOD
                        : Distance > MAX_CHECK_PERIOD ? MAX_CHECK_PERIOD
                        : Distance + MIN_CHECK_PERIOD;
                    if (Period < fCheckFrequency)
                        fCheckFrequency = Period;
                }
            }
        }
    }
    if (PrevLaserEndLocation != BeamEnd) {
        PrevLaserEndLocation = BeamEnd;
        AdjustScale(BeamEnd);
    }
    if (Detected && Role == ROLE_Authority)
        eventTriggerEvent(Event, this, Detected);
}

// ASLaserTrigger::IsNetRelevantFor
UBOOL ASLaserTrigger::IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
                                       const FVector &SrcLocation)
{
    if (bAlwaysRelevant)
        return 1;
    if (bHidden)
        return 0;
    return (Location - SrcLocation).SizeSquared() - Square((FLOAT)LaserLength)
        < LASER_VISIBLE_DISTANCE * LASER_VISIBLE_DISTANCE;
}

// Scaffolding for the link, not part of the units.
void Escape(void *);
void Driver_MineLasers(Native *Natives)
{
    Escape(GNatives);
    Escape((void *)&GMath_Zero);
    Escape(&GMath);
    Natives[0] = (Native)&ASMinePiegeSpy::execCheckPresence;
    Natives[1] = (Native)&ASMinePiegeSpy::execSpawnLaser;
    Natives[2] = (Native)&ASMinePoison::execCheckPresence;
}

void Driver_LaserTrigger(ASLaserTrigger *Laser, Native *Natives, FVector *V)
{
    Escape(GNatives);
    Escape((void *)&GMath_Zero);
    Natives[0] = (Native)&ASLaserTrigger::execAdjustScale;
    Natives[1] = (Native)&ASLaserTrigger::execCheckPresence;
    Laser->ASLaserTrigger::IsNetRelevantFor(0, 0, *V);
}
