// placeable_charge_methods.cpp -- AEPlaceableCharge: a charge that is put on a wall
#include "../../level/level.h"
#include "../interactions/interact_object.h"
#include "../pawn/echelon_pawn.h"
#include "../player/echelon_player_controller.h"
#include "placeable_charge.h"

// AEPlaceableCharge::CalculatePosition: takes the charge out of the hand of the player and puts it
// on what is in front of him.
void AEPlaceableCharge::CalculatePosition()
{
    FVector HitNormal;
    FVector HitLocation;
    FCoords Coords = GMath.UnitCoords / EPC->Pawn->Rotation;
    FVector Start = Location - Coords.XAxis * 10.0f;
    FVector End = Location + Coords.XAxis * (EPC->Pawn->CollisionRadius * 2.0f);
    AActor *Hit = EPC->Pawn->TraceCheck(HitLocation, HitNormal, End, Start, GDefaultVector, 0,
        ETT_AsProj, 1);
    if (!Hit)
        HitLocation = Location;
    EPC->EPawn->HandItem = 0;
    FVector Direction = EPC->Pawn->Rotation.Vector();
    if ((HitNormal | Direction) > 0)
        HitNormal = -HitNormal;
    SetLocation(HitLocation);
    SetRotation(HitNormal.Rotation());
    SetBase(Hit);
    Interaction->Interact(EPC);
}
