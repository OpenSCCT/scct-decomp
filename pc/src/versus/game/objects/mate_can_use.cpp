// mate_can_use.cpp -- when a player can interact with a teammate

#include "../gadgets/mine_types.h"
#include "../../math/core_math.h"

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

// The link reads the functions below as context. Other sources record them.

#pragma intrinsic(sqrt)

struct ASMateInteraction_eventReplicateMate_Parms {
    ASBasePawn *TheMate;
};

// ASMateInteraction::eventReplicateMate (0x1b9a70, recorded as
// versus-script-event-replicate-mate-1b9a70)
__declspec(noinline) void ASMateInteraction::eventReplicateMate(ASBasePawn *TheMate)
{
    ASMateInteraction_eventReplicateMate_Parms Parms;
    Parms.TheMate = TheMate;
    ProcessEvent(FindFunctionChecked(NAME_ReplicateMate, 0), &Parms, 0);
}

// FVector::Normalize (0x4f7a0)
UBOOL FVector::Normalize()
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum >= 1.e-8f) {
        FLOAT Scale = 1.0f / (FLOAT)sqrt(SquareSum);
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return 1;
    }
    return 0;
}

// Their addresses are taken, as in the program, so that they keep the ordinary convention.
void Escape(void *);
void Driver_VectorMembers()
{
    FVector (FVector::*Minus)(const FVector &) const = &FVector::operator-;
    FLOAT (FVector::*Length)() const = &FVector::Size;
    UBOOL (FVector::*Unit)() = &FVector::Normalize;
    FVector (FRotator::*Direction)() = &FRotator::Vector;
    Escape(&Minus);
    Escape(&Length);
    Escape(&Unit);
    Escape(&Direction);
}
