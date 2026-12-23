// interaction_world_to_screen.cpp -- finding where a point of the level is on the screen
#define VERSUS_MATRIX_TRANSFORM_VECTOR_CALLED   // retail calls the copy out of line
#include "interaction_scene.h"

inline FVector TransformPoint(const FMatrix &Matrix, const FVector &V)
{
    return Matrix.TransformFPlane(FPlane(V.X, V.Y, V.Z, 1.0f));
}

// UInteraction::execWorldToScreen: the camera is the viewport's own unless the script gives one.
void UInteraction::execWorldToScreen(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(Location);
    UViewport *Viewport = ViewportOwner ? (UViewport *)ViewportOwner : Master->Client->Viewports(0);
    APlayerController *Viewer = Viewport->Actor;
    FVector CameraLocation = Viewer->Location;
    Stack.Step(Stack.Object, &CameraLocation);
    FRotator CameraRotation = Viewer->Rotation;
    Stack.Step(Stack.Object, &CameraRotation);
    P_FINISH;

    AActor *ViewActor = 0;
    Viewer->PlayerCalcView(ViewActor, CameraLocation, CameraRotation, 1);
    FActorSceneNode SceneNode(Viewport, &Viewport->RenderTarget, Viewer, ViewActor,
                              Viewer->FovAngle);
    FCanvasUtil CanvasUtil(&Viewport->RenderTarget, Viewport->RenderInterface);
    *(FVector *)Result = TransformPoint(CanvasUtil.CanvasToScreen, SceneNode.Project(Location));
}
