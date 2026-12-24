// pawn_physics_tick.cpp -- the per-tick physics entry of the SBase pawns

#include "pawn_physics_layout.h"

struct AActor_eventPostTouch_Parms {
    AActor *Other;
};

inline void AActor::eventPostTouch(AActor *Other)
{
    if (IsProbing(NAME_PostTouch)) {
        AActor_eventPostTouch_Parms Parms;
        Parms.Other = Other;
        ProcessEvent(FindFunctionChecked(NAME_PostTouch, 0), &Parms, 0);
    }
}

// ASBasePawn::performPhysics
void ASBasePawn::performPhysics(FLOAT DeltaTime)
{
    FVector OldVelocity = Velocity;
    OldZ = Location.Z;
    startNewPhysics(DeltaTime, 0);
    bSimulateGravity = Physics == PHYS_Falling || Physics == PHYS_Walking;
    if (Controller) {
        Controller->MoveTimer -= DeltaTime;
        if (!bInterpolating
            && (bCrawler || Rotation != DesiredRotation || RotationRate.Roll > 0
                || IsHumanControlled()))
            physicsRotation(DeltaTime, OldVelocity);
    }
    OldAcceleration = Acceleration;
    AvgPhysicsTime = 0.8f * AvgPhysicsTime + 0.2f * DeltaTime;
    if (PendingTouch) {
        PendingTouch->eventPostTouch(this);
        if (PendingTouch) {
            AActor *OldTouch = PendingTouch;
            PendingTouch = OldTouch->PendingTouch;
            OldTouch->PendingTouch = 0;
        }
    }
}

// Follows the recorded unit at 0xafdf0 (actor/pawn.cpp), which declares its own classes.

// The link reads the functions below as context. Other sources record them.

__declspec(noinline) UBOOL APawn::IsHumanControlled()
{
    if (Controller && Controller->bIsAPlayerController)
        return 1;
    return 0;
}
