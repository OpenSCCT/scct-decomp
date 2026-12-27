// scene_node.h -- FSceneNode, a view that a frame is drawn from, and what of an actor is drawn with it
//
// The names are taken over from Versus. The offsets are read from the functions that draw particles and soft bodies.
#ifndef CAMPAIGN_RENDER_SCENE_NODE_H
#define CAMPAIGN_RENDER_SCENE_NODE_H

#include "../math/core_math.h"

class AActor;
class ULevel;
class UViewport;

class FSceneNode {
public:
    virtual ~FSceneNode();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual FVector Deproject(const FPlane &Screen);        // 4: a point of the screen taken back into the level

    UViewport *Viewport;            // 0x4
    DWORD unk_8[0x71];
    FVector ViewOrigin;             // 0x1cc
    DWORD unk_1d8[0x11];
};

// The view of a level.
class FLevelSceneNode : public FSceneNode {
public:
    ULevel *Level;                  // 0x21c
};

// The view through a camera. The name is that of Versus.
class FCameraSceneNode : public FLevelSceneNode {
public:
    FCameraSceneNode(UViewport *InViewport, AActor *InViewActor, FVector InOrigin, FRotator InRotation, FLOAT InFov);  // 0x1c2850
    virtual ~FCameraSceneNode();    // 0x1bf550

    DWORD unk_220;
    AActor *ViewActor;              // 0x224
    INT ZoneNumber;                 // 0x228
    DWORD unk_22c[4];
    FRotator ViewRotation;          // 0x23c
    FLOAT Fov;                      // 0x248
};

// An actor as a frame draws it.
struct FDynamicActor {
    AActor *Actor;                  // 0x0
    FMatrix LocalToWorld;           // 0x4
};

#endif // CAMPAIGN_RENDER_SCENE_NODE_H
