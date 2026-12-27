// motion_tracking_scene.h -- the viewport, scene and canvas types with which the
// motion tracking vision projects what it has locked
#ifndef VERSUS_GAME_HUD_MOTION_TRACKING_SCENE_H
#define VERSUS_GAME_HUD_MOTION_TRACKING_SCENE_H

#include "../mission/mission_types.h"
#include "motion_rectangle.h"

#include "../../render/render_targets.h"

class FRenderInterface;
class UModel;

// The rectangles of a viewport. The names are invented.
class FMotionRectangles : public TArray<FMotionRectangle> {
public:
    void AddRectangle(FLOAT X1, FLOAT X2, FLOAT Y1, FLOAT Y2);
};

#include "../../canvas/canvas.h"
#include "../../canvas/canvas_util.h"
#include "../../engine/player.h"

class UViewport : public UPlayer {
public:
    UCanvas          *Canvas;
    BYTE              unk_6c[0x80 - 0x6c];
    FMotionRectangles MotionRectangles;     // name invented
    BYTE              unk_8c[0xe4 - 0x8c];
    FViewportRenderTarget RenderTarget;
    BYTE              unk_f4[0x140 - 0xf4];
    FRenderInterface *RenderInterface;
    BYTE              unk_144[0x14c - 0x144];
    UBOOL             Precaching;
};

class FSceneNode {
public:
    UViewport     *Viewport;
    FRenderTarget *RenderTarget;
    FSceneNode    *Parent;
    INT            Recursion;
    FMatrix        WorldToCamera;
    FMatrix        CameraToWorld;
    FMatrix        CameraToScreen;
    FMatrix        ScreenToCamera;
    FMatrix        WorldToScreen;
    FMatrix        ScreenToWorld;
    FVector        ViewOrigin;
    FVector        CameraX;
    FVector        CameraY;
    FLOAT          Determinant;
    ULevel        *Level;
    UModel        *Model;
    AActor        *ViewActor;
    INT            ViewZone;
    INT            InvisibleZone;
    INT            Flags;
    BYTE           unk_1d4[0x4];
    FRotator       ViewRotation;
    FLOAT          FovAngle;

    FSceneNode(UViewport *InViewport, FRenderTarget *InRenderTarget);
    virtual ~FSceneNode() {}

    FPlane Project(const FVector &Point);
};

class FActorSceneNode : public FSceneNode {
public:
    FActorSceneNode(UViewport *InViewport, FRenderTarget *InRenderTarget, AActor *InViewActor,
                    AActor *InCameraActor, FLOAT InFovAngle);
};

template<> UViewport *Cast<UViewport>(UObject *Object);
template<> FLOAT Max<FLOAT>(const FLOAT A, const FLOAT B);

#endif // VERSUS_SBASE_MOTION_TRACKING_SCENE_H
