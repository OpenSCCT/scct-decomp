// hud_marks_scene.h -- the viewport, the scene and the canvas utility with which
// ASHud finds where a point of the level is on the screen
// Their layout is what the engine functions that fill them write. The same types as in
// game/hud/hud_drawing_scene.h, except that the canvas utility's destructor is not virtual:
// retail's (0x111c00) takes the object on the stack and stands in no vtable.
#ifndef VERSUS_GAME_HUD_HUD_MARKS_SCENE_H
#define VERSUS_GAME_HUD_HUD_MARKS_SCENE_H

#include "hud_drawing_layout.h"
#include "../../render/render_streams.h"
#include "../../materials/base_texture.h"
#include "../../canvas/canvas_util.h"
#include "../../canvas/canvas_util_destroy.h"
#include "../../engine/player.h"

template<class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}

class FRenderInterface;

#include "../../render/render_targets.h"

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

// The array of the canvas batch keeps its own destructor, as in retail.
template<> __declspec(noinline) inline TArray<FCanvasVertex>::~TArray()
{
    FArray::Remove(0, ArrayNum, sizeof(FCanvasVertex));
    if (Data)
        GMalloc->Free(Data);
    Data = 0;
    ArrayMax = 0;
    ArrayNum = 0;
}

#endif // VERSUS_SBASE_HUD_MARKS_SCENE_H
