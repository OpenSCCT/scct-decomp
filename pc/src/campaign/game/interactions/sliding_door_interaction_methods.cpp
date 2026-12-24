// sliding_door_interaction_methods.cpp -- AESlidingDoorInteraction: a door that slides to the side
#include "../../actor/pawns.h"
#include "../ai/ai_controller.h"
#include "../objects/sliding_door.h"
#include "../pawn/echelon_pawn.h"
#include "sliding_door_interaction.h"

// AESlidingDoorInteraction::SetInteractLocation: overrides the function of AEDoorInteraction. The
// character stands before the door on the side to which it slides.
void AESlidingDoorInteraction::SetInteractLocation(APawn *interactPawn)
{
    AEPawn *InteractEPawn = (AEPawn *)interactPawn;
    FCoords Coords = GMath.UnitCoords / Owner->Rotation;
    if (InteractEPawn->bIsNPCPawn)
        bLeftSide = MyDoor->GetLocationSide(
            ((AEAIController *)InteractEPawn->Controller)->vDoorSideLocation) == eSide_Front;
    if (!bLeftSide)
        Coords.YAxis = -Coords.YAxis;
    FVector MovePos = Location;
    MovePos -= InteractEPawn->CollisionRadius * 1.2f * Coords.YAxis;
    if (InteractEPawn->bIsNPCPawn) {
        MovePos -= InteractEPawn->CollisionRadius * Coords.XAxis;
    } else {
        switch (MyActionType) {
        case DACT_OpenSlide:
            MovePos -= InteractEPawn->CollisionRadius * Coords.XAxis;
            break;
        case DACT_CloseSlide:
            MovePos += InteractEPawn->CollisionRadius * 2.0f * Coords.XAxis;
            break;
        }
    }
    InteractEPawn->m_orientationEnd = Coords.YAxis.Rotation();
    eventAdjustPawnPosition(InteractEPawn, MovePos);
}
