// versus_skeletal_mesh_raw_lists.cpp -- rebuilding a skeletal mesh's raw lists from an old package
//
// Member names are invented from their use. Members no recovered code explains are unk_<offset>.
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_app_memzero.h"

template <class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }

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
    INT Add(INT Count, INT ElementSize)                     // 0x44e0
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
    ~TArray() { Remove(0, ArrayNum); }
    T &operator()(INT i) { return ((T *)Data)[i]; }
    INT Num() const { return ArrayNum; }
    INT Add(INT Count = 1) { return FArray::Add(Count, sizeof(T)); }
    void Remove(INT Index, INT Count = 1) { FArray::Remove(Index, Count, sizeof(T)); }
    void Empty()
    {
        for (INT i = 0; i < ArrayNum; i++)
            (*this)(i).~T();
        FArray::Empty();
    }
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

template <class T> class TLazyArray {
public:
    virtual void Load();

    DWORD unk_4, unk_8;
    TArray<T> Items;
};

struct FVertexInfluence {
    FLOAT Weight;
    _WORD PointIndex, BoneIndex;
};

struct FMeshUV {
    FLOAT U, V;
};

struct FMeshWedge {
    _WORD iVertex;
    FMeshUV UV;

    FMeshWedge &operator=(const FMeshWedge &Other)
    {
        iVertex = Other.iVertex;
        UV = Other.UV;
        return *this;
    }
};

// A face of the render mesh.
struct FMeshFace {
    _WORD iWedge[3];
    _WORD MaterialIndex;
};

// A face of the full mesh, before any reduction.
struct FMeshTriangle {
    _WORD iWedge[3];
    BYTE MaterialIndex, unk_7;
    DWORD unk_8;

    FMeshTriangle &operator=(const FMeshTriangle &Other)
    {
        MaterialIndex = Other.MaterialIndex;
        unk_7 = Other.unk_7;
        unk_8 = Other.unk_8;
        iWedge[0] = Other.iWedge[0];
        iWedge[1] = Other.iWedge[1];
        iWedge[2] = Other.iWedge[2];
        return *this;
    }
};

struct FMeshBone {
    INT unk_0[16];
};

// The points that a given number of bones moves, and where their weights start.
struct FBoneWeightList {
    TArray<_WORD> Points;
    INT FirstWeight;
};

struct FBoneWeight {
    _WORD Weight, Bone;
};

struct FPackedRecord_10 {
    _WORD unk_0[8];
};

class USkeletalMesh {
public:
    void ReconstructRawMesh();                              // 0x144c40

    BYTE unk_0[0x98];
    TArray<_WORD> unk_98;
    TArray<FMeshFace> unk_a4;
    TArray<_WORD> unk_b0;
    TArray<FMeshWedge> unk_bc;
    BYTE unk_c8[0xf4 - 0xc8];
    TLazyArray<FVector> RawPoints;                          // +0xf4
    TLazyArray<INT> unk_10c;
    TLazyArray<FMeshWedge> RawWedges;                       // +0x124
    TLazyArray<FMeshTriangle> RawFaces;                     // +0x13c
    TLazyArray<FVertexInfluence> RawInfluences;             // +0x154
    TLazyArray<_WORD> unk_16c;
    TLazyArray<_WORD> unk_184;
    TArray<FMeshBone> RefSkeleton;                          // +0x19c
    BYTE unk_1a8[0x1b8 - 0x1a8];
    TArray<FVector> unk_1b8;
    TArray<FBoneWeightList> WeightLists;                    // +0x1c4
    TArray<FBoneWeight> Weights;                            // +0x1d0
    BYTE unk_1dc[0x2c0 - 0x1dc];
    TArray<FPackedRecord_10> unk_2c0;
};

// USkeletalMesh::ReconstructRawMesh (descriptive name): fills the raw lists from the lists an old
// package stored, then empties those.
void USkeletalMesh::ReconstructRawMesh()
{
    RawPoints.Load();
    RawFaces.Load();
    RawWedges.Load();
    unk_10c.Load();
    RawInfluences.Load();
    unk_16c.Load();
    unk_184.Load();

    RawPoints.Items.Empty();
    RawWedges.Items.Empty();
    RawFaces.Items.Empty();
    RawInfluences.Items.Empty();
    unk_16c.Items.Empty();
    unk_184.Items.Empty();

    INT NumLists = Min(WeightLists.Num(), 7);
    for (INT i = 0; i < NumLists; i++) {
        if (i == 0) {
            INT WeightIndex = WeightLists(0).FirstWeight;
            for (INT j = 0; j < WeightLists(0).Points.Num(); j++) {
                FVertexInfluence Influence;
                Influence.PointIndex = WeightLists(0).Points(j);
                Influence.BoneIndex = Weights(WeightIndex).Bone;
                Influence.Weight = 1.f;
                if (Influence.BoneIndex >= RefSkeleton.Num()) {
                    Influence.BoneIndex = 0;
                    Influence.Weight = 0.f;
                }
                RawInfluences.Items.AddItem(Influence);
                WeightIndex++;
            }
        } else if (i > 0) {
            INT WeightIndex = WeightLists(i).FirstWeight;
            for (INT j = 0; j < WeightLists(i).Points.Num(); j++) {
                INT Point = WeightLists(i).Points(j);
                for (INT k = 0; k < i + 1; k++) {
                    FVertexInfluence Influence;
                    Influence.PointIndex = Point;
                    Influence.BoneIndex = Weights(WeightIndex).Bone;
                    Influence.Weight = Weights(WeightIndex).Weight / 65535.f;
                    if (Influence.BoneIndex >= RefSkeleton.Num()) {
                        Influence.BoneIndex = 0;
                        Influence.Weight = 0.f;
                    }
                    RawInfluences.Items.AddItem(Influence);
                    WeightIndex++;
                }
            }
        }
    }

    TArray<INT> WedgeMap;
    WedgeMap.Add(unk_bc.Num());
    appMemzero(&WedgeMap(0), WedgeMap.Num() * sizeof(INT));
    TArray<INT> PointMap;
    PointMap.Add(unk_1b8.Num());
    appMemzero(&PointMap(0), PointMap.Num() * sizeof(INT));

    for (INT i = 0; i < unk_a4.Num(); i++) {
        FMeshTriangle Face;
        Face.MaterialIndex = unk_a4(i).MaterialIndex;
        Face.unk_8 = 1;
        for (INT j = 0; j < 3; j++)
            Face.iWedge[j] = unk_a4(i).iWedge[j];
        RawFaces.Items.AddItem(Face);
    }
    for (INT i = 0; i < unk_bc.Num(); i++) {
        FMeshWedge Wedge;
        Wedge.UV = unk_bc(i).UV;
        Wedge.iVertex = unk_bc(i).iVertex;
        RawWedges.Items.AddItem(Wedge);
    }
    for (INT i = 0; i < unk_1b8.Num(); i++) {
        FVector Point = unk_1b8(i);
        RawPoints.Items.AddItem(Point);
    }
    for (INT i = 0; i < unk_b0.Num(); i++)
        unk_16c.Items.AddItem(unk_b0(i));
    for (INT i = 0; i < unk_98.Num(); i++)
        unk_184.Items.AddItem(unk_98(i));

    unk_a4.Empty();
    unk_bc.Empty();
    unk_1b8.Empty();
    unk_b0.Empty();
    WeightLists.Empty();
    Weights.Empty();
    unk_2c0.Empty();
    Weights.Empty();
}

// Scaffolding for the link, not part of the unit.
void Driver_ReconstructRawMesh(USkeletalMesh *Mesh)
{
    Mesh->ReconstructRawMesh();
}
