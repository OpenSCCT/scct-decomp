// backpack_can_use.cpp -- finds the teammate whose backpack has something for a player

#define VERSUS_ROTATOR_VECTOR_CALLED
#include "defense_engine.h"
#define VERSUS_ROTATOR_VECTOR_CALLED   // retail calls the copy out of line
#include "../../math/core_math.h"

#include "defense_layout.h"
#include "../../object/uclass_defaults.h"

// FVector::Normalize (retail also holds it out of line at 0x4f7a0)
inline UBOOL FVector::Normalize()
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum >= 1e-8f) {
        FLOAT Scale = 1.0f / (FLOAT)sqrt(SquareSum);
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return 1;
    }
    return 0;
}

// The direction the rotation points in: FRotator::Vector where retail has it inline.
inline FVector RotationVector(const FRotator &Rotation)
{
    return (GMath.UnitCoords / Rotation).XAxis;
}

inline FLOAT Dot(const FVector &A, const FVector &B)
{
    return A.X * B.X + A.Y * B.Y + A.Z * B.Z;
}

// ASBackPackInteraction::CanUse: a teammate within 200 units whom the player faces and who faces
// the player, with nothing between them, whose backpack holds a charge of a gadget the player is
// short of
UBOOL ASBackPackInteraction::CanUse(ASPlayerController *TheController)
{
    if (!TheController->Pawn)
        return 0;
    ASGadget *Gadget = ((ASBasePawn *)TheController->Pawn)->MyGadget;
    INT Count = 0;
    BYTE bFull[4] = { 0, 0, 0, 0 };
    for (; Gadget; Gadget = Gadget->MyGadget) {
        if (IsKindOf(Gadget, ASGadTorche::StaticClass())
            || IsKindOf(Gadget, ASGadTorcheLaser::StaticClass()))
            continue;
        if (Count < 4)
            bFull[Count] = Gadget->Charge >= ((ASGadget *)Gadget->Class->GetDefaultObject())->Charge;
        Count++;
    }
    if (bFull[0] && bFull[1] && bFull[2] && bFull[3])
        return 0;
    for (INT i = 0; i < XLevel->Pawns.Num(); i++) {
        ASBasePawn *Other = (ASBasePawn *)XLevel->Pawns(i);
        if (!Other || Other->Health <= 0 || Other->bLyingOnGround)
            continue;
        FVector Direction, OtherDirection;
        Direction = Other->Location - TheController->Pawn->Location;
        Direction.Normalize();
        OtherDirection = RotationVector(Other->Rotation);
        OtherDirection.Normalize();
        FCheckResult Hit;
        if (Other != TheController->Pawn
            && Other->SPawnType == ((ASBasePawn *)TheController->Pawn)->SPawnType
            && (Other->Location - TheController->Pawn->Location).Size() < 200.0f
            && Dot(Direction, TheController->Pawn->Rotation.Vector()) > 0.75
            && -Dot(OtherDirection, TheController->Pawn->Rotation.Vector()) > 0.75
            && GetLevel()->SingleLineCheck(Hit, this, Other->Location,
                                           TheController->Pawn->Location, 0x86, GMath_Zero)) {
            if ((((Other->aNbChargesGad_Mate_A0 > 0 && !bFull[0])
                  || (Other->aNbChargesGad_Mate_A1 > 0 && !bFull[1])
                  || (Other->aNbChargesGad_Mate_A2 > 0 && !bFull[2])
                  || (Other->aNbChargesGad_Mate_A3 > 0 && !bFull[3]))
                 && Other->aBackPackOwner_A == TheController->Pawn)
                || (((Other->aNbChargesGad_Mate_B0 > 0 && !bFull[0])
                     || (Other->aNbChargesGad_Mate_B1 > 0 && !bFull[1])
                     || (Other->aNbChargesGad_Mate_B2 > 0 && !bFull[2])
                     || (Other->aNbChargesGad_Mate_B3 > 0 && !bFull[3]))
                    && Other->aBackPackOwner_B == TheController->Pawn)) {
                if (Mate != Other) {
                    Mate = Other;
                    eventReplicateMate(Other);
                }
                return 1;
            }
        }
    }
    return 0;
}

// Scaffolding for the link, not part of the unit.
UBOOL Driver_CanUse(ASBackPackInteraction *Interaction, ASPlayerController *Player)
{
    return Interaction->ASBackPackInteraction::CanUse(Player);
}

// The link reads the functions below as context. Other sources record them.

// ASBackPackInteraction::eventReplicateMate (recorded as
// versus-script-event-replicate-mate-1b9a70)
__declspec(noinline) void ASBackPackInteraction::eventReplicateMate(ASBasePawn *Mate)
{
    ASMateInteraction_eventReplicateMate_Parms Parms;
    Parms.Mate = Mate;
    ProcessEvent(FindFunctionChecked(NAME_ReplicateMate, 0), &Parms, 0);
}

#pragma intrinsic(sqrt)

// FVector::SafeNormalInPlace
__declspec(noinline) FVector FVector::SafeNormalInPlace()
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum >= 1.e-8f) {
        FLOAT Scale = 1.0f / (FLOAT)sqrt(SquareSum);
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return *this;
    }
    return GMath_Zero;
}

// FRotator::Vector
__declspec(noinline) FVector FRotator::Vector()
{
    return (GMath.UnitCoords / *this).XAxis;
}

typedef FVector (FRotator::*VectorMethod)();
void Escape(void *);
void Driver_Vector()
{
    VectorMethod M = &FRotator::Vector;
    Escape(&M);
}
