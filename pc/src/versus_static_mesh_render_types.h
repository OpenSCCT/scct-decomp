// versus_static_mesh_render_types.h -- what drawing a static mesh actor touches
//
// Actor members carry their script names. The names of the native mesh, batch and scene members
// are descriptive; the sibling headers versus_actor_render_layout.h and versus_dynamic_actor.h
// use the same ones. Members named unk_<offset> cover ranges these functions do not touch.
#ifndef VERSUS_STATIC_MESH_RENDER_TYPES_H
#define VERSUS_STATIC_MESH_RENDER_TYPES_H

#include "versus_static_mesh_arrays.h"
#include "versus_mem_stack.h"
#include "versus_scene_list.h"

struct FLevelSceneNode;

typedef unsigned __int64 QWORD;

// The engine packs its structures to four bytes.
#pragma pack(push, 4)

enum { INDEX_NONE = -1 };

template <class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FLOAT SizeSquared() const { return X * X + Y * Y + Z * Z; }
};
extern const FVector *GMath_Zero;

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : FVector(InX, InY, InZ), W(InW) {}
    FPlane(const FVector &V, FLOAT InW) : FVector(V), W(InW) {}
    FPlane(const FVector &V) : FVector(V), W(0.f) {}
    FPlane operator-(const FPlane &V) const
    {
        return FPlane(X - V.X, Y - V.Y, Z - V.Z, W - V.W);
    }
};

struct FSphere : public FPlane {
    FSphere() {}
    FSphere(const FVector &V, FLOAT InW) : FPlane(V, InW) {}
};

struct FMatrix {
    FLOAT M[4][4];

    FPlane TransformFPlane(const FPlane &P) const;              // 0x4fe60
    FVector TransformFVector(const FVector &V) const
    {
        FVector Result;
        Result = TransformFPlane(FPlane(V.X, V.Y, V.Z, 1.f));
        return Result;
    }
};

struct FColor {
    BYTE B, G, R, A;

    FColor() {}
    FColor(BYTE InR, BYTE InG, BYTE InB, BYTE InA) : B(InB), G(InG), R(InR), A(InA) {}
};

#include "versus_projector_render_info.h"
#include "versus_projector_primitives.h"

class UObject {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();

    BYTE unk_4[0x28 - 0x4];
};

class UMaterial : public UObject {
public:
    virtual UBOOL RequiresSorting();                            // +0x70
    virtual void VirtualSlot29();
    virtual BYTE RequiredUVStreams();                           // +0x78
};

class UEngine : public UObject {
public:
    BYTE unk_28[0x40 - 0x28];
    UMaterial *DefaultMaterial;                                 // 0x40
};
extern UEngine *GEngine;

class FVertexStream {
public:
    virtual void VirtualSlot0();
};

class FIndexBuffer {
public:
    virtual QWORD GetCacheId() = 0;
    virtual INT GetRevision() = 0;
    virtual INT GetSize() = 0;
    virtual void GetContents(void *Data) = 0;
};

struct FStaticMeshVertex {
    FVector Position;
    FVector Normal;
};

struct FStaticMeshUV {
    FLOAT U, V;
};

class FStaticMeshVertexStream : public FVertexStream {
public:
    TArray<FStaticMeshVertex> Vertices;                         // 0x04
    BYTE unk_10[0x1c - 0x10];
};

class FStaticMeshColorStream : public FVertexStream {
public:
    TArray<FColor> Colors;                                      // 0x04
    BYTE unk_10[0x1c - 0x10];
};

class FStaticMeshUVStream : public FVertexStream {
public:
    TArray<FStaticMeshUV> UVs;                                  // 0x04
    BYTE unk_10[0x20 - 0x10];
};

class FStaticMeshIndexBuffer : public FIndexBuffer {
public:
    TArray<_WORD> Indices;                                      // 0x04
    BYTE unk_10[0x1c - 0x10];

    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual INT GetSize();
    virtual void GetContents(void *Data);
};

class FStaticMeshBatchIndexBuffer : public FIndexBuffer {
public:
    TArray<_WORD> Indices;                                      // 0x04
    INT unk_10;

    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual INT GetSize();
    virtual void GetContents(void *Data);
};

struct FStaticMeshSection {
    INT unk_0;
    UBOOL IsStrip;                                              // 0x04
    _WORD FirstIndex;                                           // 0x08
    _WORD MinVertexIndex;                                       // 0x0a
    _WORD MaxVertexIndex;                                       // 0x0c
    _WORD NumTriangles;                                         // 0x0e
    _WORD NumPrimitives;                                        // 0x10
};

struct FStaticMeshMaterial {
    UMaterial *Material;
    INT unk_4;
    INT unk_8;
};

class AActor;

class UStaticMesh : public UObject {
public:
    BYTE unk_28[0x50 - 0x28];
    TArray<FStaticMeshSection> Sections;                        // 0x50
    FStaticMeshVertexStream VertexStream;                       // 0x5c
    FStaticMeshColorStream ColorStream;                         // 0x78
    FStaticMeshColorStream AlphaStream;                         // 0x94
    TArray<FStaticMeshUVStream> UVStreams;                      // 0xb0
    INT unk_bc;
    FStaticMeshIndexBuffer IndexBuffer;                         // 0xc0
    TArray<FStaticMeshMaterial> Materials;                      // 0xdc
    BYTE unk_e8[0x148 - 0xe8];
    UBOOL UseVertexColor;                                       // 0x148

    UMaterial *GetSkin(AActor *Owner, INT SectionIndex);
};

class UStaticMeshInstance : public UObject {
public:
    TArray<FStaticMeshLightInfo> Lights;                        // 0x28
    FStaticMeshColorStream ColorStream;                         // 0x34
};

// The render data of a light.
class FDynamicLight {
public:
    AActor *Actor;
    INT Revision;
    BYTE unk_8[0x34 - 0x8];
    BITFIELD Dynamic : 1;                                       // 0x34
    BITFIELD Changed : 1;

    // Neither accessor name here or in UViewport is recorded anywhere; both are descriptive.
    UBOOL IsDynamic() const { return Dynamic || Changed; }
};

struct FStaticMeshBatchIndex {
    INT BatchIndex;
    INT ElementIndex;
};

class ALevelInfo;
class ULevel;

class AActor : public UObject {
public:
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual UMaterial *GetSkin(INT Index);                      // +0x98
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual void VirtualSlot74();
    virtual AActor *VirtualSlot75();                            // +0x12c

    AActor *GetLightingActor()                                  // 0x86200
    {
        return bUseLightingFromBase && Base ? Base->GetLightingActor() : this;
    }
    FDynamicLight *GetLightRenderData();                        // 0x90cf0

    BYTE unk_28[0x100 - 0x28];
    UStaticMesh *StaticMesh;                                    // 0x100
    AActor *Owner;                                              // 0x104
    AActor *Base;                                               // 0x108
    BYTE unk_10c[0x138 - 0x10c];
    TArray<FStaticMeshBatchIndex> StaticSectionBatches;         // 0x138
    BYTE unk_144[0x170 - 0x144];
    FLOAT HeatOpacity;                                          // 0x170
    FLOAT HeatRadius;
    FLOAT HeatIntensity;                                        // 0x178
    FLOAT EMFIntensity;                                         // 0x17c
    FLOAT EMFOpacity;                                           // 0x180
    BYTE unk_184[0x1a0 - 0x184];
    ALevelInfo *Level;                                          // 0x1a0
    BYTE unk_1a4[0x210 - 0x1a4];
    TArray<FProjectorRenderInfo *> Projectors;                  // 0x210
    TArray<FStaticProjectorInfo *> StaticMeshProjectors;        // 0x21c
    UMaterial *Texture;                                         // 0x228
    UStaticMeshInstance *StaticMeshInstance;                    // 0x22c
    BYTE unk_230[0x2e8 - 0x230];
    BITFIELD unk_2e8_0 : 2;                                     // 0x2e8
    BITFIELD bSpecialLit : 1;
    BITFIELD unk_2e8_3 : 7;
    BITFIELD bSideFadeEffect : 1;
    BITFIELD unk_2e8_11 : 21;
    BITFIELD unk_2ec_0 : 16;                                    // 0x2ec
    BITFIELD bEMFIsOn : 1;
    BITFIELD unk_2ec_17 : 7;
    BITFIELD bUnlit : 1;
    BITFIELD unk_2ec_25 : 2;
    BITFIELD bStaticLighting : 1;
    BITFIELD bUseLightingFromBase : 1;
    BITFIELD unk_2ec_29 : 3;
    BYTE unk_2f0[0x2f8 - 0x2f0];
};

class APlayerController : public AActor {
public:
    BYTE unk_2f8[0x4fc - 0x2f8];
    INT RendMap;                                                // 0x4fc
};

class ALevelInfo : public AActor {
public:
    BYTE unk_2f8[0x3b0 - 0x2f8];
    FLOAT TimeSeconds;                                          // 0x3b0
};

class UViewport : public UObject {
public:
    BYTE unk_28[0x30 - 0x28];
    APlayerController *Actor;                                   // 0x30

    UBOOL IsLit() const { return Actor && Actor->RendMap == 5; }
};

// Sections of the same material are drawn from shared vertex and index buffers.
struct FStaticMeshBatchElement {
    INT unk_0;
    INT unk_4;
    INT FirstIndex;                                             // 0x08
    INT NumPrimitives;                                          // 0x0c
    _WORD MinVertexIndex;                                       // 0x10
    _WORD MaxVertexIndex;                                       // 0x12
};

struct FStaticMeshBatch {
    INT unk_0;
    INT unk_4;
    TArray<FStaticMeshBatchElement> Elements;                   // 0x08
    FStaticMeshUVStream VertexStream;                           // 0x14
    FStaticMeshBatchIndexBuffer IndexBuffer;                    // 0x34
};

class ULevel : public UObject {
public:
    BYTE unk_28[0x4a74 - 0x28];
    TArray<FStaticMeshBatch> StaticMeshBatches;                 // 0x4a74
};

struct FLevelSceneNode {
public:
    virtual void VirtualSlot0();

    UMaterial *GetProjectorMaterial(FProjectorRenderInfo *Info, UMaterial *BaseMaterial); // 0xc5360

    UViewport *Viewport;                                        // 0x04
    BYTE unk_8[0x194 - 0x8];
    FVector ViewOrigin;                                         // 0x194
    BYTE unk_1a0[0x1b8 - 0x1a0];
    FLOAT Determinant;                                          // 0x1b8
    ULevel *Level;                                              // 0x1bc
};

// The render data of an actor.
struct FDynamicActor {
    AActor *Actor;                                              // 0x00
    INT Revision;
    FLOAT Determinant;                                          // 0x08
    INT unk_c;
    FMatrix LocalToWorld;                                       // 0x10
    FMatrix WorldToLocal;                                       // 0x50
    BYTE unk_90[0xa8 - 0x90];
    FSphere BoundingSphere;                                     // 0xa8
    FColor AmbientColor;                                        // 0xb8
};

// Triangles of one section, sorted back to front from a view point.
class FSortedIndexBuffer : public FIndexBuffer {
public:
    UStaticMesh *StaticMesh;                                    // 0x04
    INT SectionIndex;                                           // 0x08
    FVector ViewOrigin;                                         // 0x0c
    BYTE unk_18[0x28 - 0x18];
    _WORD BaseVertexIndex;                                      // 0x28
    UBOOL ReverseOrder;                                         // 0x2c
    QWORD CacheId;                                              // 0x30

    FSortedIndexBuffer(UStaticMesh *InStaticMesh, INT InSectionIndex, FVector InViewOrigin,
                       _WORD InBaseVertexIndex, UBOOL InReverseOrder)
        : StaticMesh(InStaticMesh), SectionIndex(InSectionIndex), ViewOrigin(InViewOrigin),
          BaseVertexIndex(InBaseVertexIndex), ReverseOrder(InReverseOrder)
    {
    }

    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual INT GetSize();
    virtual void GetContents(void *Data);
};

class FRenderInterface;

class FRenderInterfaceTarget {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void SetLight(FRenderInterface *RI, INT Index, FDynamicLight *Light);
    virtual void SetAmbientLight(FRenderInterface *RI, FColor Color);
    virtual void EnableLighting(FRenderInterface *RI, UBOOL Dynamic, UBOOL Static, UBOOL Modulate,
                                UBOOL LightingOnly, FSphere LightSphere);
    virtual void SetTransform(FRenderInterface *RI, INT Type, const FMatrix &Matrix);
    virtual void SetVertexStreams(FRenderInterface *RI, INT Shader, FVertexStream **Streams,
                                  INT NumStreams);
    virtual INT SetDynamicStream(FRenderInterface *RI, INT Index, FVertexStream *Stream);
    virtual void SetMaterial(FRenderInterface *RI, UMaterial *Material, INT Flags);
};

class FRenderInterface {
public:
    virtual void PushState();                                   // +0x00
    virtual void PopState();                                    // +0x04
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void SetCullMode(INT Mode);                         // +0x1c
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void SetProjectorMaterial(UMaterial *Material, INT Flags);          // +0x34
    virtual void SetHeatMaterial(INT Flags, UBOOL bSideFade, FLOAT Intensity);  // +0x38
    virtual void SetHeatOpacity(FLOAT Opacity);                                 // +0x3c
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void SetEMFMaterial(BYTE bIsOn, FLOAT Intensity, BYTE PawnState);   // +0x48
    virtual void SetEMFOpacity(BYTE bIsOn, FLOAT Opacity, BYTE PawnState);      // +0x4c
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void SetZBias(INT ZBias);                           // +0x58
    virtual void SetIndexBuffer(FIndexBuffer *IndexBuffer, INT BaseVertexIndex); // +0x5c
    virtual INT SetDynamicIndexBuffer(FIndexBuffer *IndexBuffer, INT BaseVertexIndex); // +0x60
    virtual void DrawPrimitive(INT Type, INT FirstIndex, INT NumPrimitives, INT MinIndex,
                               INT MaxIndex);                   // +0x64

    BYTE unk_4[0xc - 0x4];
    BYTE bDynamicLighting;                                      // 0x0c
    INT CurrentPass;                                            // 0x10
    FRenderInterfaceTarget *Target;                             // 0x14

    void EnableLighting(UBOOL Dynamic, UBOOL Static, UBOOL Modulate, UBOOL LightingOnly,
                        FSphere LightSphere)
    {
        Target->EnableLighting(this, Dynamic, Static, Modulate, LightingOnly, LightSphere);
    }
    void SetLight(INT Index, FDynamicLight *Light) { Target->SetLight(this, Index, Light); }
    void SetAmbientLight(FColor Color) { Target->SetAmbientLight(this, Color); }
    void SetTransform(INT Type, const FMatrix &Matrix) { Target->SetTransform(this, Type, Matrix); }
    void SetVertexStreams(INT Shader, FVertexStream **Streams, INT NumStreams)
    {
        Target->SetVertexStreams(this, Shader, Streams, NumStreams);
    }
    void SetMaterial(UMaterial *Material, INT Flags = 0)
    {
        Target->SetMaterial(this, Material, Flags);
    }
};

void UpdateStaticMeshLighting(UStaticMesh *StaticMesh, UStaticMeshInstance *Instance,
                              FDynamicActor *DynamicActor);     // 0x14ca50
void RenderSortedStaticMeshSection(FLevelSceneNode *SceneNode, FDynamicActor *DynamicActor,
                                   UStaticMesh *StaticMesh, INT SectionIndex, UMaterial *Material,
                                   FRenderInterface *RI);       // 0x14cdd0

#pragma pack(pop)

#endif
