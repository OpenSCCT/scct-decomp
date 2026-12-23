// versus_share_object_interaction.cpp -- when a player can give a team mate a charge of a gadget
#include "versus_sbase_items_helpers.h"

extern "C" double __cdecl sqrt(double);

inline DOUBLE appSqrt(DOUBLE Value)
{
    return sqrt(Value);
}

// FVector::Normalize
inline UBOOL FVector::Normalize()
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum >= 1.e-8f) {
        FLOAT Scale = 1.0f / (FLOAT)appSqrt(SquareSum);
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return 1;
    }
    return 0;
}

// ASShareObjectInteraction::CanUse: the mate must stand close, face to face with the player, and
// have the player's gadget with fewer charges than it can hold.
UBOOL ASShareObjectInteraction::CanUse(ASPlayerController *TheController)
{
    if (!TheController || !TheController->Pawn)
        return 0;
    for (INT i = 0; i < GetLevel()->Actors.Num(); i++) {
        ASBasePawn *Other = (ASBasePawn *)GetLevel()->Actors(i);
        if (Other && Other->Health > 0 && !Other->bLyingOnGround) {
            FVector Direction, Facing;
            Direction = Other->Location - TheController->Pawn->Location;
            Direction.Normalize();
            Facing = Other->Rotation.Vector();
            Facing.Normalize();
            if (Other != TheController->Pawn
                && Other->SPawnType == ((ASBasePawn *)TheController->Pawn)->SPawnType
                && ((ASBasePawn *)TheController->Pawn)->SelectedGadget
                && ((ASBasePawn *)TheController->Pawn)->SelectedGadget->Charge >= 0
                && (Other->Location - TheController->Pawn->Location).Size() < 200.0f
                && (Direction | TheController->Pawn->Rotation.Vector()) > 0.75
                && -(Facing | TheController->Pawn->Rotation.Vector()) > 0.75) {
                FCheckResult Hit(1.0f, 0);
                GetLevel()->SingleLineCheck(Hit, this, TheController->Pawn->Location,
                                            Other->Location, 0x86, GMath_Zero);
                if (!Hit.Actor || Hit.Actor == Other) {
                    ASGadget *Gadget = ((ASBasePawn *)TheController->Pawn)->SelectedGadget;
                    if (Gadget->Charge > 0) {
                        for (INT j = 0; j < 4; j++) {
                            if (Gadget->GetUniqueIDByClass() == Other->aGadgetType[j]) {
                                INT NbCharges = 0;
                                switch (j) {
                                case 0:
                                    NbCharges = Other->aNbChargesGad0;
                                    break;
                                case 1:
                                    NbCharges = Other->aNbChargesGad1;
                                    break;
                                case 2:
                                    NbCharges = Other->aNbChargesGad2;
                                    break;
                                case 3:
                                    NbCharges = Other->aNbChargesGad3;
                                    break;
                                }
                                if (NbCharges < ((ASGadget *)Gadget->Class->GetDefaultObject())->Charge) {
                                    aActorToInteractWith = Other;
                                    return 1;
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    aActorToInteractWith = 0;
    return 0;
}
