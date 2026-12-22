// versus_skeletal_mesh_lod_generation.h -- the raw lists of a skeletal mesh and one level of detail
//
// The class names come from the shipped editor's class list. Member names are descriptive. Members
// named unk_<offset> hold data whose use is not identified.
#ifndef VERSUS_SKELETAL_MESH_LOD_GENERATION_H
#define VERSUS_SKELETAL_MESH_LOD_GENERATION_H

#include "versus_build.h"
#include "unreal_types.h"

template <class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }
template <class T> T Max(const T A, const T B);
template <class T> inline T Clamp(const T X, const T Low, const T High)
{
    return X < Low ? Low : X > High ? High : X;
}
INT appRound(FLOAT Value);                                  // 0xf4d0

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Add(INT Count, INT ElementSize);                    // 0x44e0
    INT AddZeroed(INT ElementSize, INT Count);              // 0x15400

    // FAKEMATCH: the original is FArray::Add (0x44e0). Retail calls it at every site of 0x1443e0
    // but the last, where the linker expanded it; this copy marks the expanded one.
    INT AddExpanded(INT Count, INT ElementSize)
    {
        INT Index = ArrayNum;
        if ((ArrayNum += Count) > ArrayMax) {
            ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
            if (!Data)
                Data = GMalloc->Malloc(ArrayMax * ElementSize, L"FArray::Add");
            else
                Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
        }
        return Index;
    }
    void Remove(INT Index, INT Count, INT ElementSize);     // 0x119c0
    // The slack-free form frees the block itself.
    void Empty()
    {
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
};

template <class T> class TArray : public FArray {
public:
    T &operator()(INT i) { return ((T *)Data)[i]; }
    INT Num() const { return ArrayNum; }
    INT Add(INT Count = 1) { return FArray::Add(Count, sizeof(T)); }
    void Remove(INT Index, INT Count = 1)
    {
        for (INT i = Index; i < Index + Count; i++)
            (&(*this)(i))->~T();
        FArray::Remove(Index, Count, sizeof(T));
    }
    INT AddItem(const T &Item)
    {
        INT Index = Add();
        (*this)(Index) = Item;
        return Index;
    }
};

// Constructs a new element at the end of an array.
template <class T> inline void *operator new(unsigned Size, TArray<T> &Array)
{
    return &Array(Array.Add());
}

struct FVector {
    FLOAT X, Y, Z;
};

#pragma pack(push, 4)

template <class T> class TLazyArray {
public:
    virtual void Load();

    DWORD unk_4, unk_8;
    TArray<T> Items;
};

// Triangle corner indices with the identifier the renderer caches them under.
class FRawIndexBuffer {
public:
    virtual void VirtualSlot0();

    TArray<_WORD> Indices;
    unsigned __int64 CacheId;
    INT Revision;
};

// A point as the skinning loop reads it: the normal is packed into the last word.
struct FSkinPoint {
    FVector Point;
    DWORD Normal;
};

struct FSkinSection {
    INT unk_0[5];
};

struct FVertexInfluence {
    FLOAT Weight;
    _WORD PointIndex, BoneIndex;
};

struct FMeshWedge {
    _WORD iVertex;
    FLOAT U, V;

    FMeshWedge &operator=(const FMeshWedge &Other)
    {
        iVertex = Other.iVertex;
        U = Other.U;
        V = Other.V;
        return *this;
    }
};

struct FMeshFace {
    _WORD iWedge[3];
    _WORD MaterialIndex;

    FMeshFace() {}
    FMeshFace &operator=(const FMeshFace &Other)
    {
        iWedge[0] = Other.iWedge[0];
        iWedge[1] = Other.iWedge[1];
        iWedge[2] = Other.iWedge[2];
        MaterialIndex = Other.MaterialIndex;
        return *this;
    }
};

// A face of the full mesh, before any reduction.
struct FMeshTriangle {
    _WORD iWedge[3];
    BYTE MaterialIndex, unk_7;
    DWORD unk_8;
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
