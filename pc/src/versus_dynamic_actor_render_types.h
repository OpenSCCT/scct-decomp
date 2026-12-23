// versus_dynamic_actor_render_types.h -- the classes that FDynamicActor::Render reads (Versus)
//
// Member names of script classes come from the retail script packages. Virtual functions that no
// symbol names are called after their slot.
#ifndef VERSUS_DYNAMIC_ACTOR_RENDER_TYPES_H
#define VERSUS_DYNAMIC_ACTOR_RENDER_TYPES_H

#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_names.h"
#include "versus_core_memory.h"
#include "versus_core_math.h"

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Num() const { return ArrayNum; }
    INT Add(INT Count, INT ElementSize);
    void Remove(INT Index, INT Count, INT ElementSize);
};

template <class T> class TArray : public FArray {
public:
    T &operator()(INT i) { return ((T *)Data)[i]; }
    void AddItem(const T &Item) { ((T *)Data)[FArray::Add(1, sizeof(T))] = Item; }
    void Remove(INT Index, INT Count = 1) { FArray::Remove(Index, Count, sizeof(T)); }
};

class AActor;
class UClass;
class FDynamicLight;
class FProjectorRenderInfo;
template <class T> struct TList;

typedef TList<FDynamicLight *> FDynamicLightList;
typedef TList<FProjectorRenderInfo *> FProjectorList;
struct FDynamicActor;
class FSceneNode;
struct FLevelSceneNode;

class UObject {
public:
    BYTE unk_04[0x24 - 4];
    UClass *Class;                                      // 0x24

    virtual void unk_v00();
    virtual void unk_v04();
    virtual void unk_v08();
    virtual void unk_v0c();
    virtual void unk_v10();
    virtual void unk_v14();
    virtual void unk_v18();
    virtual void unk_v1c();
    virtual void unk_v20();
    virtual void unk_v24();
    virtual void unk_v28();
    virtual void unk_v2c();
    virtual void unk_v30();
    virtual void unk_v34();
    virtual void unk_v38();
    virtual void unk_v3c();
    virtual void unk_v40();
    virtual void unk_v44();
    virtual void unk_v48();
    virtual void unk_v4c();
    virtual void unk_v50();
    virtual void unk_v54();

    UBOOL IsA_92b40(UClass *SomeBase) const;
};

class UClass : public UObject {
public:
    UClass *SuperField;                                 // 0x28
    BYTE unk_2c[0x10c - 0x2c];
    DWORD Prime;                                        // 0x10c
    DWORD PrimeProduct;                                 // 0x110
};

template <class T> T *Cast(UObject *Src);

class FRenderInterface {
public:
    BYTE unk_04[0x10 - 4];
    INT CurrentPass;                                    // 0x10

    virtual void unk_v00();
    virtual void unk_v04();
    virtual void unk_v08();
    virtual void unk_v0c();
    virtual void unk_v10();
    virtual void unk_v14();
    virtual void unk_v18();
    virtual void unk_v1c();
    virtual void unk_v20();
    virtual void unk_v24();
    virtual void unk_v28();
    virtual void unk_v2c();
    virtual void unk_v30();
    virtual void unk_v34();
    virtual void unk_v38();
    virtual void unk_v3c();
    virtual void unk_v40();
    virtual void unk_v44();
    virtual void unk_v48();
    virtual void unk_v4c();
    virtual void unk_v50();
    virtual void unk_v54();
    virtual void unk_v58();
    virtual void unk_v5c();
    virtual void unk_v60();
    virtual void unk_v64();
    virtual void unk_v68();
    virtual void unk_v6c();
    virtual void unk_v70();
    virtual void unk_v74();
    virtual void unk_v78();
    virtual void unk_v7c();
    virtual void unk_v80();
    virtual void unk_v84();
    virtual void unk_v88();
    virtual void unk_v8c();
    virtual void unk_v90();
    virtual void unk_v94();
    virtual void unk_v98();
    virtual void unk_v9c();
    virtual void unk_va0(BYTE Value);
};

class UMeshInstance : public UObject {
public:
    virtual void unk_v58();
    virtual void unk_v5c();
    virtual void unk_v60();
    virtual void unk_v64();
    virtual void unk_v68();
    virtual void unk_v6c();
    virtual void unk_v70();
    virtual void unk_v74();
    virtual void unk_v78();
    virtual void unk_v7c();
    virtual void unk_v80();
    virtual void unk_v84();
    virtual void unk_v88();
    virtual void unk_v8c();
    virtual void unk_v90();
    virtual void unk_v94();
    virtual void unk_v98();
    virtual void unk_v9c();
    virtual void unk_va0();
    virtual void unk_va4();
    virtual void unk_va8();
    virtual void unk_vac();
    virtual void unk_vb0();
    virtual void unk_vb4();
    virtual void unk_vb8();
    virtual void unk_vbc();
    virtual void unk_vc0();
    virtual void unk_vc4();
    virtual void unk_vc8();
    virtual void unk_vcc();
    virtual void unk_vd0();
    virtual void unk_vd4();
    virtual void unk_vd8();
    virtual void unk_vdc();
    virtual void unk_ve0();
    virtual void unk_ve4();
    virtual void unk_ve8();
    virtual void unk_vec();
    virtual void unk_vf0();
    virtual void unk_vf4();
    virtual void unk_vf8();
    virtual void unk_vfc();
    virtual void unk_v100();
    virtual void unk_v104();
    virtual void unk_v108();
    virtual void unk_v10c();
    virtual void Render(FDynamicActor *DynamicActor, FLevelSceneNode *SceneNode, void *Lights,
                        void *Projectors, FRenderInterface *RI);       // 0x110
};

class UMesh : public UObject {
public:
    UMeshInstance *MeshGetInstance(const AActor *InOwner);
};

class USkeletalMesh : public UMesh {
public:
    UBOOL SetAttachmentLocation(AActor *Parent, AActor *Child);

    static UClass PrivateStaticClass;
};

class UESoftBody : public UObject {
public:
    virtual void unk_v58();
    virtual void unk_v5c();
    virtual void unk_v60();
    virtual void unk_v64();
    virtual void unk_v68();
    virtual void unk_v6c();
    virtual void unk_v70();
    virtual void unk_v74();
    virtual void Render(FDynamicActor *DynamicActor, FLevelSceneNode *SceneNode, void *Lights,
                        void *Projectors, FRenderInterface *RI);       // 0x78
};

class ALevelInfo;

enum EDrawType {
    DT_Sprite = 1,
    DT_Mesh = 2,
    DT_Brush = 3,
    DT_StaticMesh = 8,
    DT_Rain = 9,
    DT_Particle = 10,
    DT_SoftBody = 13
};

class AActor : public UObject {
public:
    BYTE unk_28[0x100 - 0x28];
    UObject *StaticMesh;                                // 0x100
    BYTE unk_104[0x12c - 0x104];
    FDynamicActor *DynamicActor;                        // 0x12c
    void *DynamicLight;                                 // 0x130
    INT RenderRevision;                                 // 0x134
    BYTE unk_138[0x164 - 0x138];
    UObject *LightBeamMesh;                             // 0x164
    BYTE unk_168[0x170 - 0x168];
    FLOAT HeatOpacity;                                  // 0x170
    BYTE unk_174[0x180 - 0x174];
    FLOAT EMFOpacity;                                   // 0x180
    BYTE unk_184[0x1a0 - 0x184];
    ALevelInfo *Level;                                  // 0x1a0
    class ULevel *XLevel;                               // 0x1a4
    BYTE unk_1a8[0x1bc - 0x1a8];
    UMesh *Mesh;                                        // 0x1bc
    FLOAT LastRenderTime;                               // 0x1c0
    TArray<INT> RenderLeaves;                           // 0x1c4
    BYTE unk_1d0[0x204 - 0x1d0];
    TArray<AActor *> Attached;                          // 0x204
    BYTE unk_210[0x228 - 0x210];
    UObject *Texture;                                   // 0x228
    BYTE unk_22c[0x238 - 0x22c];
    class UModel *Brush;                                // 0x238
    BYTE unk_23c[0x250 - 0x23c];
    INT unk_250;                                        // 0x250
    BYTE unk_254[0x2b8 - 0x254];
    FName AttachmentBone;                               // 0x2b8
    BYTE unk_2bc[0x2d9 - 0x2bc];
    BYTE DrawType;                                      // 0x2d9
    BYTE unk_2da[0x2e8 - 0x2da];
    BITFIELD unk_2e8_b0 : 15;                           // 0x2e8
    BITFIELD bDeleteMe : 1;
    BITFIELD unk_2e8_b16 : 16;
    BITFIELD unk_2ec_b0 : 17;                           // 0x2ec
    BITFIELD UsesLightBeam : 1;
    BITFIELD unk_2ec_b18 : 11;
    BITFIELD bIgnoreEchelonLighting : 1;
    BITFIELD bIgnoreDynamicEchelonLighting : 1;
    BITFIELD bHurtEntry : 1;
    BYTE unk_2f0[0x2f8 - 0x2f0];

    void UpdateRenderLeaves();                          // 0x90e60
    void Invalidate();                                  // 0x90de0
    FDynamicActor *GetDynamicActor();                   // 0x90c90
};

class ALevelInfo : public AActor {
public:
    BYTE unk_2f8[0x3b0 - 0x2f8];
    FLOAT TimeSeconds;                                  // 0x3b0
};

class APawn : public AActor {
public:
    BYTE unk_2f8[0x4a3 - 0x2f8];
    BYTE SelfIllumFactor;                               // 0x4a3

    static UClass PrivateStaticClass;
};

class APlayerController : public AActor {
public:
    BYTE unk_2f8[0x4fc - 0x2f8];
    INT RendMap;                                        // 0x4fc
};

struct FLeafRef {
    unsigned short Index;
    unsigned short unk_2;
};

class UModel : public UObject {
public:
    BYTE unk_28[0xbc - 0x28];
    FLeafRef *Leaves;                                   // 0xbc

    // Draws the outline of a brush. Only the editor has a body for it.
    void Render(FDynamicActor *DynamicActor, FLevelSceneNode *SceneNode, FRenderInterface *RI) {}
};

class ABrush : public AActor {
public:
    static UClass PrivateStaticClass;
};

class AEmitter : public AActor {
public:
    void Render(FDynamicActor *DynamicActor, FSceneNode *SceneNode, void *Lights,
                FRenderInterface *RI);                  // 0xaef70

    static UClass PrivateStaticClass;
};

class AERainVolume : public AActor {
public:
    static UClass PrivateStaticClass;
};

class AESoftBodyActor : public AActor {
public:
    UESoftBody *SoftBody;                               // 0x2f8
};

// What a click finds: each drawn thing pushes one of these while the viewport tests for hits.
struct HHitProxy {
    INT Size;
    HHitProxy *Parent;

    virtual const TCHAR *GetName() const;
};

struct HActor : public HHitProxy {
    AActor *Actor;

    HActor(AActor *InActor) : Actor(InActor) { Size = sizeof(HActor); }
    virtual const TCHAR *GetName() const;
};

class URenderDevice {
public:
    virtual void unk_v00();
    virtual void unk_v04();
    virtual void unk_v08();
    virtual void unk_v0c();
    virtual void unk_v10();
    virtual void PushHit(const BYTE *Data, INT Count);  // 0x14
    virtual void PopHit(INT Count, UBOOL Force);        // 0x18
};

class UViewport : public UObject {
public:
    BYTE unk_28[0x30 - 0x28];
    APlayerController *Actor;                           // 0x30
    BYTE unk_34[0x140 - 0x34];
    URenderDevice *RenDev;                              // 0x140
    BYTE unk_144[0x154 - 0x144];
    UBOOL HitTesting;                                   // 0x154
    BYTE unk_158[0x168 - 0x158];
    TArray<INT> HitSizes;                               // 0x168

    UBOOL IsHitTesting() const { return HitTesting; }
    void PushHit(const HHitProxy &Hit, INT Size)
    {
        HitSizes.AddItem(Size);
        RenDev->PushHit((const BYTE *)&Hit, Size);
    }
    void PopHit(UBOOL Force)
    {
        INT Size = HitSizes(HitSizes.Num() - 1);
        HitSizes.Remove(HitSizes.Num() - 1);
        RenDev->PopHit(Size, Force);
    }
};

class FSceneNode {
public:
    UViewport *Viewport;                                // 0x4

    virtual void unk_v00();
    virtual void unk_v04();
    virtual void unk_v08();
    virtual void unk_v0c();
    virtual void unk_v10();
    virtual void unk_v14();
    virtual void unk_v18();
    virtual void unk_v1c();
    virtual void unk_v20();
    virtual void unk_v24();
    virtual UBOOL FilterActor(AActor *Actor);           // 0x28
    virtual UBOOL unk_v2c(AActor *Actor);
};

struct FLevelSceneNode : public FSceneNode {
};

void *operator new(unsigned int Size, FMemStack &Mem, INT Count, INT Align);

inline void *operator new(unsigned int Size, FMemStack &Mem)
{
    return operator new(Size, Mem, 1, 8);
}

// A list of actors to draw later.
struct FDynamicActorNode {
    FDynamicActor *DynamicActor;
    FDynamicActorNode *Next;

    FDynamicActorNode(FDynamicActor *InDynamicActor, FDynamicActorNode *InNext)
        : DynamicActor(InDynamicActor), Next(InNext)
    {
    }
};

// What the renderer keeps for one actor between frames.
struct FDynamicActor {
    AActor *Actor;
    INT Revision;
    BYTE unk_8[0x90 - 8];
    FBox BoundingBox;                                   // 0x90
    BYTE unk_a8[0xc0 - 0xa8];
    INT unk_c0;
    INT unk_c4;
    INT unk_c8;
    FBox unk_cc;                                        // 0xcc
    INT unk_e4;
    void *Lights;                                       // 0xe8
    INT unk_ec;
    void *SectionLights;                                // 0xf0
    void *Projectors;                                   // 0xf4

    FDynamicActor(AActor *InActor);                     // 0x114ad0
    void Render(FLevelSceneNode *SceneNode, FDynamicLightList *InLights, FProjectorList *InProjectors,
                FRenderInterface *RI, INT Pass, FDynamicActorNode **PostRender);
};

UBOOL ActorRequiresSorting(AActor *Actor);
void RenderStaticMesh(FDynamicActor *DynamicActor, FLevelSceneNode *SceneNode,
                      FDynamicLightList *Lights, FProjectorList *Projectors,
                      FRenderInterface *RI);
void RenderSprite(AActor *Actor, FSceneNode *SceneNode, FRenderInterface *RI);
void DrawRainVolume(AActor *Actor, FLevelSceneNode *SceneNode, FRenderInterface *RI);

#endif
