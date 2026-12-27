// interaction_scene.h -- what a script interaction uses to find a point of the level on
// the screen
//
// The scene and the viewport are laid out as in game/hud/hud_drawing_scene.h. That header's
// canvas utility has an inline destructor; the code here calls it.
#ifndef VERSUS_ENGINE_INTERACTION_SCENE_H
#define VERSUS_ENGINE_INTERACTION_SCENE_H

#include "../game/hud/hud_drawing_layout.h"
#include "interactions.h"
#include "../render/render_streams.h"
#include "../materials/base_texture.h"
#include "../canvas/canvas_util.h"
#include "player.h"

class FRenderInterface;

#include "../render/render_targets.h"

class UViewport : public UPlayer {
public:
    BYTE              unk_68[0xe4 - 0x68];
    FViewportRenderTarget RenderTarget;
    BYTE              unk_f4[0x140 - 0xf4];
    FRenderInterface *RenderInterface;      // name invented
    BYTE              unk_144[0x14c - 0x144];
    INT               Precaching;           // name invented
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

class UClient : public UObject {
public:
    BYTE                unk_28[0x4];
    TArray<UViewport *> Viewports;      // +0x2c
};

#endif // VERSUS_INTERACTION_SCENE_H
