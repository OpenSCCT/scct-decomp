// interaction_scene.h -- what a script interaction uses to find a point of the level on
// the screen
//
// The scene and the viewport are laid out as in game/hud/hud_drawing_scene.h. That header's
// canvas utility has an inline destructor; the code here calls it.
#ifndef VERSUS_ENGINE_INTERACTION_SCENE_H
#define VERSUS_ENGINE_INTERACTION_SCENE_H

#include "../game/hud/hud_drawing_layout.h"

class FRenderInterface;

class FRenderTarget {
public:
    virtual void VirtualSlot0();
};

class UPlayer : public UObject {
public:
    BYTE               unk_28[0x30 - 0x28];
    APlayerController *Actor;
};

class UViewport : public UPlayer {
public:
    BYTE              unk_34[0xe4 - 0x34];
    FRenderTarget     RenderTarget;
    BYTE              unk_e8[0x140 - 0xe8];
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

class FVertexStream {
public:
    virtual void VirtualSlot0();
};

class FCanvasUtil : public FVertexStream {
public:
    BYTE    unk_4[0x14 - 0x4];
    FMatrix CanvasToScreen;
    BYTE    unk_54[0xa8 - 0x54];

    FCanvasUtil(FRenderTarget *RenderTarget, FRenderInterface *InRenderInterface);  // 0x111ad0
    ~FCanvasUtil();                                                                 // 0x111c00
};

class UClient : public UObject {
public:
    BYTE                unk_28[0x4];
    TArray<UViewport *> Viewports;      // +0x2c
};

class UInteractionMaster : public UObject {
public:
    UClient *Client;                    // +0x28
};

// Engine.Interaction.
class UInteraction : public UObject {
public:
    BYTE                unk_28[0x4];
    UViewport          *ViewportOwner;  // +0x2c
    UInteractionMaster *Master;         // +0x30

    DECLARE_NATIVE(execWorldToScreen)
};

#endif // VERSUS_INTERACTION_SCENE_H
