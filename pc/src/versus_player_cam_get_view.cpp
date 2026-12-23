// versus_player_cam_get_view.cpp -- ASPlayerCam::GetView
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_sbase_actor_layout.h"

// ASPlayerCam::GetView: where the camera is and where it looks. The introduction cinematic moves
// the camera itself. Name invented.
__declspec(noinline) void ASPlayerCam::GetView(FVector &OutLocation, FRotator &OutRotation)
{
    if (DebugCamMode == 1 && m_EPC->SPawnType == 1)
        GetDebugView(0, OutLocation, OutRotation, 0);
    else if (StateFrame->StateNode->GetFName() != NAME_s_IntroCinematic)
        GetControllerView(OutLocation, OutRotation);
}

// Scaffolding for the link, not part of the unit.
void Driver_GetView(ASPlayerCam *Camera, FVector *Location, FRotator *Rotation)
{
    Camera->GetView(Location[0], Rotation[0]);
    Camera->GetView(Location[1], Rotation[1]);
}
