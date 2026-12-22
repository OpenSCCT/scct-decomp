// versus_sbase_heal_mate_can_use.cpp -- finds the wounded teammate a player can heal
#define VERSUS_ROTATOR_VECTOR_CALLED
#include "versus_sbase_defense_engine.h"

inline FLOAT Dot(const FVector &A, const FVector &B)
{
    return A.X * B.X + A.Y * B.Y + A.Z * B.Z;
}

// ASHealMateInteraction::CanUse: a wounded teammate within 200 units whom the player faces and who
// faces the player, with nothing between them
UBOOL ASHealMateInteraction::CanUse(ASPlayerController *TheController)
{
    if (!TheController || !TheController->Pawn || TheController->iHealShot <= 0)
        return 0;
    for (INT i = 0; i < XLevel->Pawns.Num(); i++) {
        ASBasePawn *Other = (ASBasePawn *)XLevel->Pawns(i);
        if (!Other || Other->Health <= 0 || Other->bLyingOnGround)
            continue;
        FVector Direction, OtherDirection;
        Direction = Other->Location - TheController->Pawn->Location;
        Direction.Normalize();
        OtherDirection = Other->Rotation.Vector();
        OtherDirection.Normalize();
        FCheckResult Hit(1.0f, 0);
        if (Other != TheController->Pawn
            && Other->Health != ((ASBasePawn *)Other->Class->Defaults)->Health
            && Other->SPawnType == ((ASBasePawn *)TheController->Pawn)->SPawnType
            && (Other->Location - TheController->Pawn->Location).Size() < 200.0f
            && Dot(Direction, TheController->Pawn->Rotation.Vector()) > 0.75
            && -Dot(OtherDirection, TheController->Pawn->Rotation.Vector()) > 0.75
            && GetLevel()->SingleLineCheck(Hit, this, Other->Location,
                                           TheController->Pawn->Location, 0x86, *GMath_Zero)) {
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
UBOOL Driver_CanUse(ASHealMateInteraction *Interaction, ASPlayerController *Player)
{
    return Interaction->ASHealMateInteraction::CanUse(Player);
}
