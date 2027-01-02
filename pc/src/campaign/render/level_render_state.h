// level_render_state.h -- what the renderer of a level keeps while it draws one scene
//
// Names come from the script classes of the retail packages where they list the offset and from the Versus
// renderer where the code agrees. Members that nothing explains are named by offset.
#ifndef CAMPAIGN_RENDER_LEVEL_RENDER_STATE_H
#define CAMPAIGN_RENDER_LEVEL_RENDER_STATE_H

#include "../actor/controllers.h"
#include "../actor/lights.h"
#include "../core/mem_stack.h"
#include "../level/level.h"
#include "../level/model.h"
#include "render_interface.h"

class FConvexVolume;
class FLevelSceneNode;
struct FLevelRenderState;

enum { INDEX_NONE = -1 };

// A list on a memory stack.
template<class T> struct TList {
    T Element;
    TList *Next;

    TList(T InElement, TList *InNext) : Element(InElement), Next(InNext) {}
};

// A row of zeros on a memory stack. The name is that of Versus.
template<class T> T *NewZeroed(FMemStack &Mem, INT Count)
{
    BYTE *Result = Mem.PushBytes(Count * sizeof(T), 8);
    appMemzero(Result, Count * sizeof(T));
    return (T *)Result;
}

// The pyramid that a camera or a spot light sees: 0xc0 bytes. The name is that of Versus.
class FViewFrustum {
public:
    FVector Corners[8];             // 0x00
    FPlane Planes[6];               // 0x60

    FViewFrustum() {}
    FViewFrustum(const FMatrix &ScreenToWorld);         // 0xaa300
    UBOOL IntersectsSphere(const FSphere &Sphere) const;    // 0x1efa70, the name is invented
};

// Whether a plane passes through a frustum, and whether two of them touch. The names are invented.
UBOOL StraddlesFrustum(const FVector *Corners, const FPlane &Plane);            // 0x3fba70
UBOOL FrustumsIntersect(const FViewFrustum &A, const FViewFrustum &B);          // 0x3fe9c0

// VIEW: part of UViewport, to be joined with engine/viewport.h
class UViewport {
public:
    BYTE unk_0[0x30];
    APlayerController *Actor;       // 0x30
    BYTE unk_34[0xf8 - 0x34];
    UBOOL unk_f8;                   // 0xf8
    BYTE unk_fc[0x198 - 0xfc];
    UBOOL Precaching;               // 0x198, the name is that of Versus
};

// VIEW: FDynamicLight, to be joined with render/dynamic_light.h
struct FDynamicLight {
    ALight *Actor;                  // 0x0
    BYTE unk_4[0x24 - 0x4];
    FVector Position;               // 0x24
    BYTE unk_30[0x3c - 0x30];
    FLOAT Radius;                   // 0x3c
    BYTE unk_40[0x98 - 0x40];
    BITFIELD unk_98_b0 : 7;         // 0x98
    BITFIELD bFrustumsTested : 1;   // the two bits below are known for this frame
    BITFIELD unk_98_b8 : 1;
    BITFIELD bDiffuseVisible : 1;
    BITFIELD bSpecularVisible : 1;
    BITFIELD unk_98_b11 : 2;
    BITFIELD unk_98_b13 : 1;
    FViewFrustum Frustum;           // 0x9c
    FViewFrustum DiffuseFrustum;    // 0x15c
    FViewFrustum SpecularFrustum;   // 0x21c
    FSphere DiffuseSphere;          // 0x2dc
    FSphere SpecularSphere;         // 0x2ec
};

// VIEW: FDynamicActor, to be joined with render/scene_node.h
struct FDynamicActor {
    AActor *Actor;                  // 0x0
    BYTE unk_4[0x48 - 0x4];
    FLOAT Distance;                 // 0x48, along the view
    FBox BoundingBox;               // 0x4c
    BYTE unk_68[0x7c - 0x68];
    UBOOL bQueued;                  // 0x7c, it is in one of the lists of the scene
    BYTE unk_80[0xac - 0x80];

    FDynamicActor(AActor *InActor); // 0x1bf5f0
};

// The planes that shut off what a zone can show. The name is that of Versus.
struct FZoneVisibility {
    TList<FConvexVolume *> *Portals;        // 0x4
    TList<FConvexVolume *> *AntiPortals;    // 0x8
    FLOAT unk_c;

    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual UBOOL FilterSphere(FSphere Sphere);     // 2
    virtual UBOOL FilterBox(FBox Box);              // 3
};

enum { MAX_ZONES = 128, NUM_RENDER_PRIORITIES = 17 };

// VIEW: FSceneNode and FLevelSceneNode, to be joined with render/scene_node.h
class FSceneNode {
public:
    virtual ~FSceneNode();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual FVector Deproject(const FPlane &Screen);
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual class FShadowSceneNode *AsShadowSceneNode();        // 7: the name is invented
    virtual FSceneNode *VirtualSlot8();
    virtual void VirtualSlot9();
    virtual const FMatrix &GetFrustumMatrix();                  // 10: the name is invented

    UViewport *Viewport;            // 0x4
    FSceneNode *Parent;             // 0x8
    FMatrix WorldToCamera;          // 0xc
    FMatrix CameraToWorld;          // 0x4c
    FMatrix CameraToScreen;         // 0x8c
    FMatrix ScreenToCamera;         // 0xcc
    FMatrix WorldToScreen;          // 0x10c
    FMatrix ScreenToWorld;          // 0x14c
    FMatrix unk_18c;
    FVector ViewOrigin;             // 0x1cc
    FVector ViewDirection;          // 0x1d8
    BYTE unk_1e4[0x21c - 0x1e4];
};

class FLevelSceneNode : public FSceneNode {
public:
    ULevel *Level;                  // 0x21c
    UModel *Model;                  // 0x220
    AActor *ViewActor;              // 0x224
    INT ViewZone;                   // 0x228
    INT InvisibleZone;              // 0x22c
    INT StencilRef;                 // 0x230
    FLevelRenderState *RenderState; // 0x234
    INT unk_238;
};

// The view that fills a shadow map or a picture of a mirror.
class FShadowSceneNode : public FLevelSceneNode {
public:
    BYTE unk_23c[0x2bc - 0x23c];
    FMatrix unk_2bc;                // 0x2bc
};

struct FLevelRenderState {
    FLevelSceneNode *SceneNode;                     // 0x0
    FRenderInterface *RI;                           // 0x4
    ULevel *Level;                                  // 0x8
    UModel *Model;                                  // 0xc
    TArray<AActor *> *Actors;                       // 0x10
    INT unk_14;
    FDynamicActor **DynamicActors;                  // 0x18
    TList<INT> **LeafActors;                        // 0x1c
    TList<FDynamicActor *> *unk_20;
    TList<FDynamicLight *> *Lights;                 // 0x24
    INT unk_28[6];
    FZoneVisibility Zones[MAX_ZONES];               // 0x40
    TList<INT> *VisibleZones;                       // 0x840
    FZoneSet ZoneMask;                              // 0x844
    BYTE *SurfBits;                                 // 0x854
    INT unk_858[4];
    TList<FLevelSceneNode *> *ChildScenes;          // 0x868
    INT *unk_86c;
    TList<FDynamicLight *> **SurfLights;            // 0x870: one list for each surface
    TList<FDynamicLight *> **SpotSurfLights;        // 0x874
    TList<FDynamicLight *> **OmniSurfLights;        // 0x878
    TList<FDynamicLight *> **SpotDiffuseLights;     // 0x87c
    TList<FDynamicLight *> **SpotSpecularLights;    // 0x880
    TList<FDynamicLight *> **OmniDiffuseLights;     // 0x884
    TList<FDynamicLight *> **OmniSpecularLights;    // 0x888
    TList<FDynamicLight *> **HeatLights;            // 0x88c
    INT unk_890[6];
    INT unk_8a8;
    INT unk_8ac;
    TList<FDynamicActor *> *unk_8b0;
    INT unk_8b4;
    INT unk_8b8;
    INT *LeafFlags;                                 // 0x8bc
    TList<FDynamicActor *> *unk_8c0;
    TList<FDynamicActor *> *unk_8c4;
    TList<FDynamicActor *> *unk_8c8;
    INT unk_8cc;
    INT unk_8d0;
    TList<FDynamicLight *> **LeafLights;            // 0x8d4
    TList<FDynamicLight *> **NodeLights;            // 0x8d8
    TList<FDynamicActor *> *unk_8dc;                // 0x8dc: a list that grows at its end
    TList<FDynamicActor *> **unk_8e0;
    TList<FDynamicActor *> *unk_8e4;
    INT unk_8e8;
    TList<FDynamicActor *> *unk_8ec;
    INT unk_8f0[0x25];
    INT unk_984;
    TList<FDynamicActor *> *unk_988;
    INT unk_98c;
    INT unk_990;
    INT SkyStencilRef;                              // 0x994
    INT unk_998[NUM_RENDER_PRIORITIES];             // 0x998
    TList<FDynamicActor *> *unk_9dc[NUM_RENDER_PRIORITIES];  // 0x9dc
    INT unk_a20;
    INT unk_a24;
    INT unk_a28;
};

// VIEW: two functions of AActor whose results actor/actor.h does not know
class UStaticMesh;
class FActorRenderSlots {
public:
#define SLOT(n) virtual void Slot##n();
#define SLOTS8(n) SLOT(n##0) SLOT(n##1) SLOT(n##2) SLOT(n##3) SLOT(n##4) SLOT(n##5) SLOT(n##6) SLOT(n##7)
    SLOTS8(0) SLOTS8(1) SLOTS8(2) SLOTS8(3) SLOTS8(4) SLOTS8(5) SLOTS8(6) SLOTS8(7)     // octal: 0 to 63
    SLOTS8(10) SLOTS8(11) SLOTS8(12) SLOTS8(13) SLOTS8(14)                              // 64 to 103
    SLOT(150) SLOT(151) SLOT(152) SLOT(153) SLOT(154) SLOT(155) SLOT(156)               // 104 to 110
#undef SLOTS8
#undef SLOT
    virtual UStaticMesh *GetRenderMesh();       // 111, the name is invented
    virtual UBOOL IsHeatSource();               // 112, the name is invented
};

// The frustum that an anti-portal hides. The name is that of Versus.
FConvexVolume *BuildAntiPortalVolume(FVector ViewOrigin, UStaticMesh *Mesh);        // 0x1f0620
UBOOL CanActorReceiveLight(AActor *Actor, ALight *LightActor);                      // 0x1c2ed0
void FilterBspNodes(FLevelRenderState *State, INT iNode);                           // 0x1f41d0
DWORD GetSurfaceLightSets(FBspSurf *Surf);

// Which light sets reach which surfaces and actors. The name is invented.
extern DWORD GLightSetMasks[];      // 0x111b2050

#endif // CAMPAIGN_RENDER_LEVEL_RENDER_STATE_H
