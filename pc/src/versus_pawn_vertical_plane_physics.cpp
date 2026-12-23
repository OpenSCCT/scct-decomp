// versus_pawn_vertical_plane_physics.cpp -- moves a pawn over the fence it climbs
#define PAWN_ZERO_THROUGH_POINTER
#include "versus_pawn_physics_layout.h"

// ASBasePawn::physOnVerticalPlane. The name is that of the symbol list for this address.
void ASBasePawn::physOnVerticalPlane(FLOAT DeltaTime, INT Iterations)
{
    FVector OldLocation = Location;
    FLOAT Climb = Acceleration.Z;
    FVector NextLocation;
    NextLocation = Location + Acceleration * DeltaTime;
    if (Climb > 0.f) {
        FGeometricElement *Current = 0;
        FGeometricElement *Next = 0;
        FindClimbables(Current, Next);
        if (Current) {
            FLOAT Radius = m_CurrentArmsRadius;
            FVector ArmsZone = m_CurrentArmsZone;
            FCoords World = ToWorld();
            FVector Arms = ArmsZone.TransformPointBy(World);
            if (Current->GetKind() == GEO_Fence2D && Controller
                && Controller->TryFenceTop(Current, Arms, Next, Radius))
                Acceleration.Z = 0.f;
        }
    }

    FVector HitNormal;
    AActor *Wall;
    FVector HitLocation;
    if (CheckFence(HitNormal, &Wall, NextLocation, &HitLocation) != 1) {
        Acceleration.X = Acceleration.Y = Acceleration.Z = 0.f;
    } else {
        FVector Delta = HitLocation + HitNormal * (CollisionRadius + 2.f) - NextLocation;
        Delta.Z = 0.f;
        if (Delta.Size2D() < 0.1f)
            Delta = GMath_Zero;
        FCheckResult Hit(1.f);
        FRotator NewRotation = (-HitNormal).Rotation();
        GetLevel()->MoveActor(this, Delta + Acceleration * DeltaTime, NewRotation, Hit);
        if (Hit.Time < 1.f && Hit.Normal.Z > 0.707f && Controller)
            Controller->eventMyNotifyLanded(Hit.Normal, (1.f - Hit.Time) * DeltaTime, Hit.Actor);
    }
    Velocity = (Location - OldLocation) / DeltaTime;
}

// Scaffolding for the link, not part of the unit. Another object holds the pointer's address.
void Escape(void *);

void Driver_PhysOnVerticalPlane(ASBasePawn *Pawn, FLOAT DeltaTime)
{
    Escape((void *)&GMath_Zero);
    Pawn->physOnVerticalPlane(DeltaTime, 0);
}
