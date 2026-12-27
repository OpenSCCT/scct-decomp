// skeletal_mesh_lod.cpp -- making the detail levels of a skinned mesh, and what they render from
// The functions without a class have invented names. The shipped editor traces PackPointNormals as
// UnSkeletalTools_CalculateNormals.
#include "../core/array_empty_all_plain.h"
#include "skeletal_mesh.h"
#include "../core/app_memzero.h"
#include "../core/array_add_item.h"
#include "../core/array_clear.h"
#include "../core/array_destroy.h"
#include "../core/array_free.h"
#include "../core/array_remove.h"

extern "C" DOUBLE __cdecl sqrt(DOUBLE X);
extern "C" __declspec(dllimport) DOUBLE __cdecl floor(DOUBLE X);
extern "C" __declspec(dllimport) void __cdecl qsort(
    void *Base, unsigned Count, unsigned Width, int(__cdecl *Compare)(const void *, const void *));
#pragma intrinsic(sqrt)

template <class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }
template <class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }
template <class T> inline T Clamp(const T X, const T Low, const T High)
{
    return X < Low ? Low : X > High ? High : X;
}

inline INT appTrunc(FLOAT Value) { return (INT)Value; }
inline INT appFloor(FLOAT Value) { return appTrunc(floor(Value)); }
inline INT appRound(FLOAT Value) { return appFloor(Value + 0.5f); }

inline void UObject::PostLoad()
{
    ObjectFlags |= RF_DebugPostLoad;
    if (ObjectFlags & RF_PerObjectLocalized)
        LoadLocalized();
}

inline FBoneWeightList::~FBoneWeightList() {}

// These elements have a destructor.
template <> inline void TArray<FBoneWeightList>::Empty()
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~FBoneWeightList();
    FArray::Empty();
}

// Constructs a new element at the end of an array.
template <class T> inline void *operator new(unsigned Size, TArray<T> &Array)
{
    return &Array(Array.Add());
}

void PackPointNormals(FStaticLODModel *Model);
void OrderFaces(FStaticLODModel *Model);
void CompactModel(FStaticLODModel *Model);

// Orders influences by point, the heaviest first, then by bone.
int __cdecl CompareInfluences(const FSkeletalVertexInfluence *A, const FSkeletalVertexInfluence *B)
{
    if (A->VertexIndex > B->VertexIndex)
        return 1;
    else if (A->VertexIndex < B->VertexIndex)
        return -1;
    else if (A->Weight < B->Weight)
        return 1;
    else if (A->Weight > B->Weight)
        return -1;
    else if (A->BoneIndex > B->BoneIndex)
        return 1;
    else if (A->BoneIndex < B->BoneIndex)
        return -1;
    else
        return 0;
}

// Fills the skinning stream, the skinning points, the index buffer and the material sections from
// the wedges, faces, points and influences.
void BuildSkinningStreams(FStaticLODModel *Model, USkeletalMesh *Mesh)
{
    TArray<INT> PointUses;
    TArray<INT> WedgeShares;
    TArray<INT> PointShares;

    Model->Sections.Empty();
    Model->SkinPoints.Empty();
    Model->SkinningStream.Empty();
    Model->IndexBuffer.Indices.Empty();

    Model->SkinPoints.Add(Model->Points.Num());
    for (INT i = 0; i < Model->Points.Num(); i++)
        Model->SkinPoints(i).Point = Model->Points(i);
    PackPointNormals(Model);

    // Several wedges may use one point. All but the first refer back to its skinned result.
    PointUses.AddZeroed(Model->SkinPoints.Num());
    PointShares.AddZeroed(Model->SkinPoints.Num());
    WedgeShares.AddZeroed(Model->Wedges.Num());
    INT NumShared = 0;
    for (INT i = 0; i < Model->Wedges.Num(); i++) {
        INT Point = Model->Wedges(i).iVertex;
        if (++PointUses(Point) == 1)
            WedgeShares(i) = -1;
    }
    for (INT i = 0; i < Model->Wedges.Num(); i++) {
        INT Point = Model->Wedges(i).iVertex;
        if (PointUses(Point) > 1) {
            if (WedgeShares(i) == -1) {
                NumShared++;
                WedgeShares(i) = 0;
                PointShares(Point) = NumShared;
            } else if (WedgeShares(i) == 0) {
                WedgeShares(i) = PointShares(Point);
            }
        }
    }
    PointShares.Empty();
    Model->NumSharedWedges = NumShared;

    INT FirstInfluence = 0;
    for (INT i = 0; i < Model->Wedges.Num(); i++) {
        const FMeshWedge &Wedge = Model->Wedges(i);
        INT Point = Wedge.iVertex;
        INT Share = WedgeShares(i);
        if (Share > 0) {
            Model->SkinningStream.AddItem(0xf0000000 | (Share - 1) * 6);
            Model->SkinningStream.AddItem(*(DWORD *)&Wedge.TexUV.U);
            Model->SkinningStream.AddItem(*(DWORD *)&Wedge.TexUV.V);
        } else {
            INT NextInfluence = FirstInfluence;
            INT NumInfluences = 0;
            while (Model->Influences.Num() > NextInfluence &&
                   Model->Influences(NextInfluence).VertexIndex == Point) {
                NumInfluences++;
                NextInfluence++;
            }
            if (NumInfluences > 7)
                NumInfluences = 7;
            DWORD Header = ((NumInfluences < 8 ? NumInfluences : 8) - 1) << 28;
            if (Share == 0)
                Header |= 0x80000000;
            for (INT j = 0; j < NumInfluences; j++) {
                FLOAT Weight = 0.f;
                INT Bone = Model->Influences(FirstInfluence + j).BoneIndex;
                if (Bone >= Mesh->RefSkeleton.Num())
                    Bone = 0;
                if (NumInfluences > 0)
                    Weight = Model->Influences(FirstInfluence + j).Weight;
                Model->SkinningStream.AddItem((INT)(Weight * 65535.f) << 12 | Bone * 6 | Header);
                Header = 0;
            }
            if (NumInfluences == 0)
                Model->SkinningStream.AddItem(65535 << 12);
            FirstInfluence = NextInfluence;
            Model->SkinningStream.AddItem(*(DWORD *)&Wedge.TexUV.U);
            Model->SkinningStream.AddItem(*(DWORD *)&Wedge.TexUV.V);
            PointUses(Point) = -1;
        }
    }
    Model->SkinningStream.AddItem(0xffffffff);

    for (INT i = 0; i < Model->Faces.Num(); i++)
        for (INT j = 0; j < 3; j++)
            Model->IndexBuffer.Indices.AddItem(Model->Faces(i).iWedge[j]);
    Model->IndexBuffer.Revision++;
    if (Model->IndexBuffer.Revision < 1)
        Model->IndexBuffer.Revision = 1;

    // Runs of faces with one material make a section.
    Model->NumVertices = Model->Wedges.Num();
    FSkinSection *Section = 0;
    for (INT i = 0; i < Model->Faces.Num(); i++) {
        FMeshFace Face = Model->Faces(i);
        INT Material = Face.MaterialIndex;
        if (!Section || Material != Section->MaterialIndex) {
            Section = &Model->Sections(Model->Sections.Add());
            Section->FirstFace = i;
            Section->MaterialIndex = Face.MaterialIndex;
            Section->NumFaces = 0;
            Section->MinIndex = Model->Wedges.Num();
            Section->MaxIndex = 0;
        }
        Section->NumFaces++;
        for (INT j = 0; j < 3; j++) {
            Section->MinIndex = Min(Section->MinIndex, Face.iWedge[j]);
            Section->MaxIndex = Max(Section->MaxIndex, Face.iWedge[j]);
        }
    }
    for (INT i = 0; i < Model->Sections.Num(); i++)
        Model->Sections(i).NumVertices = Model->Sections(i).MaxIndex -
                                         Model->Sections(i).MinIndex + 1;
}

// Empties a detail level.
void FStaticLODModel::Clear()
{
    SkinningStream.Empty();
    SkinPoints.Empty();
    Sections.Empty();
    RigidSections.Empty();
    IndexBuffer.Indices.Empty();
    RigidIndexBuffer.Indices.Empty();
    RigidVertices.Vertices.Empty();
    Influences.Empty();
    Wedges.Empty();
    Faces.Empty();
    Points.Empty();
    DisplayFactor = 0.f;
    Hysteresis = 0.f;
    NumSharedWedges = 0;
    MaxInfluences = 0;
    unk_108 = 0;
    unk_10c = 0;
}

// Builds the given detail level from the raw lists. Triangles whose corners collapse onto each other at
// the wanted number of points are left out. A reduction of zero removes the last level instead.
void USkeletalMesh::GenerateLodModel(INT Lod, FLOAT Reduction, FLOAT DistanceFactor,
                                     INT MaxInfluences, UBOOL bOrderFaces)
{
    if (Lod > 8 || Lod < 0)
        return;

    Points.Load();
    unk_10c.Load();
    RawWedges.Load();
    Triangles.Load();
    Influences.Load();
    CollapseMap.Load();
    FaceLevels.Load();
    unk_10c.Empty();

    if (Reduction == 0.f) {
        if (Lod == LODModels.Num() - 1)
            LODModels.Remove(Lod);
        return;
    }
    while (Lod >= LODModels.Num())
        new(LODModels) FStaticLODModel;

    FStaticLODModel *Model = &LODModels(Lod);
    Model->Clear();
    Model->DisplayFactor = DistanceFactor;

    if (Reduction != 1.f) {
        if (CollapseMap.Num()) {
            INT NumPoints = Points.Num();
            FLOAT Target = Max<FLOAT>(LODMinVerts, NumPoints * Reduction);
            INT Limit = Min(appRound(Target), NumPoints);
            for (INT i = 0; i < Triangles.Num(); i++) {
                if (FaceLevels(i) <= Limit) {
                    FMeshTriangle Triangle = Triangles(i);
                    FMeshTriangle NewTriangle;
                    NewTriangle.iWedge[0] = NewTriangle.iWedge[1] = NewTriangle.iWedge[2] = 0;
                    for (INT k = 0; k < 3; k++) {
                        INT Wedge = Triangle.iWedge[k];
                        while (RawWedges(Wedge).iVertex >= Limit && Wedge) {
                            Wedge = CollapseMap(Wedge);
                            if (Wedge < 0 || Wedge >= RawWedges.Num())
                                Wedge = 0;
                        }
                        NewTriangle.iWedge[k] = Wedge;
                    }
                    if (NewTriangle.iWedge[0] != NewTriangle.iWedge[1] &&
                        NewTriangle.iWedge[0] != NewTriangle.iWedge[2]) {
                        FMeshFace Face;
                        Face.iWedge[0] = NewTriangle.iWedge[0];
                        Face.iWedge[1] = NewTriangle.iWedge[1];
                        Face.iWedge[2] = NewTriangle.iWedge[2];
                        Face.MaterialIndex = Triangle.MaterialIndex;
                        Model->Faces.AddItem(Face);
                    }
                }
            }
        }
    } else {
        Model->Faces.Add(Triangles.Num());
        for (INT i = 0; i < Triangles.Num(); i++) {
            Model->Faces(i).MaterialIndex = Triangles(i).MaterialIndex;
            for (INT k = 0; k < 3; k++)
                Model->Faces(i).iWedge[k] = Triangles(i).iWedge[k];
        }
    }

    Model->Wedges.Add(RawWedges.Num());
    for (INT i = 0; i < RawWedges.Num(); i++)
        Model->Wedges(i) = RawWedges(i);
    Model->Points.Add(Points.Num());
    for (INT i = 0; i < Points.Num(); i++)
        Model->Points(i) = Points(i);
    Model->Influences.Add(Influences.Num());
    for (INT i = 0; i < Influences.Num(); i++)
        Model->Influences(i) = Influences(i);

    Model->Hysteresis = 0.02f;
    Model->MaxInfluences = Clamp<INT>(MaxInfluences, 1, 7);
    if (bOrderFaces)
        OrderFaces(Model);
    CompactModel(Model);
    BuildSkinningStreams(Model, this);
}

// Sums the face normals at every skinning point, normalizes the sums and stores each in ten bits
// per component.
void PackPointNormals(FStaticLODModel *Model)
{
    if (!Model->Faces.Num())
        return;

    TArray<FVector> Normals;
    Normals.AddZeroed(Model->SkinPoints.Num());
    for (INT i = 0; i < Model->Faces.Num(); i++) {
        INT Point[3];
        for (INT k = 0; k < 3; k++)
            Point[k] = Model->Wedges(Model->Faces(i).iWedge[k]).iVertex;
        FVector Normal = (Model->SkinPoints(Point[0]).Point - Model->SkinPoints(Point[1]).Point) ^
                         (Model->SkinPoints(Point[2]).Point - Model->SkinPoints(Point[0]).Point);
        Normals(Point[0]) += Normal;
        Normals(Point[1]) += Normal;
        Normals(Point[2]) += Normal;
    }

    for (INT i = 0; i < Normals.Num(); i++) {
        FVector &Normal = Normals(i);
        FLOAT Scale = 1.f / appSqrt(((Normal | Normal)) + 0.0001f);
        Normal = Normal * Scale;
        Model->SkinPoints(i).Normal = FPackedNormal(appRound((Normals(i).X + 1.f) * 511.f),
                                                    appRound((Normals(i).Y + 1.f) * 511.f),
                                                    appRound((Normals(i).Z + 1.f) * 511.f));
    }
}

// Fills the raw lists from the lists that an old package stored, then empties those.
void USkeletalMesh::ReconstructRawMesh()
{
    Points.Load();
    Triangles.Load();
    RawWedges.Load();
    unk_10c.Load();
    Influences.Load();
    CollapseMap.Load();
    FaceLevels.Load();

    Points.Empty();
    RawWedges.Empty();
    Triangles.Empty();
    Influences.Empty();
    CollapseMap.Empty();
    FaceLevels.Empty();

    INT NumLists = Min(WeightLists.Num(), 7);
    for (INT i = 0; i < NumLists; i++) {
        if (i == 0) {
            INT WeightIndex = WeightLists(0).FirstWeight;
            for (INT j = 0; j < WeightLists(0).Points.Num(); j++) {
                FSkeletalVertexInfluence Influence;
                Influence.VertexIndex = WeightLists(0).Points(j);
                Influence.BoneIndex = Weights(WeightIndex).Bone;
                Influence.Weight = 1.f;
                if (Influence.BoneIndex >= RefSkeleton.Num()) {
                    Influence.BoneIndex = 0;
                    Influence.Weight = 0.f;
                }
                Influences.AddItem(Influence);
                WeightIndex++;
            }
        } else if (i > 0) {
            INT WeightIndex = WeightLists(i).FirstWeight;
            for (INT j = 0; j < WeightLists(i).Points.Num(); j++) {
                INT Point = WeightLists(i).Points(j);
                for (INT k = 0; k < i + 1; k++) {
                    FSkeletalVertexInfluence Influence;
                    Influence.VertexIndex = Point;
                    Influence.BoneIndex = Weights(WeightIndex).Bone;
                    Influence.Weight = Weights(WeightIndex).Weight / 65535.f;
                    if (Influence.BoneIndex >= RefSkeleton.Num()) {
                        Influence.BoneIndex = 0;
                        Influence.Weight = 0.f;
                    }
                    Influences.AddItem(Influence);
                    WeightIndex++;
                }
            }
        }
    }

    TArray<INT> WedgeMap;
    WedgeMap.Add(Wedges.Num());
    appMemzero(&WedgeMap(0), WedgeMap.Num() * sizeof(INT));
    TArray<INT> PointMap;
    PointMap.Add(unk_1b8.Num());
    appMemzero(&PointMap(0), PointMap.Num() * sizeof(INT));

    for (INT i = 0; i < Faces.Num(); i++) {
        FMeshTriangle Face;
        Face.MaterialIndex = Faces(i).MaterialIndex;
        Face.unk_8 = 1;
        for (INT j = 0; j < 3; j++)
            Face.iWedge[j] = Faces(i).iWedge[j];
        Triangles.AddItem(Face);
    }
    for (INT i = 0; i < Wedges.Num(); i++) {
        FMeshWedge Wedge;
        Wedge.TexUV = Wedges(i).TexUV;
        Wedge.iVertex = Wedges(i).iVertex;
        RawWedges.AddItem(Wedge);
    }
    for (INT i = 0; i < unk_1b8.Num(); i++) {
        FVector Point;
        Point = unk_1b8(i);
        Points.AddItem(Point);
    }
    for (INT i = 0; i < CollapseWedgeThus.Num(); i++)
        CollapseMap.AddItem(CollapseWedgeThus(i));
    for (INT i = 0; i < FaceLevel.Num(); i++)
        FaceLevels.AddItem(FaceLevel(i));

    Faces.Empty();
    Wedges.Empty();
    unk_1b8.Empty();
    CollapseWedgeThus.Empty();
    WeightLists.Empty();
    Weights.Empty();
    unk_2c0.Empty();
    Weights.Empty();
}

// Copies a face member by member, as retail does here.
inline void CopyFace(FMeshFace &Dest, const FMeshFace &Src)
{
    for (INT k = 0; k < 3; k++)
        Dest.iWedge[k] = Src.iWedge[k];
    Dest.MaterialIndex = Src.MaterialIndex;
}

// TArray<FMeshFace>::AddItem with the copy above.
inline void AddFace(TArray<FMeshFace> &Faces, const FMeshFace &Item)
{
    INT Index = Faces.Add();
    CopyFace(Faces(Index), Item);
}

// Reorders the faces of a detail level so that each one is followed by the unused face of the same
// material whose corners it shares or that were used before.
void OrderFaces(FStaticLODModel *Model)
{
    TArray<INT> Order;
    TArray<INT> FaceUsed;
    TArray<INT> WedgeUsed;

    WedgeUsed.AddZeroed(Model->Wedges.Num());
    FaceUsed.AddZeroed(Model->Faces.Num());

    INT Current = 0;
    Order.AddItem(0);
    for (INT i = 0; i < Model->Faces.Num() - 1; i++) {
        FaceUsed(Current) = 1;
        INT Material = Model->Faces(Current).MaterialIndex;
        INT Corner[3];
        for (INT k = 0; k < 3; k++) {
            Corner[k] = Model->Faces(Current).iWedge[k];
            WedgeUsed(Corner[k]) = 1;
        }

        INT Best = -1;
        INT BestScore = -1;
        for (INT j = 0; j < Model->Faces.Num(); j++) {
            if (FaceUsed(j) == 0) {
                INT Score = 0;
                for (INT k = 0; k < 3; k++) {
                    for (INT l = 0; l < 3; l++) {
                        if (Corner[l] == Model->Faces(j).iWedge[k])
                            Score += 16;
                        Score += WedgeUsed(Model->Faces(j).iWedge[k]);
                    }
                }
                if (Model->Faces(j).MaterialIndex != Material)
                    Score = 0;
                if (Score > BestScore || Best == -1) {
                    BestScore = Score;
                    Best = j;
                }
            }
        }
        Order.AddItem(Best);
        Current = Best;
    }

    TArray<FMeshFace> Faces;
    for (INT i = 0; i < Model->Faces.Num(); i++)
        AddFace(Faces, Model->Faces(Order(i)));
    for (INT i = 0; i < Model->Faces.Num(); i++)
        CopyFace(Model->Faces(i), Faces(i));
    Faces.Empty();
    Order.Empty();
    FaceUsed.Empty();
}

// FAKEMATCH: the original is TArray::operator(). An unsigned index gives the operand order that retail
// has at the wedges; the declaration that does it in the original is not known.
template <> inline FMeshWedge &TArray<FMeshWedge>::operator()(INT Index)
{
    return ((FMeshWedge *)Data)[(DWORD)Index];
}

inline void SortInfluences(FSkeletalVertexInfluence *First, INT Num)
{
    qsort(First, Num, sizeof(FSkeletalVertexInfluence),
          (int(__cdecl *)(const void *, const void *))CompareInfluences);
}

// Keeps only the wedges and points that the faces use, renumbers the faces and influences to match,
// drops surplus and tiny influences and makes the rest sum to one.
void CompactModel(FStaticLODModel *Model)
{
    TArray<INT> WedgeMap;
    WedgeMap.AddZeroed(Model->Wedges.Num());
    TArray<INT> PointMap;
    PointMap.AddZeroed(Model->Points.Num());
    TArray<FMeshWedge> NewWedges;
    TArray<FVector> NewPoints;

    INT i;
    INT NumWedges = 0;
    INT NumPoints = 0;
    for (i = 0; i < Model->Faces.Num(); i++) {
        for (INT j = 0; j < 3; j++) {
            INT Wedge = Model->Faces(i).iWedge[j];
            if (WedgeMap(Wedge) == 0) {
                WedgeMap(Wedge) = ++NumWedges;
                INT Point = Model->Wedges(Wedge).iVertex;
                if (PointMap(Point) == 0) {
                    PointMap(Point) = ++NumPoints;
                    FVector Position = Model->Points(Point);
                    NewPoints.AddItem(Position);
                }
                FMeshWedge NewWedge;
                NewWedge.TexUV = Model->Wedges(Wedge).TexUV;
                NewWedge.iVertex = PointMap(Point) - 1;
                NewWedges.AddItem(NewWedge);
            }
            Model->Faces(i).iWedge[j] = WedgeMap(Wedge) - 1;
        }
    }

    Model->Wedges.Empty();
    for (i = 0; i < NewWedges.Num(); i++)
        new(Model->Wedges) FMeshWedge(NewWedges(i));
    Model->Points.Empty();
    for (i = 0; i < NewPoints.Num(); i++)
        new(Model->Points) FVector(NewPoints(i));

    for (i = 0; i < Model->Influences.Num(); i++)
        Model->Influences(i).VertexIndex = PointMap(Model->Influences(i).VertexIndex) - 1;
    SortInfluences(&Model->Influences(0), Model->Influences.Num());

    INT LastPoint = -1;
    INT Count = 0;
    for (i = 0; i < Model->Influences.Num(); i++) {
        FSkeletalVertexInfluence &Influence = Model->Influences(i);
        if (LastPoint != Influence.VertexIndex)
            Count = 0;
        LastPoint = Influence.VertexIndex;
        Count++;
        if (Count > Model->MaxInfluences || LastPoint >= Model->Points.Num())
            Influence.Weight = 0.f;
    }
    for (i = Model->Influences.Num() - 1; i >= 0; i--) {
        if (Model->Influences(i).Weight < 0.01f)
            Model->Influences.Remove(i);
    }

    FLOAT TotalWeight = 0.f;
    Count = 0;
    LastPoint = -1;
    for (INT i = 0; i < Model->Influences.Num(); i++) {
        if (LastPoint != Model->Influences(i).VertexIndex) {
            INT NumInfluences = Count;
            Count = 0;
            if (NumInfluences != 0 && TotalWeight != 1.f) {
                FLOAT Scale = 1.f / TotalWeight;
                for (INT j = 0; j < NumInfluences; j++) {
                    FSkeletalVertexInfluence &Influence = Model->Influences(i - j - 1);
                    Influence.Weight *= Scale;
                }
            }
            TotalWeight = 0.f;
            LastPoint = Model->Influences(i).VertexIndex;
        }
        TotalWeight += Model->Influences(i).Weight;
        Count++;
    }
}

// Upgrades an old mesh and builds the detail levels that a mesh has none of yet.
void USkeletalMesh::PostLoad()
{
    UObject::PostLoad();
    if (InternalVersion < 2)
        ReconstructRawMesh();
    if (!LODModels.Num()) {
        GenerateLodModel(0, 1.f, 1.f, 4, 0);
        GenerateLodModel(1, 0.7f, 0.5f, 1, 0);
        GenerateLodModel(2, 0.35f, 0.3f, 1, 0);
        GenerateLodModel(3, 0.1f, 0.17f, 1, 0);
    }
}

// Scaffolding for the link, not part of the units.
void Escape(void *);

void Driver_SkeletalMeshLod(USkeletalMesh *Mesh, INT Lod, FLOAT Reduction, FLOAT Factor, INT Count,
                            UBOOL bOrderFaces)
{
    Escape(&GMalloc);
    Escape(CompareInfluences);
    Mesh->GenerateLodModel(Lod, Reduction, Factor, Count, bOrderFaces);
    Mesh->GenerateLodModel(0, 1.f, 1.f, 4, 0);
    Mesh->GenerateLodModel(1, 0.7f, 0.5f, 1, 0);
    Mesh->ReconstructRawMesh();
    Mesh->USkeletalMesh::PostLoad();
    Mesh->USkeletalMesh::PostLoad();
}
