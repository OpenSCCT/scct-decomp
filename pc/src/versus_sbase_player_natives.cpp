// versus_sbase_player_natives.cpp -- short members of the player's camera view, camera network and
// interaction objects
#include "versus_sbase_actor_layout.h"

// ASPlayerController::GetViewpoint: the view of the debug camera while it is on
void ASPlayerController::GetViewpoint(FVector &OutLocation, FRotator &OutRotation)
{
    if (m_camera->DebugCamMode == 1) {
        OutLocation = m_camera->vDebugCamPos;
        OutRotation = m_camera->rDebugCamRot;
    } else {
        OutLocation = vCamLocation;
        OutRotation = rCamRotation;
    }
}

// ASCamNetwork::execAuthorizeEnergy: takes the energy for a shot when there is enough of it
void ASCamNetwork::execAuthorizeEnergy(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Needed);
    P_FINISH;
    if (EnergyLevel < Needed) {
        *(UBOOL *)Result = 0;
    } else {
        EnergyLevel -= Needed;
        *(UBOOL *)Result = 1;
    }
}

// ASInteractObject::execPostInteract
void ASInteractObject::execPostInteract(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(ASPlayerController, TheController);
    P_GET_INT(SubInteraction);
    P_FINISH;
    bInUse = 0;
}
