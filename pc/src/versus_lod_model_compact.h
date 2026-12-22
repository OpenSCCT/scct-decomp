// versus_lod_model_compact.h -- one level of detail of a skeletal mesh for the compacting pass
//
// The class name comes from the shipped editor's class list. Member names are descriptive.
// Members named unk_<offset> hold data whose use is not identified.
#ifndef VERSUS_LOD_MODEL_COMPACT_H
#define VERSUS_LOD_MODEL_COMPACT_H

#include "versus_build.h"
#include "unreal_types.h"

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
    // The code of 0x145ec0 comes out right only with an unsigned index.
    T &operator()(DWORD i) { return ((T *)Data)[i]; }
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

    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector &operator=(const FVector &V)
    {
        X = V.X;
        Y = V.Y;
        Z = V.Z;
        return *this;
    }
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

// The loader comes first and the array second: converting a pointer to the whole into a pointer to
// the array tests it for null, which retail does at 0x1461a0 and 0x146290. FLazyLoader is an
// invented name.
class FLazyLoader {
public:
    virtual void Load();

    DWORD unk_4, unk_8;
};

template <class T> class TLazyArray : public FLazyLoader, public TArray<T> {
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

// Retail copies the two coordinates of a wedge as one block. FMeshUV is an invented name.
struct FMeshUV {
    FLOAT U, V;
};

struct FMeshWedge {
    _WORD iVertex;
    FMeshUV TexUV;

    FMeshWedge &operator=(const FMeshWedge &Other)
    {
        iVertex = Other.iVertex;
        TexUV = Other.TexUV;
        return *this;
    }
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
    INT MaxInfluences;                                      // +0x104
    INT unk_108[2];
};

#pragma pack(pop)

typedef char FSkinSection_size[sizeof(FSkinSection) == 0x14 ? 1 : -1];
typedef char FStaticLODModel_size[sizeof(FStaticLODModel) == 0x110 ? 1 : -1];

#endif
