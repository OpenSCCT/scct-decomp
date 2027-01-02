// cubemap_scene_nodes.h -- the view of a level from the place of an actor, and the one that fills a
// face of a cubemap
//
// The names of the classes and functions are those of the Versus twins where the code agrees.
#ifndef CAMPAIGN_RENDER_CUBEMAP_SCENE_NODES_H
#define CAMPAIGN_RENDER_CUBEMAP_SCENE_NODES_H

#include "../actor/actor.h"
#include "../math/core_math.h"

class FRenderInterface;
class UTexture;
class UViewport;

// Up to 32 planes with a count: 0x204 bytes.
struct FConvexVolume {
    FPlane BoundingPlanes[32];
    INT NumPlanes;                  // 0x200

    FConvexVolume();                // 0x1a5380
};

// VIEW: FSceneNode and FLevelSceneNode, to be joined with render/scene_node.h
class FSceneNode {
public:
    virtual ~FSceneNode();
    virtual void VirtualSlot1();
    virtual const FVector &GetCameraX() const { return CameraX; }               // 2: 0xa7b40
    virtual const FVector &GetCameraY() const { return CameraY; }               // 3: 0xa7b50
    virtual FVector Deproject(const FPlane &Screen);                            // 4: 0x1bd540
    virtual void Render(FRenderInterface *RI, INT Option2, INT Option3) = 0;    // 5
    virtual FConvexVolume GetViewFrustum() = 0;                                 // 6
    virtual INT VirtualSlot7() { return 0; }
    virtual INT VirtualSlot8() { return 0; }
    virtual UBOOL FilterActor(AActor *Actor) = 0;                               // 9
    virtual const FMatrix &GetFrustumMatrix() const { return WorldToScreen; }   // 10: 0xa7b80

    UViewport *Viewport;            // 0x4
    FSceneNode *Parent;             // 0x8
    FMatrix WorldToCamera;          // 0xc
    FMatrix CameraToWorld;          // 0x4c
    FMatrix CameraToScreen;         // 0x8c
    FMatrix ScreenToCamera;         // 0xcc
    FMatrix WorldToScreen;          // 0x10c
    FMatrix OldWorldToScreen;       // 0x14c, the name is invented
    FMatrix ScreenToWorld;          // 0x18c
    FVector ViewOrigin;             // 0x1cc
    FVector ViewDirection;          // 0x1d8
    FVector CameraX;                // 0x1e4: how far the eye moves along one point of the screen
    FVector CameraY;                // 0x1f0
    INT unk_1fc;
    INT unk_200;
    FLOAT NearDistance;             // 0x204: 2
    FLOAT FarDistance;              // 0x208: 32765
    UBOOL bNightVision;  // 0x20c: shows what is only visible at night; the name is invented
    UBOOL bHeatVision;              // 0x210: shows what is only visible by its heat; invented
    UBOOL bHeatVision2;             // 0x214: invented
    FLOAT Determinant;              // 0x218
};

class FLevelSceneNode : public FSceneNode {
public:
    ULevel *Level;                  // 0x21c
    UModel *Model;                  // 0x220
    AActor *ViewActor;              // 0x224
    INT ViewZone;                   // 0x228
    INT InvisibleZone;              // 0x22c
    INT StencilRef;                 // 0x230
    void *RenderState;              // 0x234
    INT unk_238;

    FLevelSceneNode(UViewport *InViewport);                                     // 0x1bd8f0
    virtual ~FLevelSceneNode();                                                 // 0x1bdbe0
    virtual void Render(FRenderInterface *RI, INT Option2, INT Option3);        // 5: 0xa8bf0
    virtual FConvexVolume GetViewFrustum();                                     // 6: 0x1c0850
    virtual UBOOL FilterActor(AActor *Actor);                                   // 9: 0xa7ce0

    void RenderLevel(FRenderInterface *RI, INT Option2, INT Option3);  // 0x1c3ae0, invented
};

// The view from the place of an actor (table 0x110cc378). The name is invented.
class FActorSceneNode : public FLevelSceneNode {
public:
    INT unk_23c[3];

    FActorSceneNode(UViewport *InViewport, AActor *InViewActor);                // 0xa7940
    virtual ~FActorSceneNode() {}
};

// The view that fills one face of a cubemap (table 0x110cc774). The name is invented.
class FCubemapFaceSceneNode : public FActorSceneNode {
public:
    FCubemapFaceSceneNode(UViewport *InViewport, AActor *InViewActor, UTexture *Face,
                          const FRotator &FaceRotation);                        // 0xa8c90
    virtual FConvexVolume GetViewFrustum();                                     // 6: 0xa8fe0
};

#endif // CAMPAIGN_RENDER_CUBEMAP_SCENE_NODES_H
