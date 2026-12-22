// versus_sbase_hud_marks_scene.h -- the viewport, the scene and the canvas utility with which
// ASHud finds where a point of the level is on the screen
//
// Their layout is what the engine functions that fill them write. The same types as in
// versus_sbase_hud_drawing_scene.h, except that the canvas utility's destructor is not virtual:
// retail's (0x111c00) takes the object on the stack and stands in no vtable.
#ifndef VERSUS_SBASE_HUD_MARKS_SCENE_H
#define VERSUS_SBASE_HUD_MARKS_SCENE_H

#include "versus_sbase_hud_drawing_layout.h"

template<class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}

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

// An element of 0x18 bytes, named as in the unit of its array's destructor (0x1edf20).
struct FElement_18 {
    BYTE unk_0[0x18];
};

// The array of the canvas batch keeps its own destructor (0x1edf20), as in retail.
template<> __declspec(noinline) inline TArray<FElement_18>::~TArray()
{
    FArray::Remove(0, ArrayNum, sizeof(FElement_18));
    if (Data)
        GMalloc->Free(Data);
    Data = 0;
    ArrayMax = 0;
    ArrayNum = 0;
}

class FVertexStream {
public:
    virtual void VirtualSlot0();
};

class FCanvasUtil : public FVertexStream {
public:
    BYTE    unk_4[0x14 - 0x4];
    FMatrix CanvasToScreen;
    BYTE    unk_54[0x94 - 0x54];
    TArray<FElement_18> Vertices;     // name invented
    BYTE    unk_a0[0xa8 - 0xa0];

    FCanvasUtil(FRenderTarget *RenderTarget, FRenderInterface *InRenderInterface);
    ~FCanvasUtil() { Flush(); }
    void Flush();
};

#endif // VERSUS_SBASE_HUD_MARKS_SCENE_H
