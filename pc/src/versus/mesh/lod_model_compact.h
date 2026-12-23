// lod_model_compact.h -- one level of detail of a skeletal mesh for the compacting pass
// The class name comes from the shipped editor's class list. Member names are descriptive.
// Members named unk_<offset> hold data whose use is not identified.
#ifndef VERSUS_MESH_LOD_MODEL_COMPACT_H
#define VERSUS_MESH_LOD_MODEL_COMPACT_H

#include "../build.h"
#include "../../unreal_types.h"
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

#pragma pack(push, 4)
// Triangle corner indices with the identifier the renderer caches them under.
class FRawIndexBuffer {
public:
    virtual void VirtualSlot0();

    TArray<_WORD> Indices;
    unsigned __int64 CacheId;
    INT Revision;
};

// The loader comes first and the array second: converting a pointer to the whole into a pointer to
// the array tests it for null, which retail does at 0x1461a0 and 0x146290. FLazyLoader is an
// invented name.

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
    INT MaxInfluences;                                      // +0x104
    INT unk_108[2];
};

#pragma pack(pop)

typedef char FSkinSection_size[sizeof(FSkinSection) == 0x14 ? 1 : -1];
typedef char FStaticLODModel_size[sizeof(FStaticLODModel) == 0x110 ? 1 : -1];

#endif
