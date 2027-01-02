// interaction_projection.cpp -- how an interaction finds the place of a point of the level on the screen, and back
#include "interaction_views.h"
#include "../render/canvas_batches.h"
#include "../render/scene_node.h"

// VIEW: part of FSceneNode, to be joined with render/scene_node.h. The name is taken over from Versus.
class FProjectingSceneNode : public FCameraSceneNode {
public:
    FPlane Project(FVector Point);                      // 0x1bd4d0: the place of a point of the level on the screen
};

// UInteraction::execWorldToScreen: native function WorldToScreen(vector Location, optional vector CameraLocation,
// optional rotator CameraRotation)
void CInteractionNatives::execWorldToScreen(FFrame &Stack, void *const Result)
{
    P_GET_STRUCT(FVector, Location);
    UViewport *Viewport = (UViewport *)ViewportOwner;
    if (!Viewport)
        Viewport = IMaster->Client->Viewports(0);
    APlayerController *Player = Viewport->Actor;
    P_GET_STRUCT_OPTX(FVector, CameraLocation, Player->Location);
    P_GET_STRUCT_OPTX(FRotator, CameraRotation, Player->Rotation);
    P_FINISH;

    AActor *ViewActor = 0;
    Player->eventPlayerCalcView(ViewActor, CameraLocation, CameraRotation);
    FCameraSceneNode SceneNode(Viewport, ViewActor, CameraLocation, CameraRotation, Player->FovAngle);
    FCanvasUtil Canvas(Viewport, Viewport->RI);
    *(FVector *)Result = Canvas.ClipToCanvas.TransformFPlane(
        FPlane((const FVector &)((FProjectingSceneNode &)SceneNode).Project(Location), 1.0f));
}

// UInteraction::execScreenToWorld: native function ScreenToWorld(vector Location, optional vector CameraLocation,
// optional rotator CameraRotation); gives the direction of the sight line through a point of the screen
void CInteractionNatives::execScreenToWorld(FFrame &Stack, void *const Result)
{
    P_GET_STRUCT(FVector, Location);
    UViewport *Viewport = (UViewport *)ViewportOwner;
    if (!Viewport)
        Viewport = IMaster->Client->Viewports(0);
    APlayerController *Player = Viewport->Actor;
    P_GET_STRUCT_OPTX(FVector, CameraLocation, Player->Location);
    P_GET_STRUCT_OPTX(FRotator, CameraRotation, Player->Rotation);
    P_FINISH;

    AActor *ViewActor = 0;
    Player->eventPlayerCalcView(ViewActor, CameraLocation, CameraRotation);
    FCameraSceneNode SceneNode(Viewport, ViewActor, CameraLocation, CameraRotation, Player->FovAngle);
    FCanvasUtil Canvas(Viewport, Viewport->RI);
    FPlane Clip((const FVector &)Canvas.CanvasToClip.TransformFPlane(FPlane(Location, 1.0f)), 2.0f);
    FVector Direction = SceneNode.Deproject(Clip);
    Direction = Direction - CameraLocation;
    Direction.SafeNormal();
    *(FVector *)Result = Direction;
}

// UInteraction::ScreenToWorld
AActor *CInteractionNatives::ScreenToWorld(const FVector &Screen, FVector &World, FVector &Camera)
{
    UViewport *Viewport = GetViewport();
    APlayerController *Player = Viewport->Actor;
    FVector CameraLocation = Player->Location;
    FRotator CameraRotation = Player->Rotation;
    AActor *ViewActor = 0;
    Player->eventPlayerCalcView(ViewActor, CameraLocation, CameraRotation);
    FCameraSceneNode SceneNode(Viewport, ViewActor, CameraLocation, CameraRotation, Player->FovAngle);
    FCanvasUtil Canvas(Viewport, Viewport->RI);
    FPlane Clip((const FVector &)Canvas.CanvasToClip.TransformFPlane(
        FPlane(Screen.X, Screen.Y, Screen.Z, 1.0f)), 2.0f);
    World = SceneNode.Deproject(Clip);
    Camera = CameraLocation;
    return ViewActor;
}
