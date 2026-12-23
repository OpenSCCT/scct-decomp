// arms_zip.cpp -- the zip line the player's arms can grab
#define VERSUS_COORDS_SUBTRACT_POINT_CALLED   // retail calls the copy out of line
#include "splayer_geometry.h"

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

// The angles as the network sends them, without their two low bits. Name invented.
inline FRotator RoundTurn(const FRotator &R)
{
    return FRotator(R.Pitch & 0xfffc, R.Yaw & 0xfffc, R.Roll & 0xfffc);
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

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_arms_zip(ASPlayerController *Player, FGeometricElement **Elements, FVector *Center)
{
    Escape(&GMath);
    if (Player->CheckZipLine(Elements[2], Elements[1], *Center, Center->X)) {
        Escape(Player);
    }
}
