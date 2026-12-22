// versus_sbase_pawn_landing.cpp -- how an SBasePawn lands
#define VERSUS_VECTOR_NOT_EQUAL_CALLED
#include "versus_sbase_pawn_moves.h"

// Whether a trace from the pawn down finds something close below it. The name is invented: retail
// has this code in both functions below.
__forceinline UBOOL IsFloorClose(ASBasePawn *P)
{
    FCheckResult Hit;
    Hit.Time = 1.f;
    FVector End = P->Location;
    End.Z -= P->CollisionHeight * 0.2f + 8.f;
    P->GetLevel()->SingleLineCheck(
        Hit, P, End, P->Location, 0x297,
        FVector(P->CollisionRadius, P->CollisionRadius, P->CollisionHeight) * 0.9f);
    return Hit.Time != 1.f;
}

// ASBasePawn::LandFrom (name invented): when the floor is close below the pawn, tells its
// controller that it landed and starts the next physics mode for the rest of the move.
UBOOL ASBasePawn::LandFrom(const FVector &HitNormal, AActor *HitActor, FLOAT RemainingTime,
                                  INT Iterations)
{
    if (!IsFloorClose(this))
        return 0;
    if (Controller && Controller->RemoteRole != ROLE_AutonomousProxy) {
        Floor = HitNormal;
        Controller->eventMyNotifyLanded(HitNormal, RemainingTime, HitActor);
        if (Physics == PHYS_Walking)
            Acceleration = Acceleration.SafeNormal();
        if (Physics != PHYS_RootMotion)
            startNewPhysics(RemainingTime, Iterations);
    }
    return 1;
}

// ASBasePawn::processLanded: with no floor close below, first moves the pawn to a free spot.
void ASBasePawn::processLanded(const FVector &HitNormal, AActor *HitActor, FLOAT RemainingTime,
                               INT Iterations)
{
    if (!IsFloorClose(this)) {
        FVector Spot = Location;
        FVector OldLocation = Location;
        if (XLevel->FindSpot(FVector(CollisionRadius, CollisionRadius, CollisionHeight) * 1.1f,
                             Spot)
            && !(Spot == Location)) {
            XLevel->FarMoveActor(this, Spot, 0, 0, 0);
            if (OldLocation != Location)
                return;
        }
    }
    Floor = HitNormal;
    if (Controller)
        Controller->eventMyNotifyLanded(HitNormal, RemainingTime, HitActor);
    if (Physics == PHYS_Walking)
        Acceleration = Acceleration.SafeNormal();
    if (Physics != PHYS_RootMotion)
        startNewPhysics(RemainingTime, Iterations);
}
