// computer_object_control_cameras.cpp -- UComputerObjectControl: a computer that shows what the cameras see
#include "../../core/feedback_context.h"
#include "../../actor/controllers.h"
#include "../../actor/pawns.h"
#include "../../mesh/skeletal_mesh.h"
#include "../player/echelon_player_controller.h"
#include "base_cam.h"
#include "computer_object_control.h"

// Functions that keep the zone of a camera alive while a player looks through it. Their names are invented.
void MarkCameraZone(AActor *Actor);
void ClearCameraZone(AActor *Actor);
void RefreshCameraZones();

// VIEW: part of AEPlayerController, to be joined with echelon_player_controller.h. The same function as
// eventActorGotoState there (0x2d62c0), where retail calls its copy outside the class.
class AEPlayerControllerStateEvent : public AEPlayerController {
public:
    void ActorGotoStateOutside(AActor *A, FName newStateName, FName newLabelName, FName newJumpLabelName);
};

// VIEW: part of USkeletalMesh, to be joined with mesh/skeletal_mesh.h. Moves an actor to the bone it is attached to
// (0xf1c90). The name is invented.
class USkeletalMeshAttachment : public USkeletalMesh {
public:
    void MoveAttachment(AActor *Owner, AActor *Attachment);
};

// UComputerObjectControl::Access: overrides the virtual function in slot 25. Puts the player's view into the next
// camera.
UBOOL UComputerObjectControl::Access(AEPlayerController *epc)
{
    m_bAccessed = 1;
    if (Cameras.Num() == 0)
        return 0;
    if (CameraIdx == 0 && Cameras.Num() == 1)
        return 0;
    if (CameraIdx == -1) {
        epc->backupRotation = epc->Rotation;
        epc->backupZoneNum = epc->Region.ZoneNumber;
    } else if (epc->Base) {
        ClearCameraZone(epc->Base);
        epc->PopCamera(epc->Base);
    }
    CameraIdx++;
    if (CameraIdx >= Cameras.Num())
        CameraIdx = 0;
    AEBaseCam *Camera = Cameras(CameraIdx);
    MarkCameraZone(Camera);
    RefreshCameraZones();
    Camera->AttachToBone(epc, Camera->HeadBone);
    epc->SetRelativeLocation(Camera->VisionOffset);
    epc->SetRelativeRotation(FRotator(0, 0, 0));
    FCoords Coords;
    Camera->GetBoneCoords(Camera->HeadBone, Coords, 1);
    ((USkeletalMeshAttachment *)Camera->Mesh)->MoveAttachment(Camera, epc);
    epc->bHidden = 0;
    static FName s_Fixed(L"s_Fixed", FNAME_Intrinsic);
    ((AEPlayerControllerStateEvent *)epc)->ActorGotoStateOutside((AActor *)epc->m_camera, s_Fixed, NAME_None, NAME_None);
    epc->SetCameraMode(Camera, 5);
    return 1;
}

// UComputerObjectControl::Exit: overrides the virtual function in slot 26. Gives the player his own view back.
UBOOL UComputerObjectControl::Exit(AEPlayerController *epc)
{
    UComputerAccessComponent::Exit(epc);
    if (epc->Base || epc->backupZoneNum != -1) {
        if (epc->Base) {
            ClearCameraZone(epc->Base);
            RefreshCameraZones();
        }
        epc->SetRotation(epc->backupRotation);
        static FName s_Following(L"s_Following", FNAME_Intrinsic);
        epc->eventActorGotoState((AActor *)epc->m_camera, s_Following, NAME_None, NAME_None);
        epc->PopCamera(epc->Base);
        CameraIdx = -1;
        epc->Region.ZoneNumber = epc->backupZoneNum;
        epc->backupZoneNum = -1;
        epc->SetBase(0, FVector(0, 0, 1), 1);
        epc->bHidden = 1;
    }
    return 1;
}

// UComputerObjectControl::CheckForErrors: overrides the virtual function in slot 27. Reports cameras that are missing.
void UComputerObjectControl::CheckForErrors(AActor *owner, INT i)
{
    for (INT j = 0; j < Cameras.Num(); j++) {
        if (!Cameras(j))
            GWarn->AddMapWarning(1, owner,
                *FString::Printf(L"NULL reference in ComputerObjectControl(%i)::Cameras at index %i", i, j));
    }
}
