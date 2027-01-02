// coop_interact_choice.cpp -- AECoopPlayerController: which move the two players can do together, and from where

#include "coop_player_controller.h"

// AECoopPlayerController::IsCoopActionAvailable (0x2d45e0) -- whether the partner offers a move that this player can
// join. The name is a guess from the list of methods.
UBOOL AECoopPlayerController::IsCoopActionAvailable()
{
    AECoopPlayerController *Peer = (AECoopPlayerController *)GetPeerEPC();
    UBOOL bAvailable = Peer ? Peer->m_bCoopActionAvailable : 0;
    if (!bAvailable)
        return 0;

    INT Found = 0;
    Peer = (AECoopPlayerController *)GetPeerEPC();
    for (INT Action = 1; Action < 5; Action++) {
        if (Peer && Peer->eventPerformingCoopInteract(Action))
            Found = Action;
    }
    return IsValidCoopInteract((eDynCoopMoves)Found, 0);
}

// AECoopPlayerController::CalculatedDestination (0x2d4830) -- the place in front of a wall where a player stands for a
// move together, and the direction away from the wall.
void AECoopPlayerController::CalculatedDestination(FVector HitLocation, FVector HitNormal, FVector *location,
    FRotator *rotation)
{
    FRotator Away = HitNormal.Rotation();
    FCoords Coords = GMath.UnitCoords / Away;
    *location = HitLocation;
    *location += Coords.XAxis * 60.0f;
    *rotation = Away;
}
