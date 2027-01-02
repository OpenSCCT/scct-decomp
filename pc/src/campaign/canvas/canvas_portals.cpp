// canvas_portals.cpp -- the natives of UCanvas that draw the level or one actor on the screen
#include "ucanvas.h"
#include "../actor/controllers.h"
#include "../render/canvas_batches.h"
#include "../render/render_interface.h"
#include "../render/scene_node.h"
#include "../script/script_params.h"

// VIEW: part of FSceneNode, to be joined with render/scene_node.h. The name of the slot is from Versus.
class FDrawnSceneNode : public FCameraSceneNode {
public:
    virtual void Render(FRenderInterface *RI, UBOOL Option1, UBOOL Option2);    // slot 5, 0x1c3ce0
};

// VIEW: one actor as the camera of a player sees it, to be joined with render/scene_node.h. The name is that of Versus.
class FActorSceneNode : public FDrawnSceneNode {
public:
    FActorSceneNode(UViewport *InViewport, AActor *InActor, AActor *InViewActor, FVector InOrigin,
                    FRotator InRotation, FLOAT InFov);                          // 0x1c3090
    virtual ~FActorSceneNode();

    AActor *Actor;                  // 0x24c
};

// VIEW: part of ActorInputSelector, to be joined with engine/viewport.h. The name is invented.
class FPlayerControllers : public ActorInputSelector {
public:
    APlayerController *GetControllerAt(BYTE Index);     // 0x145b00
};

// UCanvas::execDrawPortal
//
// Draws the level as a camera sees it into a rectangle of the screen (native 480, its name from the script).
void UCanvas::execDrawPortal(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(X);
    P_GET_INT(Y);
    P_GET_INT(Width);
    P_GET_INT(Height);
    P_GET_OBJECT(AActor, CamActor);
    P_GET_VECTOR(CamLocation);
    P_GET_ROTATOR(CamRotation);
    P_GET_INT_OPTX(FOV, 90);
    P_GET_UBOOL_OPTX(ClearZ, 1);
    P_FINISH;

    Viewport->RI->PushState();
    FLOAT SavedFov = Viewport->Actor->FovAngle;
    FCanvasUtil Canvas(Viewport, Viewport->RI);
    Canvas.DrawTile(X, Y, X + Width, Y + Height, 0.f, 0.f, 0.f, 0.f, 1.f, 0, FColor(0, 0, 0, 255), 0);
    Canvas.Flush(0);
    Viewport->RI->SetViewport(X, Y, Width, Height);
    FCameraSceneNode SceneNode(Viewport, CamActor, CamLocation, CamRotation, FOV);
    Viewport->Actor->FovAngle = FOV;
    ((FDrawnSceneNode &)SceneNode).FDrawnSceneNode::Render(Viewport->RI, 1, Viewport->Actor->bRemote);
    Viewport->Actor->FovAngle = SavedFov;
    Viewport->RI->PopState();
}

// UCanvas::execDrawActor
//
// Draws one actor in front of what is there, as lines when Wireframe is set (native 467, its name from the script).
void UCanvas::execDrawActor(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT(AActor, A);
    P_GET_UBOOL(Wireframe);
    P_GET_UBOOL_OPTX(ClearZ, 0);
    P_GET_FLOAT_OPTX(DisplayFOV, Viewport->Actor->FovAngle);
    P_FINISH;

    AActor *ViewActor = Viewport->Actor;
    FVector CameraLocation = Viewport->Actor->Location;
    FRotator CameraRotation = Viewport->Actor->Rotation;
    Viewport->Actor->eventPlayerCalcView(ViewActor, CameraLocation, CameraRotation);

    INT SavedRendMap = Viewport->Actor->RendMap;
    if (Wireframe) {
        for (INT i = 0; i < Viewport->InputSelector->GetPlayerCount(); i++)
            if (((FPlayerControllers *)Viewport->InputSelector)->GetControllerAt(i))
                ((FPlayerControllers *)Viewport->InputSelector)->GetControllerAt(i)->RendMap = 1;
    }
    if (ClearZ)
        Viewport->RI->Clear(0, FColor(0, 0, 0, 255), 1, 1.f, 0, 0);
    FActorSceneNode(Viewport, A, ViewActor, CameraLocation, CameraRotation, DisplayFOV)
        .Render(Viewport->RI, 1, Viewport->Actor->bRemote);
    for (INT i = 0; i < Viewport->InputSelector->GetPlayerCount(); i++)
        if (((FPlayerControllers *)Viewport->InputSelector)->GetControllerAt(i))
            ((FPlayerControllers *)Viewport->InputSelector)->GetControllerAt(i)->RendMap = SavedRendMap;
}
