// lod_model_streams.h -- one level of detail of a skeletal mesh and its render streams
// The class name comes from the shipped editor's class list. Member names are descriptive.
// Members named unk_<offset> hold data whose use is not identified.
#ifndef VERSUS_MESH_LOD_MODEL_STREAMS_H
#define VERSUS_MESH_LOD_MODEL_STREAMS_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/app_memzero.h"
#include "../core/memory_allocator.h"
#include "../math/core_math.h"
#include "../core/mesh_records.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_empty_all.h"
#include "../core/array_destroy.h"
#include "../core/array_remove.h"
#include "../core/array_add_item.h"
#include "../core/lazy_array.h"
#include "skeletal_mesh_records.h"
#include "lod_mesh_records.h"

template <class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }
template <class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }

#pragma pack(push, 4)
// Triangle corner indices with the identifier the renderer caches them under.
class FRawIndexBuffer {
public:
    virtual void VirtualSlot0();

    TArray<_WORD> Indices;
    unsigned __int64 CacheId;
    INT Revision;
};

struct FVertexInfluence {
    FLOAT Weight;
    _WORD PointIndex, BoneIndex;
};

struct FStaticLODModel {
    TArray<DWORD> SkinningStream;
    TArray<FSkinPoint> SkinPoints;                          // +0x0c
    INT NumVertices;                                        // +0x18
    TArray<FSkinSection> Sections;                          // +0x1c
    TArray<FSkinSection> unk_28;
    FRawIndexBuffer IndexBuffer;                            // +0x34
    FRawIndexBuffer unk_50;
    BYTE unk_6c[0x98 - 0x6c];
    TLazyArray<FVertexInfluence> Influences;                // +0x98
    TLazyArray<FMeshWedge> Wedges;                          // +0xb0
    TLazyArray<FMeshFace> Faces;                            // +0xc8
    TLazyArray<FVector> Points;                             // +0xe0
    INT unk_f8[2];
    INT NumSharedWedges;                                    // +0x100
    INT unk_104[3];
};

class USkeletalMesh {
public:
    BYTE unk_0[0xf4];
    TLazyArray<FVector> Points;                             // +0xf4
    BYTE unk_10c[0x124 - 0x10c];
    TLazyArray<FMeshWedge> Wedges;                          // +0x124
    TLazyArray<FMeshTriangle> Triangles;                    // +0x13c
    TLazyArray<FVertexInfluence> Influences;                // +0x154
    TLazyArray<_WORD> unk_16c;
    TLazyArray<_WORD> unk_184;
    TArray<FMeshBone> RefSkeleton;                          // +0x19c
};

#pragma pack(pop)

typedef char USkeletalMesh_size[sizeof(USkeletalMesh) == 0x1a8 ? 1 : -1];
typedef char FSkinSection_size[sizeof(FSkinSection) == 0x14 ? 1 : -1];
typedef char FStaticLODModel_size[sizeof(FStaticLODModel) == 0x110 ? 1 : -1];

void PackPointNormals(FStaticLODModel *Model);              // 0x1448f0
void BuildSkinningStreams(FStaticLODModel *Model, USkeletalMesh *Mesh);

#endif
