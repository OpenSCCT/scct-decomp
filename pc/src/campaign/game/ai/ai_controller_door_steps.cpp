// ai_controller_door_steps.cpp -- how AEAIController opens a door and closes the one in its way
#include "../../core/compiled_out_check.h"
#include "../../mesh/skeletal_mesh.h"
#include "../interactions/interact_object.h"
#include "../objects/base_door.h"
#include "ai_controller_action_views.h"
#include "ai_manager.h"
#include "pattern.h"
#include "transition_controller.h"

// AEAIController::GoToDoorOpener (0x2ace30) -- sends the character to the opener of a door and uses it on arrival.
UBOOL AEAIControllerView::GoToDoorOpener(FVector &Destination)
{
    Destination = vDoorOpener;
    FVector Place(vDoorOpener.X, vDoorOpener.Y, EPawn->Location.Z);
    FVector Way = Place - EPawn->Location;
    bIsPathToDoor = 1;
    if (EPawn->ReachedDestination(Way, 0, 0) && WillPassPlace(Place, Way, EPawn)) {
        EPawn->m_locationEnd.Z = EPawn->Location.Z;
        bUseDoorOpener = 0;
        AEInteractObject *Interaction = baseDoor->GetInteraction(EPawn);
        if (Interaction) {
            if (Interaction->IsLocked()) {
                Wait(GetDefaultFocus(0), 1, NAME_None, 1, GDefaultVector, 0, 0);
                return 1;
            }
            m_pTransitionController->ClearTransitions(EPawn);
            USkeletalMeshInstance *Instance = Cast<USkeletalMeshInstance>(EPawn->Mesh->MeshGetInstance(EPawn));
            Instance->AnimBlendToAlpha(15, 0.0f, 0.2f, 1);
            if (OpenDoorType != 3)
                Interaction->InitInteract(this, baseDoor->Interaction != 0);
            else
                Interaction->InitInteract(this, 3);
            GetOutState(1, PS_Door);
        }
        return 1;
    }
    return 0;
}

// AEAIController::CloseDoorInWay (0x2b2cf0) -- closes the door that keeps the character from going on.
void AEAIControllerView::CloseDoorInWay()
{
    AActor *Object = LastAvoidObject;
    if (Object->bIsDoor && (((AEBaseDoor *)Object)->eStatus == DST_Opening || ((AEBaseDoor *)Object)->eStatus == DST_Closing))
        return;
    if (LockedTriangle[0] != -1 && LockedTriangle[1] != -1 && baseDoor) {
        if (LockedTriangle[0] == CurrentNavIndex || LockedTriangle[1] == CurrentNavIndex) {
            ObstacleTimer = 0.0f;
            LastAvoidObject = 0;
            return;
        }
        if (baseDoor == Object && baseDoor->eStatus == DST_Opened) {
            if (!IsInDoorway(EPawn, baseDoor)) {
                baseDoor->Close(EPawn);
                UnlockDoor(0);
                ObstacleTimer = 1.0f;
                return;
            }
            if (ObstacleTimer > 0.0f) {
                AIEvent.EventTarget = EPawn;
                AIEvent.EventType = 0xb4;
                AIManager->AIEventCallBack(this, AIEvent);
            }
            ObstacleTimer = 1.0f;
        }
        return;
    }
    if (!IsInDoorway(EPawn, (AEBaseDoor *)Object)) {
        TArray<AEPawn *> Members;
        AIManager->GetGroupMembers(EPawn, Members, 0, 0);
        UBOOL bFree = 1;
        for (INT i = 0; i < Members.Num(); i++) {
            if (IsInDoorway(Members(i), (AEBaseDoor *)Object)) {
                bFree = 0;
                break;
            }
        }
        if (bFree) {
            ((AEBaseDoor *)Object)->Close(EPawn);
            UnlockDoor(0);
        }
    }
    ObstacleTimer = 1.0f;
}
