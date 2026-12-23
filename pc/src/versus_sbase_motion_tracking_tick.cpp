// versus_sbase_motion_tracking_tick.cpp -- the frames around what the motion tracking vision locks
#define VERSUS_MATRIX_TRANSFORM_VECTOR_CALLED   // retail calls the copy out of line
#include "versus_sbase_motion_tracking_scene.h"

// The least an actor's frame reaches from its middle.
#define LEAST_EXTENT 30.0f

// The upper left and the lower right corner of an actor as seen along Coords. Names invented.
__forceinline FVector GetUpperCorner(AActor *Actor, const FCoords &Coords)
{
    return Actor->Location - Coords.YAxis * Max(Actor->CollisionRadius, LEAST_EXTENT)
        + Coords.ZAxis * Max(Actor->CollisionHeight, LEAST_EXTENT);
}

__forceinline FVector GetLowerCorner(AActor *Actor, const FCoords &Coords)
{
    return Actor->Location + Coords.YAxis * Max(Actor->CollisionRadius, LEAST_EXTENT)
        - Coords.ZAxis * Max(Actor->CollisionHeight, LEAST_EXTENT);
}

// ASMotionTrackingVision::Tick: finds on the screen the corners of each locked actor, keeps the
// frame between them within the sizes the class sets and gives it to the viewport to draw.
UBOOL ASMotionTrackingVision::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (!AActor::Tick(DeltaTime, TickType))
        return 0;

    if (!PlayerOwner)
        return 1;
    AActor *Viewer = PlayerOwner->Pawn
        ? PlayerOwner->Pawn : ((ASPlayerController *)PlayerOwner)->SpecTarget;
    if (!Viewer || !PlayerOwner->Player)
        return 1;

    FCoords Coords = GMath.UnitCoords / Viewer->Rotation;
    UViewport *Viewport = Cast<UViewport>(PlayerOwner->Player);
    if (!Viewport)
        return 1;
    APlayerController *Actor = Viewport->Actor;
    if (!Actor)
        return 1;

    AActor *ViewActor = 0;
    FVector CameraLocation;
    CameraLocation = Actor->Location;
    FRotator CameraRotation = Actor->Rotation;
    for (INT i = 0; i < LockedObjects.Num(); i++) {
        FLockedObject &Locked = LockedObjects(i);
        if (!Locked.Actor)
            continue;
        ViewActor = 0;
        Actor->PlayerCalcView(ViewActor, CameraLocation, CameraRotation, 1);
        FActorSceneNode SceneNode(Viewport, &Viewport->RenderTarget, Actor, ViewActor,
                                  Actor->FovAngle);
        FCanvasUtil CanvasUtil(&Viewport->RenderTarget, Viewport->RenderInterface);

        AActor *Target = Locked.Actor;
        Locked.ScreenPosition1 = CanvasUtil.CanvasToScreen.TransformFVector(
            SceneNode.Project(GetUpperCorner(Target, Coords)));
        Target = Locked.Actor;
        Locked.ScreenPosition2 = CanvasUtil.CanvasToScreen.TransformFVector(
            SceneNode.Project(GetLowerCorner(Target, Coords)));

        FLOAT Width = Locked.ScreenPosition2.X - Locked.ScreenPosition1.X;
        FLOAT Height = Locked.ScreenPosition2.Y - Locked.ScreenPosition1.Y;
        if (Width > MaxWidth * Viewport->Canvas->ClipX) {
            Locked.ScreenPosition1.X = Locked.ScreenPosition1.X + Width * 0.5
                - MaxWidth * Viewport->Canvas->ClipX * 0.5;
            Locked.ScreenPosition2.X = Locked.ScreenPosition2.X - Width * 0.5
                + MaxWidth * Viewport->Canvas->ClipX * 0.5;
        } else if (Width < MinWidth * Viewport->Canvas->ClipX) {
            Locked.ScreenPosition1.X = Locked.ScreenPosition1.X + Width * 0.5
                - MinWidth * Viewport->Canvas->ClipX * 0.5;
            Locked.ScreenPosition2.X = Locked.ScreenPosition2.X - Width * 0.5
                + MinWidth * Viewport->Canvas->ClipX * 0.5;
        }
        if (Height > MaxHeight * Viewport->Canvas->ClipY) {
            Locked.ScreenPosition1.Y = Locked.ScreenPosition1.Y + Height * 0.5
                - MaxHeight * Viewport->Canvas->ClipY * 0.5;
            Locked.ScreenPosition2.Y = Locked.ScreenPosition2.Y - Height * 0.5
                + MaxHeight * Viewport->Canvas->ClipY * 0.5;
        } else if (Height < MinHeight * Viewport->Canvas->ClipY) {
            Locked.ScreenPosition1.Y = Locked.ScreenPosition1.Y + Height * 0.5
                - MinHeight * Viewport->Canvas->ClipY * 0.5;
            Locked.ScreenPosition2.Y = Locked.ScreenPosition2.Y - Height * 0.5
                + MinHeight * Viewport->Canvas->ClipY * 0.5;
        }

        if (Locked.ScreenPosition1.Z < 1.0 && Locked.StartTime + FocusTime < Level->TimeSeconds
            && (!Locked.bRemove || Level->TimeSeconds < Locked.EndTime))
            Viewport->MotionRectangles.AddRectangle(
                Locked.ScreenPosition1.X, Locked.ScreenPosition2.X, Locked.ScreenPosition1.Y,
                Locked.ScreenPosition2.Y);
    }
    return 1;
}
