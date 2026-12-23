// versus_pawn_zip_line_physics.cpp -- moves a pawn along a zip line
#define PAWN_ZERO_THROUGH_POINTER
#include "versus_pawn_vector_normalize.h"

FLOAT PointDistToLine(FVector &OutClosest, const FVector &Point, const FVector &Origin,
                      const FVector &LinePoint);
INT FixedTurnTo(INT Desired, FLOAT Rate, INT Current);

inline void AController::eventNoGE()
{
    ProcessEvent(FindFunctionChecked(NAME_NoGE, 0), 0, 0);
}

// ASBasePawn::physLinear: slides the pawn along its zip line. The name is that of the symbol list
// for this address.
void ASBasePawn::physLinear(FLOAT DeltaTime, INT Iterations)
{
    bSimulateGravity = 0;
    {
        // Hang the hands on the line and face along it.
        FVector ArmsZone = m_ZipLineArmsZone;
        if (bIsZipSpeed)
            ArmsZone.Z -= ((ASBasePawn *)GetClass()->Defaults.Data)->CollisionHeight - ZipHeight;
        FCoords World = ToWorld();
        FVector Arms = ArmsZone.TransformPointBy(World);
        FVector Nearest;
        PointDistToLine(Nearest, Arms, ZipP1, ZipP2);

        FVector Line;
        Line = ZipP1 - ZipP2;
        Line.Z = 0.f;
        if (Line.Size2D() > 0.f) {
            Line.Normalize();
            FCoords Coords = GMath.UnitCoords / Rotation;   // NOTE: original never uses it
            FVector Facing(Line.X, Line.Y, 0.f);
            Facing.Normalize();
            INT Yaw = Facing.Rotation().Yaw & 0xfffc;
            Nearest.Z -= ArmsZone.Z;
            FVector Delta = Nearest - Location;
            FLOAT Distance = Delta.Size();
            FVector Step = Delta.SafeNormal() * (DeltaTime * 500.f);
            {
                FVector Move;
                if (Step.Size() < Distance && Distance > 0.1f)
                    Move = Step;
                else
                    Move = Delta;

                FCheckResult Hit(1.f);
                FRotator NewRotation = Rotation;
                NewRotation.Yaw = FixedTurnTo(Yaw, 3000.f, NewRotation.Yaw);
                ULevel *Level = XLevel;
                Level->MoveActor(this, Move, NewRotation, Hit);
                if (Hit.Time < 1.f) {
                    AController *Player = Controller;
                    if (Player) {
                        AActor *Other = Hit.Actor;
                        if (Other && Other->IsA(ASBasePawn::StaticClass()))
                            Player->eventDropAttack((ASBasePawn *)Other);
                        else
                            Player->eventNoGE();
                    }
                }
            }
        }
    }

    // Speed up down the slope until the ground speed is reached.
    FLOAT Speed = Velocity.Size();
    FVector Slope = ZipP1 - ZipP2;
    if (Slope.Z > 0.f)
        Slope = -Slope;
    if ((Slope | Velocity) < 0.f) {
        Velocity = GMath_Zero;
        Speed = 0.f;
    }
    if (Speed < GroundSpeed) {
        FVector AccelDir = Acceleration.IsZero() ? Acceleration : Acceleration.SafeNormal();
        calcVelocity(AccelDir, DeltaTime, GroundSpeed, 8.f, 0, 1);
    } else {
        Acceleration = Velocity * (GroundSpeed - Speed) * 0.03f;
        Velocity = Velocity + Acceleration * DeltaTime;
    }

    {
        FVector Move = Velocity * DeltaTime;
        FVector Adjusted(0.f, 0.f, 0.f);
        FVector OldLocation = Location;
        if (!Adjusted.IsZero()) {
            FCheckResult Hit(1.f);
            ULevel *Level = XLevel;
            Level->MoveActor(this, Adjusted, Rotation, Hit);
        }
        if (!Move.IsZero()) {
            FCheckResult Hit(1.f);
            ULevel *Level = XLevel;
            Level->MoveActor(this, Move, Rotation, Hit);
            if (Hit.Time < 1.f) {
                bSimulateGravity = 1;
                if (Controller)
                    Controller->eventNotifyHitWall(Hit.Normal, Hit.Actor);
            }
        }
        Velocity = (Adjusted + Location - OldLocation) / DeltaTime;
    }
}

// Scaffolding for the link, not part of the unit. Another object holds the pointer's address.
void Escape(void *);

void Driver_PhysLinear(ASBasePawn *Pawn, FLOAT DeltaTime)
{
    Escape((void *)&GMath_Zero);
    Pawn->physLinear(DeltaTime, 0);
}
