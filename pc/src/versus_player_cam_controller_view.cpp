// versus_player_cam_controller_view.cpp -- ASPlayerCam::GetControllerView
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_player_cam_level.h"

class UMesh {
public:
    UMeshInstance *MeshGetInstance(const AActor *Owner);
};

class UMeshInstance {
public:
    INT MatchRefBone(FName Name);
    FCoords GetBoneCoords(DWORD Bone, DWORD bUnknown);
};

// ASPlayerCam::GetControllerView: the view from the controller's pawn: from the bone that the
// camera is attached to, or from its eyes. Name invented.
void ASPlayerCam::GetControllerView(FVector &OutLocation, FRotator &OutRotation)
{
    if (m_EPC && m_EPC->Pawn) {
        if (m_bAttachToBone) {
            m_EPC->Pawn->Mesh->MeshGetInstance(m_EPC->Pawn);
            INT Bone = m_EPC->Pawn->MeshInstance->MatchRefBone(m_parentBone);
            FCoords BoneCoords =
                m_EPC->Pawn->MeshInstance->GetBoneCoords(Bone < 0 ? 0 : Bone, 0);
            FCoords ViewCoords;
            ViewCoords.XAxis = -BoneCoords.YAxis;
            ViewCoords.YAxis = -BoneCoords.ZAxis;
            ViewCoords.ZAxis = BoneCoords.XAxis;
            OutRotation = ViewCoords.OrthoRotation();
            FVector Position = BoneCoords.Origin;
            OutLocation = Position;
            if (m_EPC->SPawnType == 0)
                OutLocation += FVector(0, 0, 15);
            else
                m_EPC->Rotation = OutRotation;
            FCoords Coords = GMath.UnitCoords / OutRotation;
            Coords = GMath.UnitCoords * Coords;
            Coords.Origin = GMath_Zero;
            OutLocation += m_vRelativeLocation.TransformPointBy(Coords);
        } else {
            OutRotation = m_EPC->Rotation;
            OutRotation.Roll = 0;
            OutLocation += FVector(0, 0, m_EPC->Pawn->EyeHeight) + m_EPC->Pawn->WalkBob;
            UpdateView(OutRotation);
        }
        OutLocation += m_EPC->ShakeOffset;
        if (m_SmoothDisplacement && m_Smoothvalue > 0.0f)
            OutRotation.Yaw = SmoothAngle(m_PrevRotation.Yaw, OutRotation.Yaw, m_Smoothvalue,
                                          Level->m_dT);
        m_PrevRotation = OutRotation;
        if (DebugCamMode != 1)
            vFixedPos = OutLocation;
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_GetControllerView(ASPlayerCam *Camera, FVector *Location, FRotator *Rotation)
{
    Camera->GetControllerView(Location[0], Rotation[0]);
    Camera->GetControllerView(Location[1], Rotation[1]);
}
