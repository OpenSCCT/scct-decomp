// skeletal_mesh_raw_lists.cpp -- rebuilding a skeletal mesh's raw lists from an old package
// Member names are invented from their use. Members no recovered code explains are unk_<offset>.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/app_memzero.h"
#include "../core/memory_allocator.h"
#include "../math/core_math.h"
#include "../core/mesh_records.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_add.h"
#include "../core/array_empty_all.h"
#include "../core/array_destroy.h"
#include "../core/array_remove.h"
#include "../core/array_add_item.h"
#include "../core/lazy_array.h"
#include "skeletal_mesh_records.h"
#include "lod_mesh_records.h"

template <class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }

struct FVertexInfluence {
    FLOAT Weight;
    _WORD PointIndex, BoneIndex;
};

// The points that a given number of bones moves, and where their weights start.
struct FBoneWeightList {
    TArray<_WORD> Points;
    INT FirstWeight;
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

    RawPoints.Empty();
    RawWedges.Empty();
    RawFaces.Empty();
    RawInfluences.Empty();
    unk_16c.Empty();
    unk_184.Empty();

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
                RawInfluences.AddItem(Influence);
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
                    RawInfluences.AddItem(Influence);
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
        RawFaces.AddItem(Face);
    }
    for (INT i = 0; i < unk_bc.Num(); i++) {
        FMeshWedge Wedge;
        Wedge.TexUV = unk_bc(i).TexUV;
        Wedge.iVertex = unk_bc(i).iVertex;
        RawWedges.AddItem(Wedge);
    }
    for (INT i = 0; i < unk_1b8.Num(); i++) {
        FVector Point;
        Point = unk_1b8(i);
        RawPoints.AddItem(Point);
    }
    for (INT i = 0; i < unk_b0.Num(); i++)
        unk_16c.AddItem(unk_b0(i));
    for (INT i = 0; i < unk_98.Num(); i++)
        unk_184.AddItem(unk_98(i));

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
