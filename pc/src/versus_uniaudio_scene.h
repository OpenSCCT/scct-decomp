// versus_uniaudio_scene.h -- the views and level data the UNIAudio subsystem weighs its sounds by
#ifndef VERSUS_UNIAUDIO_SCENE_H
#define VERSUS_UNIAUDIO_SCENE_H

#include "versus_uniaudio_playback.h"

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(const FVector &V, FLOAT InW) { X = V.X; Y = V.Y; Z = V.Z; W = InW; }
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) { X = InX; Y = InY; Z = InZ; W = InW; }
};

struct FMatrix {
    FLOAT M[4][4];

    FPlane TransformFPlane(const FPlane &P) const;      // RVA 0x4fe60
};

class FRenderInterface;

// A view of a level. The executable names none of these classes.
class FSceneNode {
public:
    FSceneNode(UViewport *InViewport, FRenderTarget *InTarget);
    virtual ~FSceneNode() {}
    virtual void VirtualSlot1();
    virtual void Render(FRenderInterface *RI, UBOOL Clear) = 0;

    FPlane Project(const FVector &Point);               // RVA 0x112d60

    UViewport     *Viewport;
    FRenderTarget *RenderTarget;
    FSceneNode    *Parent;
    INT            Recursion;                           // +0x10
    FMatrix        WorldToCamera;
    FMatrix        CameraToWorld;
    FMatrix        CameraToScreen;
    FMatrix        ScreenToCamera;                      // +0xd4
    FMatrix        WorldToScreen;
    FMatrix        ScreenToWorld;
    FVector        ViewOrigin;                          // +0x194
    BYTE           unk_1a0[0x1c];
    ULevel        *Level;                               // +0x1bc
    UModel        *Model;
    AActor        *ViewActor;
    INT            ViewZone;
    INT            InvisibleZone;
    DWORD          StencilRef;
    void          *RenderState;
};

class FCameraSceneNode : public FSceneNode {
public:
    FCameraSceneNode(UViewport *InViewport, FRenderTarget *InTarget, AActor *InViewActor,
                     AActor *CameraActor, FLOAT InFovAngle);    // RVA 0x1165a0
    virtual void Render(FRenderInterface *RI, UBOOL Clear);

    FRotator ViewRotation;                              // +0x1d8
    FLOAT    FovAngle;
};

class FPlayerSceneNode : public FCameraSceneNode {
public:
    FPlayerSceneNode(UViewport *InViewport, FRenderTarget *InTarget, AActor *InViewActor,
                     AActor *CameraActor, FLOAT InFovAngle)
        : FCameraSceneNode(InViewport, InTarget, InViewActor, CameraActor, InFovAngle)
    {
    }
    virtual void Render(FRenderInterface *RI, UBOOL Clear);
};

#endif
