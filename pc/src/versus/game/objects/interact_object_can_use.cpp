// interact_object_can_use.cpp -- ASInteractObject::CanUse
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "../hud/hud_drawing_layout.h"
#pragma intrinsic(sqrt)

// UObject::IsA (0x92b40), a header function that retail calls here
__declspec(noinline) inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    if (!SomeBase || Class == SomeBase)
        return 1;
    return Class->PrimeProduct % SomeBase->Prime == 0;
}

// FVector::Normalize (0x4f7a0), a header function that retail calls here
__declspec(noinline) inline UBOOL FVector::Normalize()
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

// ASInteractObject::CanUse
UBOOL ASInteractObject::CanUse(ASPlayerController *TheController)
{
    if (bPresenceDetected || bInUse || !bUsable)
        return 0;
    if (IsA(ASAmmoStockInteraction::StaticClass()) && !TheController->SPawnType
        && !TheController->SBPawn->FindGadgetOfClass(ASGadBomb::StaticClass()))
        return 0;
    if (bInteractInFrontWithCollisions && MaxDistToInteract[0] == -1.0f)
        VirtualSlot79();

    APawn *Pawn = TheController->Pawn;
    FVector Direction = Location - Pawn->Location;
    Direction.Z = 0.0f;
    Direction.Normalize();
    FRotator Side = Rotation;
    Side.Yaw -= 0x3fff;
    return (Direction | Pawn->Rotation.Vector()) > 0.5f
           && (!bInteractInFront || (Direction | Rotation.Vector()) < -0.6f)
           && (!bInteractInFrontWithCollisions
               || (Location - TheController->Pawn->Location).Size()
                          < MaxDistToInteract[-(INT)(((Direction | Side.Vector()) + 1.0f) * -5.0f)]
                      && (Direction | Rotation.Vector()) < -0.6f);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
UBOOL Driver_InteractObjectCanUse(ASInteractObject *Object, ASPlayerController *Controller)
{
    UBOOL (UObject::*Test)(UClass *) const = &UObject::IsA;
    Escape(&Test);
    UBOOL (FVector::*Normalize)() = &FVector::Normalize;
    Escape(&Normalize);
    FVector (FRotator::*Vector)() = &FRotator::Vector;
    Escape(&Vector);
    FVector (FVector::*Minus)(const FVector &) const = &FVector::operator-;
    Escape(&Minus);
    FLOAT (FVector::*Size)() const = &FVector::Size;
    Escape(&Size);
    return Object->ASInteractObject::CanUse(Controller)
           + Object[1].ASInteractObject::CanUse(Controller);
}
