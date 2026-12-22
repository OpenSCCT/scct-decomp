// versus_sbase_motion_tracking_scene.h -- the viewport, scene and canvas types with which the
// motion tracking vision projects what it has locked
#ifndef VERSUS_SBASE_MOTION_TRACKING_SCENE_H
#define VERSUS_SBASE_MOTION_TRACKING_SCENE_H

#include "versus_sbase_mission_types.h"

class FRenderInterface;
class UModel;

class FRenderTarget {
public:
    virtual void VirtualSlot0();
    BYTE unk_4[0x5c - 0x4];
};

// A rectangle on the screen. The names are invented.
struct FMotionRectangle {
    FLOAT MinX, MaxX;
    FLOAT MinY, MaxY;
};

// The rectangles of a viewport. The names are invented.
class FMotionRectangles : public TArray<FMotionRectangle> {
public:
    void AddRectangle(FLOAT X1, FLOAT X2, FLOAT Y1, FLOAT Y2);
};

class UCanvas : public UObject {
public:
    BYTE  unk_28[0x34 - 0x28];
    FLOAT ClipX;
    FLOAT ClipY;
};

class UPlayer : public UObject {
public:
    BYTE               unk_28[0x30 - 0x28];
    APlayerController *Actor;
    BYTE               unk_34[0x68 - 0x34];
};

class UViewport : public UPlayer {
public:
    UCanvas          *Canvas;
    BYTE              unk_6c[0x80 - 0x6c];
    FMotionRectangles MotionRectangles;     // name invented
    BYTE              unk_8c[0xe4 - 0x8c];
    FRenderTarget     RenderTarget;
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

class FCanvasUtil {
public:
    virtual void VirtualSlot0();

    BYTE    unk_4[0x14 - 0x4];
    FMatrix CanvasToScreen;
    BYTE    unk_54[0xa8 - 0x54];

    FCanvasUtil(FRenderTarget *RenderTarget, FRenderInterface *InRenderInterface);
    ~FCanvasUtil();
};

template<> UViewport *Cast<UViewport>(UObject *Object);
template<> FLOAT Max<FLOAT>(const FLOAT A, const FLOAT B);

#endif // VERSUS_SBASE_MOTION_TRACKING_SCENE_H
