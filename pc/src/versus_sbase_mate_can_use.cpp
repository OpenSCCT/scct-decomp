// versus_sbase_mate_can_use.cpp -- when a player can interact with a teammate
#define VERSUS_ROTATOR_VECTOR_CALLED   // retail calls the copy out of line
#include "versus_sbase_mine_types.h"

// ASMateInteraction::CanUse: a living teammate within 200 units whom the player faces and who
// faces the player, with nothing between them
UBOOL ASMateInteraction::CanUse(ASPlayerController *TheController)
{
    if (!TheController || !TheController->Pawn)
        return 0;
    for (INT i = 0; i < GetLevel()->DynamicActors.Num(); i++) {
        ASBasePawn *Other = (ASBasePawn *)GetLevel()->DynamicActors(i);
        if (!Other || Other->Health <= 0 || Other->bLyingOnGround)
            continue;
        FVector Direction, OtherDirection;
        Direction = Other->Location - TheController->Pawn->Location;
        Direction.Normalize();
        OtherDirection = Other->Rotation.Vector();
        OtherDirection.Normalize();
        FCheckResult Hit(1.0f, 0);
        if (Other && Other != TheController->Pawn
            && Other->SPawnType == ((ASBasePawn *)TheController->Pawn)->SPawnType
            && (Other->Location - TheController->Pawn->Location).Size() < 200.0f
            && (Direction | TheController->Pawn->Rotation.Vector()) > 0.75
            && -(OtherDirection | TheController->Pawn->Rotation.Vector()) > 0.75
            && GetLevel()->SingleLineCheck(Hit, this, Other->Location,
                                           TheController->Pawn->Location, 0x86, GMath_Zero)) {
            if (Mate != Other) {
                Mate = Other;
                eventReplicateMate(Other);
            }
            return 1;
        }
    }
    return 0;
}

// Scaffolding for the link, not part of the unit.
UBOOL Driver_CanUse(ASMateInteraction *Interaction, ASPlayerController *Player)
{
    return Interaction->ASMateInteraction::CanUse(Player);
}
