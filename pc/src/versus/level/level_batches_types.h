// level_batches_types.h -- types for preparing the render lists of a level (Versus)
//
// Member names come from the script classes of the retail packages where they list the offset.
// Members this function does not touch are named by offset.
#ifndef VERSUS_LEVEL_LEVEL_BATCHES_TYPES_H
#define VERSUS_LEVEL_LEVEL_BATCHES_TYPES_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../object/cache_ids.h"
#include "../math/core_math.h"
#include "../core/containers.h"
#include "../core/array_add.h"
#include "../core/array_add_item.h"
#include "../static_mesh/static_mesh_records.h"
#include "../actor/actor_types.h"
#include "../render/render_streams.h"
#include "../actor/draw_type.h"
#include "../actor/info.h"

typedef unsigned int size_t;

enum { INDEX_NONE = -1 };

// Builds an element at the end of an array.
template <class T> inline void *operator new(size_t Size, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}

FPlane FGetHSV(BYTE H, BYTE S, BYTE V);

class UMaterial;
struct FDynamicActor;
struct FStaticMeshBatch;

class UStaticMesh {
public:
    BYTE unk_00[0x50];
    TArray<FStaticMeshSection> Sections;      // 0x50
    BYTE unk_5c[0xdc - 0x5c];
    TArray<FStaticMeshMaterial> Materials;    // 0xdc
    BYTE unk_e8[0x148 - 0xe8];
    UBOOL UseVertexColor;                     // 0x148

    UMaterial *GetSkin(AActor *Owner, INT Index);
};

class UEngine {
public:
    BYTE unk_00[0x40];
    UMaterial *DefaultMaterial;               // 0x40
};

extern UEngine *GEngine;

inline UMaterial *UStaticMesh::GetSkin(AActor *Owner, INT Index)
{
    UMaterial *Skin = Owner->GetSkin(Index);
    if (!Skin)
        Skin = Materials(Index).Material;
    if (!Skin)
        Skin = GEngine->DefaultMaterial;
    return Skin;
}

struct FLeaf {
    DWORD unk_00;
};

struct FZoneProperties {
    AZoneInfo *ZoneActor;
    BYTE unk_04[0x0c];
};

class UModel {
public:
    BYTE unk_00[0xbc];
    TArray<FLeaf> Leaves;                     // 0xbc
    BYTE unk_c8[0x114 - 0xc8];
    TArray<FZoneProperties> Zones;            // 0x114
};

// The engine packs its structures to four bytes.
#pragma pack(push, 4)

struct FVertexComponent;

class FStaticMeshBatchVertexStream : public FVertexStream {
public:
    FStaticMeshBatch *Batch;
    unsigned __int64 CacheId;
    INT Size;
    INT NumUVs;
    INT Stride;
    INT Revision;

    FStaticMeshBatchVertexStream(UMaterial *InMaterial);

    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual INT GetStride();
    virtual INT GetSize();
    virtual INT HintDynamic();
    virtual INT UseNPatches();
    virtual INT GetComponents(FVertexComponent *Components);
    virtual void GetStreamData(void *Dest);
    virtual void GetRawStreamData(void **Dest, INT FirstVertex);
};



class FStaticMeshBatchIndexBuffer : public FIndexBuffer {
public:
    FStaticMeshBatch *Batch;
    unsigned __int64 CacheId;
    DWORD Size;

    FStaticMeshBatchIndexBuffer()
    {
        CacheId = MakeCacheID(CID_RenderVertices);
        Size = 0;
    }

    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual INT GetSize();
    virtual void GetContents(void *Data);
};

struct FStaticMeshBatch {
    UMaterial *Material;
    UBOOL Sorted;
    TArray<FStaticMeshBatchElement> Elements;
    FStaticMeshBatchVertexStream Vertices;    // 0x14
    FStaticMeshBatchIndexBuffer Indices;      // 0x34

    FStaticMeshBatch(UMaterial *InMaterial, UBOOL InDisableSorting);
    INT AddElement(AActor *Actor, INT SectionIndex);
};

#pragma pack(pop)

class ULevel {
public:
    BYTE unk_00[0x2c];
    TArray<AActor *> Actors;                  // 0x2c
    BYTE unk_38[0x13c - 0x38];
    UModel *Model;                            // 0x13c
    BYTE unk_140[0x4a74 - 0x140];
    TArray<FStaticMeshBatch> StaticMeshBatches; // 0x4a74
    TArray<TArray<AActor *> > LeafActors;     // 0x4a80
    TArray<TArray<AActor *> > ZoneAntiPortals; // 0x4a8c
    BYTE unk_4a98[0x4ae0 - 0x4a98];
    UBOOL bRenderDataReady;                   // 0x4ae0

    AZoneInfo *GetLevelInfo() { return (AZoneInfo *)Actors(0); }
    AZoneInfo *GetZoneActor(INT iZone)
    {
        return iZone < Model->Zones.Num() && Model->Zones(iZone).ZoneActor
            ? Model->Zones(iZone).ZoneActor
            : GetLevelInfo();
    }
    void InitRenderData();
};

#endif
