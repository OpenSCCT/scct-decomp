// skeletal_mesh_lod_generation.h -- the raw lists of a skeletal mesh and one level of detail
// The class names come from the shipped editor's class list. Member names are descriptive. Members
// named unk_<offset> hold data whose use is not identified.
#ifndef VERSUS_MESH_SKELETAL_MESH_LOD_GENERATION_H
#define VERSUS_MESH_SKELETAL_MESH_LOD_GENERATION_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../math/core_math.h"
#include "../core/mesh_records.h"
#include "../core/containers.h"
#include "../core/array_add.h"
#include "../core/array_empty_all.h"
#include "../core/array_remove.h"
#include "../core/array_add_item.h"
#include "../core/lazy_array.h"
#include "skeletal_mesh_records.h"
#include "lod_mesh_records.h"

template <class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }
template <class T> T Max(const T A, const T B);
template <class T> inline T Clamp(const T X, const T Low, const T High)
{
    return X < Low ? Low : X > High ? High : X;
}
INT appRound(FLOAT Value);                                  // 0xf4d0

// FAKEMATCH: the original is FArray::Add (0x44e0). Retail calls it at every site of 0x1443e0
// but one, where the link expanded it: this name stands for that one.
inline INT AddExpanded(FArray &Array, INT Count, INT ElementSize)
{
    INT Index = Array.ArrayNum;
    if ((Array.ArrayNum += Count) > Array.ArrayMax) {
        Array.ArrayMax = Array.ArrayNum + 3 * Array.ArrayNum / 8 + 32;
        if (!Array.Data)
            Array.Data = GMalloc->Malloc(Array.ArrayMax * ElementSize, L"FArray::Add");
        else
            Array.Data = GMalloc->Realloc(Array.Data, Array.ArrayMax * ElementSize, L"FArray");
    }
    return Index;
}

// Constructs a new element at the end of an array.
template <class T> inline void *operator new(unsigned Size, TArray<T> &Array)
{
    return &Array(Array.Add());
}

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
    FStaticLODModel();                                      // 0xc21f0
    ~FStaticLODModel();                                     // 0xa60a0
    void Clear();                                           // 0x144240

    TArray<DWORD> SkinningStream;
    TArray<FSkinPoint> SkinPoints;                          // +0x0c
    INT NumVertices;                                        // +0x18
    TArray<FSkinSection> Sections;                          // +0x1c
    TArray<FSkinSection> unk_28;
    FRawIndexBuffer IndexBuffer;                            // +0x34
    FRawIndexBuffer unk_50;
    BYTE unk_6c[0x8c - 0x6c];
    FArray unk_8c;
    TLazyArray<FVertexInfluence> Influences;                // +0x98
    TLazyArray<FMeshWedge> Wedges;                          // +0xb0
    TLazyArray<FMeshFace> Faces;                            // +0xc8
    TLazyArray<FVector> Points;                             // +0xe0
    FLOAT DistanceFactor;                                   // +0xf8
    FLOAT unk_fc;
    INT NumSharedWedges;                                    // +0x100
    INT MaxInfluences;                                      // +0x104
    INT unk_108[2];
};

class USkeletalMesh {
public:
    void GenerateLodModel(INT Lod, FLOAT Reduction, FLOAT DistanceFactor, INT MaxInfluences,
                          UBOOL bOrderFaces);

    BYTE unk_0[0xdc];
    INT unk_dc;
    BYTE unk_e0[0xf4 - 0xe0];
    TLazyArray<FVector> Points;                             // +0xf4
    TLazyArray<DWORD> unk_10c;
    TLazyArray<FMeshWedge> Wedges;                          // +0x124
    TLazyArray<FMeshTriangle> Triangles;                    // +0x13c
    TLazyArray<FVertexInfluence> Influences;                // +0x154
    TLazyArray<_WORD> CollapseMap;                          // +0x16c
    TLazyArray<_WORD> FaceLevels;                           // +0x184
    BYTE unk_19c[0x1ac - 0x19c];
    TArray<FStaticLODModel> LODModels;                      // +0x1ac
};

#pragma pack(pop)

typedef char USkeletalMesh_size[sizeof(USkeletalMesh) == 0x1b8 ? 1 : -1];
typedef char FStaticLODModel_size[sizeof(FStaticLODModel) == 0x110 ? 1 : -1];

#endif
