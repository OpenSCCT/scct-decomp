// versus_sbase_laser_trigger.cpp -- the laser trigger of SBase: the beam's length, the search for
// a pawn that crosses it, and its network relevance
#include "versus_sbase_devices_layout.h"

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

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_LaserTrigger(ASLaserTrigger *Laser, Native *Natives, FVector *V)
{
    Escape(GNatives);
    Escape((void *)&GMath_Zero);
    Natives[0] = (Native)&ASLaserTrigger::execAdjustScale;
    Natives[1] = (Native)&ASLaserTrigger::execCheckPresence;
    Laser->ASLaserTrigger::IsNetRelevantFor(0, 0, *V);
}
