// versus_pawn_default_collision.cpp -- SBasePawn return to its class default collision size.
#include "versus_pawn_collision_math.h"
#include "versus_pawn_action_events.h"
#include "versus_level_trace_types.h"

// MoveActor is a guess at the name of the routine at 0x11b780, from its arguments and its place
// after FarMoveActor. Its five trailing flags are not identified.
class ULevel {
public:
    UBOOL MoveActor(AActor *Actor, const FVector &Delta, const FRotator &NewRotation,
                    FCheckResult &Hit, UBOOL, UBOOL, UBOOL, UBOOL, UBOOL);
};

enum { ROLE_SimulatedProxy = 2 };

// FAKEMATCH: ResetCollisionToDefault is a member of ASBasePawn. The header that declares
// ASBasePawn belongs to other units, so a derived stand-in class declares it here.
class ASBasePawnDefaultCollision : public ASBasePawn {
public:
    void ResetCollisionToDefault();
};

// ASBasePawn::ResetCollisionToDefault is a descriptive name.
void ASBasePawnDefaultCollision::ResetCollisionToDefault()
{
    initSlowReplication = 1;
    if (Role == ROLE_SimulatedProxy) {
        bIsCrouched = 0;
        return;
    }
    FLOAT HeightAdjust =
        static_cast<AActor *>(Class->Defaults.Data)->CollisionHeight - CollisionHeight;
    PrePivot = static_cast<AActor *>(Class->Defaults.Data)->PrePivot;
    SetCollisionSize(static_cast<AActor *>(Class->Defaults.Data)->CollisionRadius,
                     static_cast<AActor *>(Class->Defaults.Data)->CollisionHeight);
    FCheckResult Hit(1.f);
    BYTE bOldCollideWorld = bCollideWorld;
    bCollideWorld = 0;
    GetLevel()->MoveActor(this, FVector(0.f, 0.f, HeightAdjust), Rotation, Hit, 0, 0, 0, 0, 0);
    bCollideWorld = bOldCollideWorld;
    ZoneConfig = 0;
    ZoneConfigForClient = 0;
    bIsCrouched = 0;
}

// Link scaffolding. ASBasePawn::ExecuteAction, which holds all three retail call sites, reaches
// the call from arms of its action switch with the pawn held in a register.
void Driver_ResetCollisionToDefault(ASBasePawnDefaultCollision *Pawn, INT Action)
{
    switch (Action) {
    case 0:
        Pawn->ResetCollisionToDefault();
        break;
    case 1:
        Pawn->ZoneConfig = 0;
        break;
    }
}
