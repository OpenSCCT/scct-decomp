// pawn_ladder_physics.cpp -- moves a pawn along the narrow ladder it climbs
#define VERSUS_SQRT_CALLED   // defined below
#define VERSUS_VECTOR_SIZE_CALLED   // defined below
#include "pawn_ladder_layout.h"

// FAKEMATCH: the originals are appSqrt and FVector::Size of versus/math/core_math.h. Here the brackets stand in
// the inner function instead of the outer one, which gives retail's order of two stores in this function.
inline FLOAT appSqrt(FLOAT Value) { return ((FLOAT)sqrt(Value)); }
inline FLOAT FVector::Size() const { return appSqrt(X * X + Y * Y + Z * Z); }

FLOAT PointDistToLine(FVector &OutClosest, const FVector &Point, const FVector &Origin,
                      const FVector &LinePoint);
INT FixedTurnTo(INT Desired, FLOAT Rate, INT Current);

inline void ASPlayerController::eventTopLadder()
{
    ProcessEvent(FindFunctionChecked(NAME_TopLadder, 0), 0, 0);
}

// Makes a climbing step, stops it at the top of the ladder and takes the velocity from the way
// made. The name is invented.
__forceinline void ASBasePawn::MoveAlongLadder(FVector &Move, const FVector &OldLocation,
                                               FLOAT Hang, FLOAT DeltaTime)
{
    FVector Adjusted(0.f, 0.f, 0.f);
    // FAKEMATCH: the original is a branch the compiler removed, because Adjusted is zero here. The
    // retail code only shows that Adjusted was handed on by reference. The callee is a guess.
    if (!Adjusted.IsZero())
        moveSmooth(Adjusted);
    if (!Move.IsZero()) {
        FLOAT Top = ZipP1.Z > ZipP2.Z ? ZipP1.Z : ZipP2.Z;
        if (Move.Z + Hang - 2.f > Top && Acceleration.Z > 0.1f) {
            Move.Z = Top - Hang + 2.f;
            ((ASPlayerController *)Controller)->eventTopLadder();
        }
        FCheckResult Hit(1.f);
        ULevel *Level = XLevel;
        Level->MoveActor(this, Move, Rotation, Hit);
        if (Hit.Time < 1.f && Controller)
            Controller->eventNotifyHitWall(Hit.Normal, Hit.Actor);
    }
    Velocity = (Adjusted + Location - OldLocation) / DeltaTime;
}

// ASBasePawn::physOnLadder. The name is that of the symbol list for this address.
void ASBasePawn::physOnLadder(FLOAT DeltaTime)
{
    FVector Normal = m_geoNormal;
    bSimulateGravity = 0;

    // Hang the hands on the ladder and face it.
    FVector ArmsZone = m_NarrowLadderArmsZone;
    FCoords World = ToWorld();
    FVector Arms = ArmsZone.TransformPointBy(World);
    FVector Nearest;
    PointDistToLine(Nearest, Arms, ZipP1, ZipP2);
    if ((Nearest.X - Location.X) * m_geoNormal.X + (Nearest.Y - Location.Y) * m_geoNormal.Y > 0.f)
        Normal = -Normal;
    FVector Side = Normal ^ GMath_UnitZ;
    FVector Goal = Nearest + Normal * ArmsZone.X + Side * ArmsZone.Y;
    FLOAT Hang = Goal.Z + 2.f;
    Goal.Z = Location.Z;
    FVector Delta(Goal.X - Location.X, Goal.Y - Location.Y, Goal.Z - Location.Z);
    FLOAT Distance = Delta.Size();
    FVector Step = Delta.SafeNormal() * (DeltaTime * 500.f);
    {
        FVector Move;
        if (Step.Size() < Distance && Distance > 0.1f)
            Move = Step;
        else
            Move = Delta;

        FCheckResult Hit(1.f);
        FRotator OldRotation = Rotation;
        FRotator Facing = (-Normal.SafeNormal()).Rotation();
        INT Yaw = Facing.Yaw & 0xfffc;
        FRotator NewRotation;
        NewRotation.Pitch = Facing.Pitch & 0xfffc;
        NewRotation.Roll = 0;
        NewRotation.Yaw = FixedTurnTo(Yaw, 1000.f, OldRotation.Yaw);
        ULevel *Level = XLevel;
        Level->MoveActor(this, Move, NewRotation, Hit);
    }

    {
        // Climb from rung to rung or slide. The rungs are 64 units apart.
        FVector OldLocation = Location;
        FVector Accel = Acceleration;
        FVector Move;
        if (appFabs(Accel.Y) > 10.f) {
            FLOAT Height = Location.Z - (ZipP1.Z < ZipP2.Z ? ZipP1.Z : ZipP2.Z) - 26.f - 2.f;
            FLOAT Rest = Height - (INT)(Height / 64.f) * 64;
            if (Rest > 32.f)
                Rest -= 64.f;
            FLOAT Speed = -100.f;
            if (Rest < 0.f)
                Speed = 100.f;
            Velocity = GMath_Zero;
            if (appFabs(Speed * DeltaTime) > appFabs(Rest))
                Velocity.Z = -(Rest / DeltaTime);
            else
                Velocity.Z = Speed;
            if (appFabs(Velocity.Z) < 2.f)
                Velocity.Z = 0.f;
            Move = Velocity * DeltaTime;
        } else if (appFabs(Accel.X) > 10.f) {
            Velocity.Z += Accel.X * DeltaTime;
            if (Accel.X < -524.5f && Velocity.Z > -200.f)
                Velocity.Z = -200.f;
            if (Velocity.Z < -700.f)
                Velocity.Z = -700.f;
            if (Accel.X > 0.f) {
                if (Velocity.Z > -64.f)
                    Velocity.Z = -64.f;
                FLOAT Height = Location.Z - (ZipP1.Z < ZipP2.Z ? ZipP1.Z : ZipP2.Z) - 26.f - 2.f;
                FLOAT Rest = Height - (INT)(Height / 64.f) * 64;
                if (-(Velocity.Z * DeltaTime) > Rest) {
                    Velocity.Z = -(Rest / DeltaTime);
                    Controller->eventTopSynchro();
                }
            }
            Move = Velocity * DeltaTime;
        } else {
            Move = FVector(0.f, 0.f, Accel.Z) * DeltaTime;
        }
        MoveAlongLadder(Move, OldLocation, Hang, DeltaTime);
    }
}

// Scaffolding for the link, not part of the unit. Another object holds the pointer's address.
void Escape(void *);

void Driver_PhysOnLadder(ASBasePawn *Pawn, FLOAT DeltaTime)
{
    Escape((void *)&GMath_Zero);
    Pawn->physOnLadder(DeltaTime);
}
