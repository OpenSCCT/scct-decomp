// player_camera_entries.cpp -- AEPlayerController::AddCamera
// The name comes from the C++ block of the class in the scripts.

#include "echelon_player_controller.h"

// AEPlayerController::AddCamera (0x2cf5c0) -- the camera entry of an owner, made if there is none. The entries
// are in the order of their priority.
FstCameraInfo *AEPlayerController::AddCamera(AActor *Owner)
{
    for (INT i = 0; i < CamControllers.Num(); i++) {
        FstCameraInfo &Info = CamControllers(i);
        if (Info.Owner == Owner)
            return &Info;
    }

    INT iPriority;
    if (Owner == this)
        iPriority = 0;
    else
        iPriority = Owner->bIsGamePlayObject ? 1 : 2;

    INT Index = 0;
    for (; Index < CamControllers.Num(); Index++) {
        if (CamControllers(Index).iPriority > iPriority)
            break;
    }
    INT OldNum = CamControllers.Add();
    appMemmove(&CamControllers(Index + 1), &CamControllers(Index), (OldNum - Index) * sizeof(FstCameraInfo));
    appMemzero(&CamControllers(Index), sizeof(FstCameraInfo));
    FstCameraInfo &Info = CamControllers(Index);
    Info.Owner = Owner;
    Info.iPriority = iPriority;
    Info.FOV = DesiredFOV;
    Info.RendMap = 5;
    return &Info;
}
