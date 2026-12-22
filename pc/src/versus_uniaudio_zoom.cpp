// versus_uniaudio_zoom.cpp -- how far sounds reach while the player's view is zoomed in
#include "versus_uniaudio_scene.h"

extern "C" double sqrt(double X);
#pragma intrinsic(sqrt)

inline void *operator new(unsigned int Size) { return GMalloc->Malloc(Size, L"new"); }

template<class T> inline T Min(const T A, const T B)
{
    return A <= B ? A : B;
}

// UUNIAudioSubsystem::GetZoomFactor
FLOAT UUNIAudioSubsystem::GetZoomFactor(FSceneNode *SceneNode, const FVector &Location)
{
    FPlane Screen = SceneNode->Project(Location);
    FVectorValue View = SceneNode->ScreenToCamera.TransformFPlane(FPlane(Screen, 1.f));
    FLOAT Factor = Min<FLOAT>(Screen.W > 0.f
        ? sqrt(View.X * View.X + View.Y * View.Y) * (112.5 / Viewport->Actor->FovAngle) : 1.0, 1.f);
    return (3.f - Factor * 3.9f) * Zoom + 1.f;
}

// UUNIAudioSubsystem::UpdateRadius
void UUNIAudioSubsystem::UpdateRadius(FSceneNode *SceneNode)
{
    UBOOL bOwnNode = 0;
    if (!SceneNode) {
        if (!Viewport || !Viewport->Actor)
            return;
        AActor *ViewActor = Viewport->Actor;
        FVectorValue ViewLocation = ViewActor->Location;
        FRotator ViewRotation = ViewActor->Rotation;
        bOwnNode = 1;
        Viewport->Actor->GetPlayerView(ViewActor, ViewLocation, ViewRotation, 1);
        SceneNode = new FPlayerSceneNode(Viewport, &Viewport->RenderTarget, ViewActor, ViewActor,
                                         Viewport->Actor->FovAngle);
    }
    for (INT i = 0; i < Device.Sources.Num(); i++) {
        FSoundSource &Source = Device.Sources(i);
        if (Source.SlotId && !(Source.Flags & SOURCE_Unpositioned)) {
            Source.Radius = Device.Sources(i).BaseRadius
                * GetZoomFactor(SceneNode, Device.Sources(i).Location);
            if (UseEAX)
                Device.SetDistances(&Device.Sources(i), Device.Sources(i).Radius, MAX_DISTANCE,
                                    DS3D_DEFERRED);
        }
    }
    if (bOwnNode && SceneNode)
        delete SceneNode;
}
