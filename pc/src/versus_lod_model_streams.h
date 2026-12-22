// versus_lod_model_streams.h -- one level of detail of a skeletal mesh and its render streams
//
// The class name comes from the shipped editor's class list. Member names are descriptive.
// Members named unk_<offset> hold data whose use is not identified.
#ifndef VERSUS_LOD_MODEL_STREAMS_H
#define VERSUS_LOD_MODEL_STREAMS_H

#include "versus_build.h"
#include "unreal_types.h"
#include "versus_app_memzero.h"

template <class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }
template <class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }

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

    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = ArrayMax = 0;
    }
    INT Add(INT Count, INT ElementSize);                    // 0x44e0
    INT AddZeroed(INT ElementSize, INT Count);              // 0x15400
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
    ~TArray() { Remove(0, ArrayNum); }
    T &operator()(INT i) { return ((T *)Data)[i]; }
    const T &operator()(INT i) const { return ((const T *)Data)[i]; }
    INT Num() const { return ArrayNum; }
    INT Add(INT Count = 1) { return FArray::Add(Count, sizeof(T)); }
    INT AddZeroed(INT Count = 1) { return FArray::AddZeroed(sizeof(T), Count); }
    void Remove(INT Index, INT Count = 1) { FArray::Remove(Index, Count, sizeof(T)); }
    INT AddItem(const T &Item)
    {
        INT Index = Add();
        (*this)(Index) = Item;
        return Index;
    }
};

struct FVector {
    FLOAT X, Y, Z;
};

#pragma pack(push, 4)
// Triangle corner indices with the identifier the renderer caches them under.
class FRawIndexBuffer {
public:
    virtual void VirtualSlot0();

    TArray<_WORD> Indices;
    unsigned __int64 CacheId;
    INT Revision;
};

template <class T> class TLazyArray {
public:
    virtual void Load();

    DWORD unk_4, unk_8;
    TArray<T> Items;
};

// A point as the skinning loop reads it: the normal is packed into the last word.
struct FSkinPoint {
    FVector Point;
    DWORD Normal;
};

struct FSkinSection {
    _WORD MaterialIndex;
    _WORD unk_2;
    _WORD MinIndex, MaxIndex;
    _WORD NumVertices;
    _WORD unk_a, unk_c, unk_e;
    _WORD FirstFace, NumFaces;
};

struct FVertexInfluence {
    FLOAT Weight;
    _WORD PointIndex, BoneIndex;
};

struct FMeshWedge {
    _WORD iVertex;
    FLOAT U, V;
};

struct FMeshFace {
    _WORD iWedge[3];
    _WORD MaterialIndex;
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
// A face of the full mesh, before any reduction.
struct FMeshTriangle {
    _WORD iWedge[3];
    BYTE MaterialIndex, unk_7;
    DWORD unk_8;
};

// One bone of the reference skeleton.
struct FMeshBone {
    INT unk_0[16];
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
