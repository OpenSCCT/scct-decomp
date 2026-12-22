// versus_sbase_hud_scene.h -- the viewport, scene and material types with which the HUD of a
// binocular user finds and marks objectives on the screen
//
// Members and offsets of script classes come from the script packages. The scene classes hold no
// script members: their layout is what the functions that fill them write.
#ifndef VERSUS_SBASE_HUD_SCENE_H
#define VERSUS_SBASE_HUD_SCENE_H

#include "versus_sbase_hud_layout.h"

class FRenderInterface;
class UModel;

// Engine.Material, Engine.BitmapMaterial and Engine.Texture
class UMaterial : public UObject {
public:
    BYTE unk_28[0x4c - 0x28];
};

class UBitmapMaterial : public UMaterial {
public:
    INT USize;
    INT VSize;
};

class UTexture : public UBitmapMaterial {
};

// Engine.TexRotator
class UTexRotator : public UMaterial {
public:
    BYTE     unk_4c[0x9c - 0x4c];
    FRotator Rotation;
};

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
    BYTE          unk_34[0xe4 - 0x34];
    FRenderTarget RenderTarget;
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

class FCanvasUtil {
public:
    virtual void VirtualSlot0();

    BYTE    unk_4[0x14 - 0x4];
    FMatrix CanvasToScreen;
};

// SBase.SFlag and SBase.SFlagDropZone; no member of theirs is used here.
class ASFlag : public ASObjectiveTrigger {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class ASFlagDropZone : public ASObjectiveTrigger {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

#endif // VERSUS_SBASE_HUD_SCENE_H
