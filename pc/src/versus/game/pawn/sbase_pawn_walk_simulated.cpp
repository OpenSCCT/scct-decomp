// sbase_pawn_walk_simulated.cpp -- the walk of a pawn that nobody controls here

#include "../gadgets/mine_types.h"
#include "../../math/down_vector.h"

#pragma intrinsic(sqrt)

// The distances a pawn keeps from the floor it walks on. Names invented.
static const FLOAT MinFloorDistance = 1.39f;
static const FLOAT MaxFloorDistance = 1.42f;

#define MAX_STEP_HEIGHT     36.0f           // name invented
#define MAX_WALK_ITERATIONS 8               // name invented
#define MAX_WALK_STEP       0.05f           // name invented
#define SLIDE_DISTANCE      34.0f           // name invented
#define MIN_FLOOR_NORMAL_Z  0.7f            // name invented

// The dot product of two vectors taken by value. Name invented.
inline FLOAT DotProduct(FVector A, FVector B)
{
    return A.X * B.X + A.Y * B.Y + A.Z * B.Z;
}

inline FCheckResult::FCheckResult(FLOAT InTime, FCheckResult *InNext)
    : Next(InNext), Actor(0), Location(GMath_Zero), Normal(GMath_Zero), Primitive(0),
      Time(InTime), Item(-1), Material(0), bNonBlocking(0)
{
}

// True when a step is too short to move. Name invented.
inline UBOOL IsShort(const FVector &V)
{
    return Abs(V.X) < 0.0001f && Abs(V.Y) < 0.0001f && Abs(V.Z) < 0.0001f;
}

// ASBasePawn::physWalkingSimulated: moves the pawn by vDeltaMove in short steps, over low obstacles
// and down slopes that are too steep to stand on, and keeps it just above the floor.
void ASBasePawn::physWalkingSimulated(FLOAT DeltaTime, INT Iterations)
{
    FVector Speed;
    Speed = vDeltaMove;
    FVector GravDir = GDownVector;
    FVector Down = GravDir * MAX_STEP_HEIGHT;
    FCheckResult Hit(1.f, 0);
    FVector OldLocation = Location;
    FLOAT RemainingTime = DeltaTime;

    while (RemainingTime > 0.f && Iterations < MAX_WALK_ITERATIONS) {
        Iterations++;
        FLOAT TimeStep = RemainingTime > MAX_WALK_STEP
            ? Min(MAX_WALK_STEP, RemainingTime * 0.5f) : RemainingTime;
        RemainingTime -= TimeStep;
        FVector Delta = Speed * TimeStep;
        if (IsShort(Delta)) {
            RemainingTime = 0.f;
        } else {
            GetLevel()->MoveActor(this, Delta, Rotation, Hit, 0, 0, 0, 0, 0);
            if (Hit.Time < 1.f) {
                FVector DesiredDir = Delta / Delta.Size();
                stepUp(GravDir, DesiredDir, Delta * (1.f - Hit.Time), Hit);
            }
        }

        FVector Extent(CollisionRadius, CollisionRadius, CollisionHeight);
        GetLevel()->SingleLineCheck(Hit, this, Location + Down, Location, 0xdf, Extent);
        FLOAT FloorDistance = Hit.Time * MAX_STEP_HEIGHT;
        Floor = Hit.Normal;
        if (Hit.Normal.Z < MIN_FLOOR_NORMAL_Z && !Delta.IsNearlyZero()
            && DotProduct(Delta, Hit.Normal) < 0.f) {
            FVector Rise(0.f, 0.f, SLIDE_DISTANCE);
            FVector Slide = (Rise - Hit.Normal * (Rise | Hit.Normal)) * -1.f;
            GetLevel()->MoveActor(this, Slide, Rotation, Hit, 0, 0, 0, 0, 0);
        } else if (Hit.Time < 1.f && (Hit.Actor != Base || FloorDistance > MaxFloorDistance)) {
            GetLevel()->MoveActor(this, Down, Rotation, Hit, 0, 0, 0, 0, 0);
        } else if (FloorDistance < MinFloorDistance) {
            FVector FloorNormal = Hit.Normal;
            FVector Rise(0.f, 0.f, (MinFloorDistance + MaxFloorDistance) * 0.5f - FloorDistance);
            GetLevel()->MoveActor(this, Rise, Rotation, Hit, 0, 0, 0, 0, 0);
            Hit.Time = 0.f;
            Hit.Normal = FloorNormal;
        }
    }

    Velocity = (Location - OldLocation) / DeltaTime;
}

// Scaffolding for the link, not part of the unit.
void Driver_WalkSimulated(ASBasePawn *Pawn, FLOAT DeltaTime)
{
    Pawn->physWalkingSimulated(DeltaTime, 0);
    Pawn->physWalkingSimulated(DeltaTime, 1);
}

// The link reads the functions below as context. Other sources record them.

// FVector::IsNearlyZero: true when every component is below 0.0001.
__declspec(noinline) UBOOL FVector::IsNearlyZero() const
{
    return Abs(X) < 0.0001f && Abs(Y) < 0.0001f && Abs(Z) < 0.0001f;
}

// Scaffolding for the link, not part of a unit: the member's address escapes here, which keeps the
// ordinary calling convention that retail's copy has.
UBOOL Escape(void *Address);
void Driver_IsNearlyZero()
{
    UBOOL (FVector::*Member)() const = &FVector::IsNearlyZero;
    Escape(&Member);
}
