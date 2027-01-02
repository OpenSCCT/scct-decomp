// scene_drawing.h -- the lists that the renderer of a level fills and draws for one scene
//
// VIEW: part of FLevelRenderState, FLevelSceneNode, FDynamicActor and FDynamicLight, to be joined with
// level_render_state.h, scene_node.h and dynamic_light.h. Names come from the script classes of the retail
// packages where they list the offset and from the Versus renderer where the code agrees.
#ifndef CAMPAIGN_RENDER_SCENE_DRAWING_H
#define CAMPAIGN_RENDER_SCENE_DRAWING_H

#include "../actor/controllers.h"
#include "../actor/level_infos.h"
#include "../actor/lights.h"
#include "../core/mem_stack.h"
#include "../level/level.h"
#include "../level/model.h"
#include "../object/class.h"
#include "render_interface.h"
#include "view_frustum.h"
#include "zone_visibility.h"

class FLevelSceneNode;
struct FDynamicActor;
struct FLevelRenderState;

enum { INDEX_NONE = -1 };

// Bits of FBspSurf::PolyFlags
enum { PF_Selected = 0x02000000 };

// Values of ALight::LightEffect, as the code uses them. The names are invented.
enum { LE_FirstEchelonLight = 2, LE_FirstSpotLight = 3 };

// Values of APlayerController::RendMap for the two views through which distance hides no light
enum { REN_Heat = 0xa, REN_Unk2a = 0x2a };

// Values of FDynamicLight::ShadowIndex in place of an index
enum { SHADOW_Unsorted = 0, SHADOW_Last = 3, SHADOW_None = -2, SHADOW_Always = -1 };

// A light while one frame is drawn.
struct FDynamicLight {
    ALight *Actor;                      // 0x0
    FPlane DiffuseColor;                // 0x4, W is the share that fading leaves
    FPlane SpecularColor;               // 0x14
    FVector Position;                   // 0x24
    FVector Direction;                  // 0x30
    FLOAT Radius;                       // 0x3c
    BYTE unk_40[0x58 - 0x40];
    FLOAT unk_58[3];                    // 0x58, three values that fade with the distance
    BYTE unk_64[0x80 - 0x64];
    INT ShadowIndex;                    // 0x80, which shadow map it uses or one of the SHADOW_ values
    BYTE unk_84[0x90 - 0x84];
    FLOAT ShadowFade;                   // 0x90
    FLOAT ShadowDetail;                 // 0x94
    DWORD unk_98_b0 : 4;                // 0x98
    DWORD bShadowFades : 1;
    DWORD unk_98_b5 : 1;
    DWORD bVisibilityKnown : 1;         // the two values below are known for this frame
    DWORD bFrustumsTested : 1;
    DWORD bVisible : 1;
    DWORD bDiffuseVisible : 1;
    DWORD bSpecularVisible : 1;
    DWORD unk_98_b11 : 1;
    DWORD bUsed : 1;
    DWORD unk_98_b13 : 1;
    FViewFrustum Frustum;               // 0x9c
    FViewFrustum DiffuseFrustum;        // 0x15c
    FViewFrustum SpecularFrustum;       // 0x21c
    FSphere DiffuseSphere;              // 0x2dc
    FSphere SpecularSphere;             // 0x2ec
};

// VIEW: functions of AActor whose results actor/actor.h does not know. The names are invented.
class FActorRenderSlots {
public:
#define SLOT(n) virtual void Slot##n();
#define SLOTS8(n) SLOT(n##0) SLOT(n##1) SLOT(n##2) SLOT(n##3) SLOT(n##4) SLOT(n##5) SLOT(n##6) SLOT(n##7)
    SLOTS8(0) SLOTS8(1) SLOTS8(2)                                   // octal: 0 to 23
    SLOT(30) SLOT(31) SLOT(32) SLOT(33) SLOT(34)                    // 24 to 28
    virtual INT GetEffectKind();                                    // 29: 1 for what is drawn with the rain
    SLOT(36) SLOT(37)                                               // 30 and 31
    SLOTS8(4) SLOTS8(5) SLOTS8(6) SLOTS8(7)                         // 32 to 63
    SLOTS8(10) SLOTS8(11) SLOTS8(12) SLOTS8(13)                     // 64 to 95
    SLOT(140) SLOT(141) SLOT(142) SLOT(143)                         // 96 to 99
    virtual UBOOL IsHiddenInOwnView();                              // 100
    SLOT(145) SLOT(146) SLOT(147)                                   // 101 to 103
    SLOT(150) SLOT(151) SLOT(152) SLOT(153) SLOT(154) SLOT(155) SLOT(156)   // 104 to 110
    virtual UStaticMesh *GetRenderMesh();                           // 111
    virtual UBOOL IsHeatSource();                                   // 112
#undef SLOTS8
#undef SLOT
};

// The lights that reach a surface or an actor, by what they do to it.
struct FLightLists {
    TList<FDynamicLight *> *Spot;
    TList<FDynamicLight *> *Omni;
    TList<FDynamicLight *> *SpotDiffuse;
    TList<FDynamicLight *> *SpotSpecular;
    TList<FDynamicLight *> *OmniDiffuse;
    TList<FDynamicLight *> *OmniSpecular;

    FLightLists() : Spot(0), Omni(0), SpotDiffuse(0), SpotSpecular(0), OmniDiffuse(0), OmniSpecular(0) {}
    FLightLists(const FDynamicActor *DynamicActor);
};

// An actor while one frame is drawn.
struct FDynamicActor {
    AActor *Actor;                      // 0x0
    FMatrix LocalToWorld;               // 0x4
    FLOAT unk_44;
    FLOAT Distance;                     // 0x48, along the view
    FBox BoundingBox;                   // 0x4c
    FSphere BoundingSphere;             // 0x68
    INT unk_78;
    UBOOL bQueued;                      // 0x7c, it is in one of the lists of the scene
    INT unk_80;
    INT unk_84;
    TList<FDynamicLight *> *Lights;     // 0x88
    TList<FDynamicLight *> *SpotLights;             // 0x8c
    TList<FDynamicLight *> *OmniLights;             // 0x90
    TList<FDynamicLight *> *SpotDiffuseLights;      // 0x94
    TList<FDynamicLight *> *SpotSpecularLights;     // 0x98
    TList<FDynamicLight *> *OmniDiffuseLights;      // 0x9c
    TList<FDynamicLight *> *OmniSpecularLights;     // 0xa0
    TList<FDynamicLight *> *HeatLights;             // 0xa4
    DWORD bDrawnForLight : 1;           // 0xa8
    DWORD unk_a8_b1 : 2;
    DWORD unk_a8_b3 : 1;

    void Render(FLevelSceneNode *SceneNode, TList<FDynamicLight *> *InLights, const FLightLists &LightLists,
                TList<FDynamicLight *> *InHeatLights, FRenderInterface *RI, UBOOL bOption,
                TList<FDynamicActor *> **Translucent, INT Option);  // 0x1bfca0, the name is that of Versus
};

// Forgets the lights that an actor had in this frame. 0x1ef290, the name is invented.
inline void ResetDynamicActor(FDynamicActor *DynamicActor)
{
    DynamicActor->Lights = 0;
    DynamicActor->SpotLights = 0;
    DynamicActor->OmniLights = 0;
    DynamicActor->SpotDiffuseLights = 0;
    DynamicActor->SpotSpecularLights = 0;
    DynamicActor->OmniDiffuseLights = 0;
    DynamicActor->OmniSpecularLights = 0;
    DynamicActor->HeatLights = 0;
    AActor *Actor = DynamicActor->Actor;
    if (!Actor || Actor->DrawType != DT_Mesh || !Actor->Mesh || !Actor->MeshInstance) {
        DynamicActor->bQueued = 0;
    }
}

inline FLightLists::FLightLists(const FDynamicActor *DynamicActor)
    : Spot(DynamicActor->SpotLights), Omni(DynamicActor->OmniLights), SpotDiffuse(DynamicActor->SpotDiffuseLights),
      SpotSpecular(DynamicActor->SpotSpecularLights), OmniDiffuse(DynamicActor->OmniDiffuseLights),
      OmniSpecular(DynamicActor->OmniSpecularLights)
{
}

// A surface of the level that waits to be drawn. The name is invented.
struct FQueuedSurface {
    INT iSurf;
    INT unk_4;
    INT unk_8;
    INT unk_c;
    INT unk_10;
    INT unk_14;
    INT unk_18;
    INT unk_1c;
};

// Names of settings that nothing explains further. The names are invented.
extern BYTE GLightsTurnOff;        // 0x111b2064
extern BYTE GScaleShadowMaps;           // 0x111b2065

// Draws a surface of the level with the lights that reach it. The name is invented. 0x217d40
void DrawSurface(FLevelSceneNode *SceneNode, INT iSurf, INT unk_c, INT unk_4, TList<FDynamicLight *> *Lights,
                 const FLightLists *LightLists, TList<FDynamicLight *> *HeatLights, FRenderInterface *RI, INT unk_18,
                 INT unk_1c);

// VIEW: part of UViewport, to be joined with engine/viewport.h
class UViewport {
public:
    BYTE unk_0[0x30];
    APlayerController *Actor;           // 0x30
    BYTE unk_34[0x8c - 0x34];
    INT SizeX;                          // 0x8c
    INT SizeY;                          // 0x90
    BYTE unk_94[0xf8 - 0x94];
    UBOOL unk_f8;                       // 0xf8

    UBOOL ShowsGame();                  // 0x1f01c0, the name is invented
};

class FSceneNode {
public:
    virtual ~FSceneNode();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual class FShadowSceneNode *AsShadowSceneNode();        // 7: the name is invented
    virtual FSceneNode *VirtualSlot8();

    UViewport *Viewport;                // 0x4
    FSceneNode *Parent;                 // 0x8
    FMatrix WorldToCamera;              // 0xc
    FMatrix CameraToWorld;              // 0x4c
    FMatrix CameraToScreen;             // 0x8c
    FMatrix ScreenToCamera;             // 0xcc
    FMatrix WorldToScreen;              // 0x10c
    FMatrix ScreenToWorld;              // 0x14c
    FMatrix unk_18c;
    FVector ViewOrigin;                 // 0x1cc
    FVector ViewDirection;              // 0x1d8
    BYTE unk_1e4[0x1fc - 0x1e4];
    INT unk_1fc;
    UBOOL bShowAllLights;               // 0x200, unproved
    INT unk_204;
    INT unk_208;
    UBOOL unk_20c;
    BYTE unk_210[0x21c - 0x210];
};

class FLevelSceneNode : public FSceneNode {
public:
    ULevel *Level;                      // 0x21c
    UModel *Model;                      // 0x220
    AActor *ViewActor;                  // 0x224
    INT ViewZone;                       // 0x228
    INT InvisibleZone;                  // 0x22c
    INT StencilRef;                     // 0x230
    FLevelRenderState *RenderState;     // 0x234
    INT unk_238;
};

// The view that fills a shadow map or a picture of a mirror.
class FShadowSceneNode : public FLevelSceneNode {
public:
    BYTE unk_23c[0x2bc - 0x23c];
    FMatrix unk_2bc;                    // 0x2bc
    BYTE unk_2fc[0x3bc - 0x2fc];
};

// The rain of a level. Only its class matters here.
class AERainVolume : public AActor {
public:
    DECLARE_LAZY_CLASS_IN(AERainVolume, L"Engine")
};

// VIEW: part of the class behind FRenderInterface, to be joined with render_interface.h. The names are invented.
class FSceneRenderInterface : public FRenderInterface {
public:
    virtual void VirtualSlot72() = 0;
    virtual void VirtualSlot73() = 0;
    virtual void VirtualSlot74() = 0;
    virtual void VirtualSlot75() = 0;
    virtual void VirtualSlot76() = 0;
    virtual void VirtualSlot77() = 0;
    virtual void VirtualSlot78() = 0;
    virtual void RestoreViewport(INT Width, INT Height) = 0;                // 79
    virtual void VirtualSlot80() = 0;
    virtual void VirtualSlot81() = 0;
    virtual void VirtualSlot82() = 0;
    virtual void VirtualSlot83() = 0;
    virtual void VirtualSlot84() = 0;
    virtual void VirtualSlot85() = 0;
    virtual void VirtualSlot86() = 0;
    virtual void VirtualSlot87() = 0;
    virtual void VirtualSlot88() = 0;
    virtual void VirtualSlot89() = 0;
    virtual void VirtualSlot90() = 0;
    virtual void VirtualSlot91() = 0;
    virtual void VirtualSlot92() = 0;
    virtual void VirtualSlot93() = 0;
    virtual void VirtualSlot94() = 0;
    virtual void VirtualSlot95(bool Value) = 0;                             // 95
    virtual void VirtualSlot96() = 0;
    virtual void VirtualSlot97() = 0;
    virtual void VirtualSlot98() = 0;
    virtual void VirtualSlot99() = 0;
    virtual void VirtualSlot100() = 0;
    virtual void VirtualSlot101() = 0;
    virtual void VirtualSlot102() = 0;
    virtual void VirtualSlot103() = 0;
    virtual void VirtualSlot104() = 0;
    virtual void VirtualSlot105() = 0;
    virtual void VirtualSlot106() = 0;
    virtual void VirtualSlot107() = 0;
    virtual void VirtualSlot108() = 0;
    virtual void VirtualSlot109() = 0;
    virtual void VirtualSlot110() = 0;
    virtual void VirtualSlot111() = 0;
    virtual void VirtualSlot112() = 0;
    virtual void VirtualSlot113() = 0;
    virtual void VirtualSlot114() = 0;
    virtual void VirtualSlot115() = 0;
    virtual void VirtualSlot116() = 0;
    virtual void VirtualSlot117() = 0;
    virtual INT GetTargetWidth() = 0;                                       // 118, unproved
    virtual INT GetTargetHeight() = 0;                                      // 119, unproved
};

// The brightness of everything that glows while a scene is drawn. render_interface.h calls the member unk_190.
inline FLOAT &GlowBoost(FRenderInterface *RI)
{
    return *(FLOAT *)&RI->unk_190;
}

enum { MAX_ZONES = 128, NUM_RENDER_PRIORITIES = 17 };

struct FLevelRenderState {
    FLevelSceneNode *SceneNode;                     // 0x0
    FSceneRenderInterface *RI;                      // 0x4
    ULevel *Level;                                  // 0x8
    UModel *Model;                                  // 0xc
    TArray<AActor *> *Actors;                       // 0x10
    INT unk_14;
    FDynamicActor **DynamicActors;                  // 0x18
    TList<INT> **LeafActors;                        // 0x1c
    TList<FDynamicActor *> *unk_20;
    TList<FDynamicLight *> *Lights;                 // 0x24
    TList<ALight *> *LightActors;                   // 0x28
    INT unk_2c[2];
    TList<FDynamicLight *> *ShadowLights;           // 0x34, by ShadowIndex
    INT unk_38[2];
    FZoneVisibility Zones[MAX_ZONES];               // 0x40
    TList<INT> *VisibleZones;                       // 0x840
    FZoneSet ZoneMask;                              // 0x844
    BYTE *SurfBits;                                 // 0x854
    INT unk_858[4];
    TList<FLevelSceneNode *> *ChildScenes;          // 0x868
    TList<FQueuedSurface *> **SurfaceLinks;         // 0x86c: one list for each surface
    TList<FDynamicLight *> **SurfLights;            // 0x870: one list for each surface
    TList<FDynamicLight *> **SpotSurfLights;        // 0x874
    TList<FDynamicLight *> **OmniSurfLights;        // 0x878
    TList<FDynamicLight *> **SpotDiffuseLights;     // 0x87c
    TList<FDynamicLight *> **SpotSpecularLights;    // 0x880
    TList<FDynamicLight *> **OmniDiffuseLights;     // 0x884
    TList<FDynamicLight *> **OmniSpecularLights;    // 0x888
    TList<FDynamicLight *> **HeatLights;            // 0x88c
    INT unk_890;
    INT unk_894;
    INT unk_898;
    TList<INT> *unk_89c;
    TList<INT *> *unk_8a0;
    INT unk_8a4;
    TList<FDynamicLight *> *BeamLights;             // 0x8a8, unproved
    INT unk_8ac;
    TList<FDynamicActor *> *unk_8b0;
    TList<FDynamicActor *> *unk_8b4;
    INT unk_8b8;
    INT *LeafFlags;                                 // 0x8bc
    TList<FDynamicActor *> *unk_8c0;
    TList<FQueuedSurface *> *unk_8c4;
    TList<FDynamicActor *> *unk_8c8;
    INT unk_8cc;
    INT unk_8d0;
    TList<FDynamicLight *> **LeafLights;            // 0x8d4
    TList<FDynamicLight *> **NodeLights;            // 0x8d8
    TList<FQueuedSurface *> *QueuedSurfaces;        // 0x8dc: it grows at its end
    TList<FDynamicActor *> **unk_8e0;
    TList<FDynamicActor *> *unk_8e4;
    TList<FDynamicActor *> *unk_8e8;                // where the opaque actors of 0x8ec end
    TList<FDynamicActor *> *unk_8ec;
    TList<FDynamicActor *> *unk_8f0;
    TList<FDynamicActor *> *unk_8f4;
    INT unk_8f8[0x22];
    TList<FDynamicActor *> *unk_980;
    INT unk_984;
    TList<FDynamicActor *> *unk_988;
    INT unk_98c;
    INT unk_990;
    INT SkyStencilRef;                              // 0x994
    INT unk_998[NUM_RENDER_PRIORITIES];             // 0x998
    TList<FDynamicActor *> *unk_9dc[NUM_RENDER_PRIORITIES];  // 0x9dc
    TList<INT> *Translucent;                        // 0xa20: actors, or surfaces as -1 minus their index
    TList<FDynamicActor *> *TranslucentActors;      // 0xa24: those that drawing put aside
    TList<FDynamicActor *> *RainVolumes;            // 0xa28
};

#endif // CAMPAIGN_RENDER_SCENE_DRAWING_H
