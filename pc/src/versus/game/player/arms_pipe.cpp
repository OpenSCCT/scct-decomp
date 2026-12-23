// arms_pipe.cpp -- the pipe the player's arms can grab
#define VERSUS_COORDS_SUBTRACT_POINT_CALLED   // retail calls the copy out of line
#include "splayer_geometry.h"

// The angles as the network sends them, without their two low bits. Name invented.
inline FRotator RoundTurn(const FRotator &R)
{
    return FRotator(R.Pitch & 0xfffc, R.Yaw & 0xfffc, R.Roll & 0xfffc);
}

// The arms found a pipe. Name invented.
UBOOL ASPlayerController::CheckPipe(FGeometricElement *Element, FGeometricElement *Second,
                                    const FVector &Center, FLOAT Radius)
{
    FVector Closest, Direction;
    Element->FindClosest(Closest, Direction, Center);
    FVector First, Last;
    Element->GetEnds(First, Last);

    FLOAT High = Last.Z;
    FLOAT Top, Bottom;
    if (High > First.Z) {
        Top = High;
        Bottom = First.Z;
    } else {
        Bottom = High;
        Top = First.Z;
    }
    FLOAT Above = Top - Pawn->Location.Z;
    FLOAT Below = Pawn->Location.Z - Bottom;
    if (Pawn->bIsCrouched) {
        Below += 87.5f - Pawn->CollisionHeight;
    }
    if (Above < 85.0f || Below < 85.0f) {
        return 0;
    }
    FVector View = Pawn->Rotation.Vector();
    View = View.SafeNormal();
    FRotator Facing = RoundTurn((-Direction).Rotation());
    FVector Position;
    Position = First + Direction * SBPawn->m_PipeArmsZone.X;
    Position.Z += Pawn->CollisionHeight + 2.0f;
    SBPawn->m_geoNormal = Direction;
    FVector ToPipe = First - Pawn->Location + Direction * 35.0f;
    if (ToPipe.Size2D() < 20.0f && (View | Direction) < -0.7f
        && ((Direction | Pawn->Acceleration.SafeNormal()) < -0.7f
            || Pawn->Physics == PHYS_RootMotion)) {
        eventPipe(Position, Facing);
    }
    return 1;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_arms_pipe(ASPlayerController *Player, FGeometricElement **Elements, FVector *Center)
{
    Escape(&GMath);
    if (Player->CheckPipe(Elements[2], Elements[1], *Center, Center->X)) {
        Escape(Player);
    }
}
