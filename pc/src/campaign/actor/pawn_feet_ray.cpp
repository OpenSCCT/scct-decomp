// pawn_feet_ray.cpp -- APawn: what lies under a foot
#include "pawns.h"

// APawn::CastFeetRay: looks down from a toe. A toe outside the cylinder of the pawn is brought back to its edge first.
// The name is that of the native.
AActor *APawn::CastFeetRay(FVector *HitLocation, FVector *HitNormal, const FVector &ToePos, UMaterial **OutMaterial,
    UPrimitive **OutPrimitive, INT RayID)
{
    FVector Start = ToePos;
    FVector Delta(Start.X - Location.X, Start.Y - Location.Y, 0.0f);
    FVector Side = Delta;
    Side.Normalize();
    Side *= Delta.Size2D() + 10.0;
    if (Side.SizeSquared2D() > CollisionRadius * CollisionRadius) {
        FVector Edge = Side;
        Edge.Normalize();
        Edge *= CollisionRadius - 10.0f;
        Start.X = Edge.X + Location.X;
        Start.Y = Edge.Y + Location.Y;
    }
    FVector End = Start;
    End.Z -= 100.0f;
    FVector Extent(10.0f, 10.0f, 1.0f);
    return TraceCheck(*HitLocation, *HitNormal, End, Start, Extent, OutMaterial,
        bIsPlayerPawn ? ETT_AsPlayer : ETT_AsNPC, 1, OutPrimitive, RayID);
}
