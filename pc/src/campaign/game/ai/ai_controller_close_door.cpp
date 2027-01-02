// ai_controller_close_door.cpp -- AEAIController shuts a door that it has gone through
#include "../objects/base_door.h"
#include "../interactions/interact_object.h"
#include "ai_controller_action_views.h"
#include "ai_manager.h"

// AEAIController::CloseDoorBehind (0x2a9a90) -- shuts the door and tells the manager where the character stands clear
// of it. The name is invented.
void AEAIControllerView::CloseDoorBehind(AEBaseDoor *Door)
{
    if (!Door)
        return;
    AEInteractObject *Interaction = Door->GetInteraction(EPawn);
    eDoorSide Side = Door->GetLocationSide(EPawn->Location);
    AIEvent.EventLocation = GDefaultVector;
    AIEvent.bValue = 0;
    if (Door->Physics != PHYS_Trailer && Side == Door->GetLocationSide(Door->MiddleFramePosition)) {
        FCoords Coords = GMath.UnitCoords * Door->ClosedRotation;
        FVector Way;
        if (Side == eSide_Front)
            Way = -Coords.YAxis;
        else
            Way = Coords.YAxis;
        Way.Z = 0.0f;
        AIEvent.EventLocation = Door->MiddleFramePosition
            + Way.SafeNormal() * EPawn->CollisionRadius * 2.0f;
        Door->Close((AEPawn *)Enemy);
    } else {
        Door->eventTrigger(0, Enemy, NAME_None);
        if (Door->Physics == PHYS_Trailer && Interaction)
            Interaction->eventCallEndEvent();
    }
    OpenDoorType = 0;
    DoorInteract = Interaction;
    bUseDoorOpener = 0;
    bShouldCloseDoor = 0;
    DoorToBeClosed = 0;
    AIEvent.EventType = AI_STEP_BACK;
    AIEvent.EventTarget = Door;
    AIManager->AIEventCallBack(this, AIEvent);
}
