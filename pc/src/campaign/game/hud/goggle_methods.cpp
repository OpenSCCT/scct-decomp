// goggle_methods.cpp -- AEGoggle: the views through the cameras that the player has launched
#include "../../script/script_frame.h"
#include "../../level/camera_zones.h"
#include "../../object/object_enums.h"
#include "../objects/gameplay_object.h"
#include "goggle.h"

// AEGoggle::execSwitchCam: script native. Shows the view of another launched camera, the last used
// one or none.
void AEGoggle::execSwitchCam(FFrame &Stack, void *const Result)
{
    P_GET_BYTE(eAction);
    P_FINISH;

    eForceSwitch Action = (eForceSwitch)eAction;
    switch (Action) {
    case 1:
    case 2:
        if (LaunchedCameras.Num() > 1) {
            AEGameplayObject *Old = LaunchedCameras(currentCamera);
            Old->eventHudView(0);
            ClearCameraZone(Old);
            if (Action == 1) {
                if (currentCamera == 0)
                    currentCamera = LaunchedCameras.Num() - 1;
                else
                    currentCamera--;
            } else {
                if (currentCamera == LaunchedCameras.Num() - 1)
                    currentCamera = 0;
                else
                    currentCamera++;
            }
            MarkCameraZone(Old);
            RefreshCameraZones();
            LastUsedCamera = currentCamera;
            LaunchedCameras(currentCamera)->eventBeginEvent();
        }
        break;
    case 0:
        if (currentCamera == -1) {
            if (LaunchedCameras.Num()) {
                currentCamera = LastUsedCamera;
                AEGameplayObject *Camera = LaunchedCameras(currentCamera);
                MarkCameraZone(Camera);
                RefreshCameraZones();
                Camera->eventBeginEvent();
            }
        } else {
            AEGameplayObject *Camera = LaunchedCameras(currentCamera);
            ClearCameraZone(Camera);
            RefreshCameraZones();
            Camera->eventEndEvent();
            currentCamera = -1;
        }
        break;
    }
}

// AEGoggle::execIsInCamMode: script native. Whether the player looks through a camera.
void AEGoggle::execIsInCamMode(FFrame &Stack, void *const Result)
{
    P_FINISH;

    *(UBOOL *)Result = currentCamera != -1;
}

// AEGoggle::execHasAvailableCam: script native. Whether the player has launched a camera.
void AEGoggle::execHasAvailableCam(FFrame &Stack, void *const Result)
{
    P_FINISH;

    *(UBOOL *)Result = LaunchedCameras.Num() != 0;
}

// AEGoggle::execRemoveCam: script native. Forgets a camera that is gone and keeps the current one
// in view.
void AEGoggle::execRemoveCam(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AEGameplayObject, Cam);
    P_FINISH;

    AEGameplayObject *Current = 0;
    if (currentCamera != -1)
        Current = LaunchedCameras(currentCamera);
    for (INT i = 0; i < LaunchedCameras.Num(); i++) {
        if (LaunchedCameras(i) == Cam) {
            LaunchedCameras.Remove(i);
            if (Current && Current != Cam)
                currentCamera = LaunchedCameras.FindItemIndex(Current);
            if (currentCamera >= LaunchedCameras.Num())
                currentCamera = 0;
            if (LaunchedCameras.Num() == 0)
                currentCamera = -1;
            LastUsedCamera = currentCamera;
            if (LastUsedCamera == -1 && LaunchedCameras.Num())
                LastUsedCamera = 0;
            if (Cam)
                Cam->RemoveChangedActor(0);
            return;
        }
    }
}

// AEGoggle::execAddCam: script native. Adds a camera that the player has launched.
void AEGoggle::execAddCam(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AEGameplayObject, Cam);
    P_FINISH;

    if (Cam) {
        LastUsedCamera = LaunchedCameras.AddItem(Cam);
        Cam->AddChangedActor(AI_CHANGED_STICKY_CAMERA);
    }
}
