// versus_pawn_zip_speed_collision.cpp -- SBasePawn collision change on entering the zip-speed pose.
#include "versus_pawn_collision_math.h"
#include "versus_pawn_action_events.h"

class ULevel {
public:
    UBOOL FarMoveActor(AActor *Actor, const FVector &Destination,
                       UBOOL bTest, UBOOL bNoCheck, UBOOL bAttachedMove);
};

enum { ROLE_SimulatedProxy = 2 };

// FAKEMATCH: SetZipSpeed is a member of ASBasePawn. The header that declares ASBasePawn
// belongs to other units, so a derived stand-in class declares it here.
class ASBasePawnZipSpeedCollision : public ASBasePawn {
public:
    void SetZipSpeed();
};

// ASBasePawn::SetZipSpeed is a descriptive name: the counterpart of UnZipSpeed.
void ASBasePawnZipSpeedCollision::SetZipSpeed()
{
    if (CollisionHeight == ZipHeight)
        return;
    if (Role == ROLE_SimulatedProxy)
        return;
    initSlowReplication = 1;
    FVector DefaultPrePivot = static_cast<AActor *>(Class->Defaults.Data)->PrePivot;
    FLOAT OldHeight = CollisionHeight;
    SetCollisionSize(CrouchRadius, ZipHeight);
    FLOAT HeightAdjust = OldHeight - ZipHeight;
    FVector NewLocation(Location);
    NewLocation.Z += HeightAdjust;
    GetLevel()->FarMoveActor(this, NewLocation, 0, 0, 1);
    PrePivot = DefaultPrePivot;
    PrePivot.Z -= HeightAdjust;
    bIsZipSpeed = 1;
    ZoneConfig = 2;
    ZoneConfigForClient = 2;
}

// Link scaffolding. ASBasePawn::ExecuteAction, the one retail caller, reaches the call from an arm
// of its action switch with the pawn held in a register.
void Driver_SetZipSpeed(ASBasePawnZipSpeedCollision *Pawn, INT Action)
{
    switch (Action) {
    case 0:
        Pawn->SetZipSpeed();
        break;
    case 1:
        Pawn->ZoneConfig = 0;
        break;
    }
}
