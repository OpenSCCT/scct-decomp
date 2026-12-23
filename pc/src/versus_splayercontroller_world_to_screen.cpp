// versus_splayercontroller_world_to_screen.cpp -- where a player sees a point of the level
#define VERSUS_ROTATOR_VECTOR_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_ADD_TO_CALLED   // retail calls the copy out of line
#include "versus_splayercontroller_control_layout.h"

// Finds where on the screen of the player a point of the level is drawn. Named after the native
// of Engine.Interaction that does the same.
FVector ASPlayerController::WorldToScreen(FVector Point, FVector CameraLocation,
                                          FRotator CameraRotation)
{
    UInteraction *Console = Player->Console;
    UViewport *Viewport = Console->ViewportOwner;
    if (!Viewport)
        Viewport = Console->Master->Client->Viewports(0);
    APlayerController *Actor = Viewport->Actor;
    AActor *ViewActor = 0;
    Actor->PlayerCalcView(ViewActor, CameraLocation, CameraRotation, 1);
    FActorSceneNode SceneNode(Viewport, &Viewport->RenderTarget, Actor, ViewActor,
                              Actor->FovAngle);
    FCanvasUtil CanvasUtil(&Viewport->RenderTarget, Viewport->RenderInterface);
    return CanvasUtil.CanvasToScreen.TransformFVector(SceneNode.Project(Point));
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_WorldToScreen(ASPlayerController **Players, FVector *Points, FRotator *Turns)
{
    Points[0] = Players[0]->WorldToScreen(Points[1], Points[2], Turns[0]);
    Points[3] = Players[1]->WorldToScreen(Points[4], Points[5], Turns[1]);
    Escape(Points);
}
