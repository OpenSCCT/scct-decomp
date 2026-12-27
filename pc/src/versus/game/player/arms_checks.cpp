// arms_checks.cpp -- what the arms of the player can grab: ladders, bars, pipes, zip lines
#define VERSUS_COORDS_SUBTRACT_POINT_CALLED   // retail calls the copy out of line
#include "splayer_geometry.h"
#include "../../object/uclass_defaults.h"

// The angles as the network sends them, without their two low bits. Name invented.
inline FRotator RoundTurn(const FRotator &R)
{
    return FRotator(R.Pitch & 0xfffc, R.Yaw & 0xfffc, R.Roll & 0xfffc);
}

extern "C" double __cdecl atan2(double, double);
#pragma intrinsic(atan2)

// Turns radians into the 65535 steps of a full circle.
const FLOAT UnitsPerRadian = 65535.f / (2.f * 3.1415926535897932f);

// A direction's angles, without a roll. Name invented.
// FAKEMATCH: the original calls FVector::Rotation, which the link of the whole program expanded
// here. The context's copy is kept a call for the functions that call it.
inline FRotator DirectionTurn(const FVector &V)
{
    FRotator R;
    R.Yaw = (INT)((FLOAT)atan2(V.Y, V.X) * UnitsPerRadian);
    R.Pitch = (INT)((FLOAT)atan2(V.Z, appSqrt(V.X * V.X + V.Y * V.Y)) * UnitsPerRadian);
    R.Roll = 0;
    return R;
}

// Scales a vector. Name invented.
// FAKEMATCH: the original is the vector's own operator*. The casts change nothing in the values;
// they put one load ahead of an addition, as retail has it.
inline FVector ScaledBy(const FVector &V, FLOAT Scale)
{
    return FVector((FLOAT)(V.X * Scale), (FLOAT)(V.Y * Scale), (FLOAT)(V.Z * Scale));
}

// The arms found a zip line. Name invented.
UBOOL ASPlayerController::CheckZipLine(FGeometricElement *Element, FGeometricElement *Second,
                                       const FVector &Center, FLOAT Radius)
{
    FVector Closest, Direction;
    Element->FindClosest(Closest, Direction, Center);
    FVector First, Last;
    Element->GetEnds(First, Last);

    FVector View = Pawn->Rotation.Vector();
    FVector Side(Direction.X, Direction.Y, 0.0f);
    Side.Normalize();
    FRotator Facing = RoundTurn(DirectionTurn(Side));
    Side = -Side;
    FVector Position = Closest + ScaledBy(Side, SBPawn->m_ZipLineArmsZone.X);
    Position.Z -= SBPawn->m_ZipLineArmsZone.Z;
    FLOAT DistanceSquared = (Position - Pawn->Location).SizeSquared();
    if (Pawn->Physics == PHYS_Falling && Pawn->Velocity.Z < 254.0f && Pawn->Velocity.Z > -1270.0f
        && DistanceSquared < SBPawn->m_ZipLineArmsRadius * SBPawn->m_ZipLineArmsRadius) {
        SBPawn->m_geoNormal = Direction;
        eventZipLine(Position, Facing);
        return 1;
    }
    return 0;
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

// Scaffolding for the link, not part of the units.
void Escape(void *);

void Driver_arms_zip(ASPlayerController *Player, FGeometricElement **Elements, FVector *Center)
{
    Escape(&GMath);
    if (Player->CheckZipLine(Elements[2], Elements[1], *Center, Center->X)) {
        Escape(Player);
    }
}

void Driver_arms_pipe(ASPlayerController *Player, FGeometricElement **Elements, FVector *Center)
{
    Escape(&GMath);
    if (Player->CheckPipe(Elements[2], Elements[1], *Center, Center->X)) {
        Escape(Player);
    }
}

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
