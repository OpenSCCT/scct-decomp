// versus_player_cam_debug_view.cpp -- ASPlayerCam::GetDebugView
#define VERSUS_ROTATOR_VECTOR_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_player_cam_layout.h"

enum { DCM_Normal = 0, DCM_Fixed = 1 };     // SPlayerCam's DCMNormal and DCMFixed

// ASPlayerCam::GetDebugView: the view of the fixed debug camera, or of a controller that has no
// pawn view. The fixed camera turns from where it stood to the pawn. Name invented.
void ASPlayerCam::GetDebugView(UBOOL bUnused, FVector &OutLocation, FRotator &OutRotation,
                               UBOOL bUpdate)
{
    ASBasePawn *Target = m_EPC->SpecTarget;
    if (m_EPC->SBPawn)
        Target = m_EPC->SBPawn;
    if (DebugCamMode == DCM_Fixed && Target) {
        FVector Direction = Target->Location - vDebugCamPos;
        FRotator Rotation(0, 0, 0);
        if (!Direction.IsZero())
            Rotation = Direction.SafeNormalInPlace().Rotation();
        vDebugCamPos = vFixedPos;
        rDebugCamRot = FRotator(Rotation.Pitch, Rotation.Yaw, 0);
    }
    if (DebugCamMode == DCM_Fixed && m_EPC->SPawnType != 1)
        return;
    if (bUpdate && Target && Target->Mesh && Target->MeshInstance && !Level->Pauser) {
        m_sam = Target;
        UpdateCamera();
        m_rotatedSam = 0;
    }
    if (Target) {
        if (DebugCamMode != DCM_Fixed)
            vFixedPos = m_EPC->Location;
        OutLocation = m_EPC->Location;
        OutRotation = m_EPC->Rotation;
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_GetDebugView(ASPlayerCam *Camera, FVector *Location, FRotator *Rotation, UBOOL *Flags)
{
    Camera->GetDebugView(Flags[0], Location[0], Rotation[0], Flags[1]);
    Camera->GetDebugView(Flags[2], Location[1], Rotation[1], Flags[3]);
}
