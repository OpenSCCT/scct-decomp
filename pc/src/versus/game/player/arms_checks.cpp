// arms_checks.cpp -- the ladder and the bar the player's arms can grab
#define VERSUS_COORDS_SUBTRACT_POINT_CALLED   // retail calls the copy out of line
#include "splayer_geometry.h"

// The arms found a narrow ladder, which can be climbed from both sides. Name invented.
UBOOL ASPlayerController::CheckNarrowLadder(FGeometricElement *Element, FGeometricElement *Second,
                                            const FVector &Center, FLOAT Radius)
{
    FVector Closest, Direction;
    Element->FindClosest(Closest, Direction, Center);
    FVector First, Last;
    Element->GetEnds(First, Last);

    FVector View = Pawn->Rotation.Vector();
    View = View.SafeNormal();
    SBPawn->m_geoNormal = Direction;
    FVector ToLadder = First - Pawn->Location + Direction * 35.0f;
    if (Last.Z - Pawn->Location.Z > Pawn->CollisionHeight
        && (!Pawn->bIsCrouched || SBPawn->UnCrouch(1))) {
        if (ToLadder.Size2D() < 20.0f) {
            FVector Speed = Pawn->Velocity;
            Speed.Z = 0.0f;
            FLOAT Facing = View | Direction;
            if ((Facing < -0.7f && (Direction | Pawn->Acceleration.SafeNormal()) < -0.7f)
                || (Pawn->Physics == PHYS_Falling && (Direction | Speed.SafeNormal()) < -0.7f
                    && Facing < -0.3f)
                || (Pawn->Physics == PHYS_RootMotion && (Direction | Speed.SafeNormal()) < -0.7f
                    && Facing < -0.3f)) {
                eventNarrowLadder();
            }
        } else {
            FVector ToBack = First - Pawn->Location - Direction * 35.0f;
            // FAKEMATCH: the original is most likely ToBack.Size2D(), as for ToLadder above.
            // The order of the operands is steered.
            if ((FLOAT)sqrt(ToBack.Y * ToBack.Y + ToBack.X * ToBack.X) < 20.0f) {
                FVector Speed = Pawn->Velocity;
                Speed.Z = 0.0f;
                FLOAT Facing = View | Direction;
                if ((Facing > 0.7f && (Direction | Pawn->Acceleration.SafeNormal()) > 0.7f)
                    || (Pawn->Physics == PHYS_Falling && (Direction | Speed.SafeNormal()) > 0.7f
                        && Facing > 0.3f)
                    || (Pawn->Physics == PHYS_RootMotion && (Direction | Speed.SafeNormal()) > 0.7f
                        && Facing > 0.3f)) {
                    eventNarrowLadder();
                }
            }
        }
    }
    return 1;
}

// The arms found a bar to hang from. Name invented.
UBOOL ASPlayerController::CheckHandOverHand(FGeometricElement *Element, FGeometricElement *Second,
                                            const FVector &Center, FLOAT Radius)
{
    FVector Closest, Direction;
    Element->FindClosest(Closest, Direction, Center);
    FVector First, Last;
    Element->GetEnds(First, Last);

    FVector View = Pawn->Rotation.Vector();
    View = View.SafeNormal();
    if ((Direction | View) < 0.0f) {
        Direction = -Direction;
    }
    FVector Position = Closest;
    Position.Z -= SBPawn->m_HandOverHandArmsZone.Z;
    FVector ToBar = Closest - Pawn->Location;
    if (Pawn->Physics == PHYS_Falling) {
        Position.Z += Pawn->PrePivot.Z - Pawn->GetClass()->GetDefaultActor()->PrePivot.Z;
        if ((First - Closest).SizeSquared2D() > 1225.0f && (Last - Closest).SizeSquared2D() > 1225.0f
            && Position.Z - 40.0f < Pawn->Location.Z && Pawn->Velocity.Z < 600.0f
            && Pawn->Velocity.Z > 0.0f && ToBar.SizeSquared2D() < 1000.0f) {
            SBPawn->m_geoNormal = Direction;
            eventHandOverHand();
            return 0;
        }
    }
    return 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_arms(ASPlayerController *Player, FGeometricElement **Elements, FVector *Center)
{
    Escape(&GMath);
    if (Player->CheckNarrowLadder(Elements[2], Elements[1], *Center, Center->X)) {
        Escape(Player);
    }
    if (Player->CheckHandOverHand(Elements[3], Elements[1], *Center, Center->X)) {
        Escape(Player);
    }
}
