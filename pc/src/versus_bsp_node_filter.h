// versus_bsp_node_filter.h -- the types that the walk over the nodes of a level reads, on top of
// versus_actor_render_layout.h. Script member names come from the retail packages. The other names
// follow versus_level_render_state.h, versus_poly.h and versus_zone_visibility.h.
#ifndef VERSUS_BSP_NODE_FILTER_H
#define VERSUS_BSP_NODE_FILTER_H

#include "versus_actor_render_layout.h"
#include "versus_integer_types.h"

enum { DEFAULT_ALIGNMENT = 8 };

void *operator new(unsigned int Size, FMemStack &Mem, INT Count, INT Align);
void appMemcpy(void *Dest, const void *Src, INT Count);

template <class T> __declspec(noinline) T *New(FMemStack &Mem, INT Count, INT Align)
{
    return (T *)Mem.PushBytes(Count * sizeof(T), Align);
}

class FPoly {
public:
    enum { MAX_VERTICES = 16 };

    FVector Base;
    FVector Normal;
    FVector Vertex[MAX_VERTICES];
    DWORD PolyFlags;
    DWORD unk_dc;
    _WORD NumVertices;

    void Reverse();
    FLOAT Area();
};

// The planes that bound what is seen through a chain of portals.
class FConvexVolume {
public:
    FPlane BoundingPlanes[32];
    INT NumPlanes;

    BYTE SphereCheck(const FSphere &Sphere) const;
    FPoly ClipPolygon(FPoly Polygon) const;
};

struct FZoneVisibility {
    TList<FConvexVolume *> *Portals;
    TList<FConvexVolume *> *AntiPortals;

    UBOOL FilterSphere(const FSphere &Sphere) const;
};

class UMaterial : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual UBOOL VirtualSlot28();
};

// Bits of FBspSurf::PolyFlags. The names say what this walk does with them.
enum EPolyFlags {
    PF_Invisible = 0x00000001,
    PF_FakeBackdrop = 0x00000080,
    PF_TwoSided = 0x00000100,
    PF_Portal = 0x04000000,
    PF_AntiPortal = 0x08000000,
    PF_Mirrored = 0x20000000
};

struct FBspSurf {
    BYTE unk_0[0x10];
    UMaterial *Material;
    DWORD PolyFlags;
    BYTE unk_18[0x20 - 0x18];
    FPoly *Polygon;
    BYTE unk_24[0x2c - 0x24];
};

struct FBspNode {
    FPlane Plane;
    FSphere Sphere;
    BYTE unk_20[0x2c - 0x20];
    INT iSurf;
    INT iBack;
    INT iFront;
    INT iPlane;
    BYTE unk_3c[0x50 - 0x3c];
    SWORD iSection;
    SWORD iSectionVertex;
    BYTE unk_54[4];
    BYTE iZone[2];
    BYTE NumVertices;
    BYTE unk_5b;
};

struct FBspSection {
    BYTE unk_0[0x1c];
    INT NumNodes;
    BYTE unk_20[0x38 - 0x20];
};

class AZoneInfo : public AActor {
public:
    AActor *SkyZone;
    BYTE unk_2fc[0x330 - 0x2fc];
    BITFIELD bLonelyZone : 1;
    TArray<AZoneInfo *> ManualExcludes;
};

struct FZoneProperties {
    AZoneInfo *ZoneActor;
    BYTE unk_4[0x10 - 4];
};

class UModel : public UPrimitive {
public:
    BYTE unk_28[0x54 - 0x28];
    TArray<FBspNode> Nodes;
    BYTE unk_60[0x94 - 0x60];
    TArray<FBspSurf> Surfs;
    BYTE unk_a0[0xd4 - 0xa0];
    TArray<FBspSection> Sections;
    BYTE unk_e0[0x114 - 0xe0];
    TArray<FZoneProperties> Zones;
};

// The scene behind a sky surface and the one behind a mirror.
class FSkySceneNode : public FLevelSceneNode {
public:
    FSkySceneNode(FLevelSceneNode *InParent, INT InZone);
};

class FMirrorSceneNode : public FLevelSceneNode {
public:
    INT iSurf;

    FMirrorSceneNode(FLevelSceneNode *InParent, const FPlane &MirrorPlane, INT InViewZone,
        INT InSurf);
};

class FSpotShadowLight;
struct FLevelRenderState;

// The nodes of one section that are drawn together.
class FBspNodeList {
public:
    UModel *Model;
    INT iSection;
    INT NumNodes;
    INT NumTriangles;
    INT *Nodes;

    FBspNodeList(UModel *InModel, INT InSection);
    void AddNode(INT iNode);
};

class FBspDrawList : public FBspNodeList {
public:
    DWORD StencilRef;

    FBspDrawList(UModel *InModel, INT InSection, DWORD InStencilRef)
        : FBspNodeList(InModel, InSection), StencilRef(InStencilRef) {}
    void AddLitNode(INT iNode, FDynamicLight **Lights, INT NumLights,
        class FProjectorRenderInfo **Projectors, INT NumProjectors, FLevelSceneNode *SceneNode);
};

struct FTranslucentElement {
    UBOOL bIsBsp;
    INT iNode;
    FDynamicLight **Lights;
    INT NumLights;
    FProjectorRenderInfo **Projectors;
    INT NumProjectors;
};

// The static mesh batches that one scene draws.
struct FStaticMeshBatchList {
    ULevel *Level;
    DWORD *unk_4;
    DWORD *unk_8;
    DWORD *unk_c;
    INT unk_10;
};

struct FLevelRenderState {
    FLevelSceneNode *SceneNode;
    class FRenderInterface *RI;
    ULevel *Level;
    UModel *Model;
    BYTE unk_10[0x24 - 0x10];
    FZoneVisibility Zones[64];
    TList<INT> *VisibleZones;
    QWORD ZoneMask;
    BYTE *SurfBits;
    TList<FLevelSceneNode *> *ChildScenes;
    FDynamicLight ***LeafLights;
    FProjectorRenderInfo ***LeafProjectors;
    DWORD *LeafFlags;
    TList<FDynamicActor *> *Actors;
    TList<FDynamicActor *> *RegularActors;
    TList<FDynamicActor *> *LightFriendlyActors;
    TList<FDynamicActor *> *StaticActors;
    TList<FTranslucentElement> *Translucent;
    TList<FDynamicActor *> *PostActors;
    TList<FDynamicActor *> *GlassActors;
    TList<FDynamicActor *> *AdditionalActors;
    TList<FDynamicActor *> *FadedActors;
    TList<FDynamicActor *> *LightBeamActors;
    FStaticMeshBatchList Batches;
    FBspDrawList **SectionDrawLists;
    TList<INT> *SectionList;
    TList<FDynamicLight *> **SectionProjectors;
    FDynamicLightList **SectionLights;
    TList<FBspDrawList *> *StencilDrawLists;
    DWORD SkyStencilRef;
};

FConvexVolume *BuildPortalVolume(FLevelRenderState *State, FPoly *Poly, UBOOL bUseFog);
void AddAntiPortals(FLevelRenderState *State, INT iZone);
void AddSectionLight(FDynamicLight *Light, FBspNode *Node, FLevelRenderState *State);
void AddSectionProjector(FBspNode *Node, FLevelRenderState *State, FSpotShadowLight *Light);

#endif
