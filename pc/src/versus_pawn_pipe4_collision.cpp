// versus_pawn_pipe4_collision.cpp -- SBasePawn collision change on entering the pipe-4 pose.
#include "versus_pawn_collision_math.h"
#include "versus_pawn_action_events.h"

class ULevel {
public:
    UBOOL FarMoveActor(AActor *Actor, const FVector &Destination,
                       UBOOL bTest, UBOOL bNoCheck, UBOOL bAttachedMove);
};

enum { ROLE_SimulatedProxy = 2 };

// FAKEMATCH: SetColForPipe4 is a member of ASBasePawn. The header that declares ASBasePawn
// belongs to other units, so a derived stand-in class declares it here.
class ASBasePawnPipe4Collision : public ASBasePawn {
public:
    void SetColForPipe4();
};

// ASBasePawn::SetColForPipe4 is a descriptive name: the counterpart of SetColAfterPipe4.
// The FLOAT at +0xa74 is still inside the header's unk_a74 range.
void ASBasePawnPipe4Collision::SetColForPipe4()
{
    if (bIsPipe4Decal)
        return;
    if (Role == ROLE_SimulatedProxy)
        return;
    bIsPipe4Decal = 1;
    if (CollisionHeight == Pipe4Height)
        return;
    FLOAT HeightAdjust = CollisionHeight - Pipe4Height;
    initSlowReplication = 1;
    SetCollisionSize(CollisionRadius, Pipe4Height);
    FVector NewLocation(Location);
    NewLocation.Z += HeightAdjust;
    GetLevel()->FarMoveActor(this, NewLocation, 1, 0, 1);
    PrePivot = static_cast<AActor *>(Class->Defaults.Data)->PrePivot;
    PrePivot.Z -= *(FLOAT *)unk_a74;
    ZoneConfig = 3;
    ZoneConfigForClient = 3;
}

// Link scaffolding. ASBasePawn::ExecuteAction, the one retail caller, reaches the call from an arm
// of its action switch with the pawn held in a register.
void Driver_SetColForPipe4(ASBasePawnPipe4Collision *Pawn, INT Action)
{
    switch (Action) {
    case 0:
        Pawn->SetColForPipe4();
        break;
    case 1:
        Pawn->ZoneConfig = 0;
        break;
    }
}
