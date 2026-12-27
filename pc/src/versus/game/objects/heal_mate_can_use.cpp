// heal_mate_can_use.cpp -- finds the wounded teammate a player can heal

#define VERSUS_ROTATOR_VECTOR_CALLED
#include "../gadgets/defense_engine.h"
#include "../../math/core_math.h"

#include "../gadgets/defense_layout.h"
#include "../../object/uclass_defaults.h"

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
            && Other->Health != ((ASBasePawn *)Other->Class->GetDefaultObject())->Health
            && Other->SPawnType == ((ASBasePawn *)TheController->Pawn)->SPawnType
            && (Other->Location - TheController->Pawn->Location).Size() < 200.0f
            && Dot(Direction, TheController->Pawn->Rotation.Vector()) > 0.75
            && -Dot(OtherDirection, TheController->Pawn->Rotation.Vector()) > 0.75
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
UBOOL Driver_CanUse(ASHealMateInteraction *Interaction, ASPlayerController *Player)
{
    return Interaction->ASHealMateInteraction::CanUse(Player);
}

// The link reads the functions below as context. Other sources record them.

// ASHealMateInteraction::eventReplicateMate (0x1b9a70, recorded as
// versus-script-event-replicate-mate-1b9a70)
__declspec(noinline) void ASHealMateInteraction::eventReplicateMate(ASBasePawn *Mate)
{
    ASMateInteraction_eventReplicateMate_Parms Parms;
    Parms.Mate = Mate;
    ProcessEvent(FindFunctionChecked(NAME_ReplicateMate, 0), &Parms, 0);
}

#pragma intrinsic(sqrt)

// FVector::Normalize (0x4f7a0)
inline UBOOL FVector::Normalize()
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
void Driver_VectorOperators()
{
    FVector (FVector::*Minus)(const FVector &) const = &FVector::operator-;
    FLOAT (FVector::*Length)() const = &FVector::Size;
    UBOOL (FVector::*Unit)() = &FVector::Normalize;
    Escape(&Minus);
    Escape(&Length);
    Escape(&Unit);
}
