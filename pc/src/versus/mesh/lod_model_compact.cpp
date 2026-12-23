// lod_model_compact.cpp -- dropping unused data from a skeletal detail level
// .
#include "../core/array_empty_all_plain.h"
#include "lod_model_compact.h"
#include "../core/array_clear.h"

// FAKEMATCH: the original is TArray::operator(). An unsigned index gives the operand order that retail
// has at the wedges; the declaration that does it in the original is not known.
template <> inline FMeshWedge &TArray<FMeshWedge>::operator()(INT Index)
{
    return ((FMeshWedge *)Data)[(DWORD)Index];
}

extern "C" __declspec(dllimport) void __cdecl qsort(
    void *Base, unsigned Count, unsigned Width, int(__cdecl *Compare)(const void *, const void *));

// Constructs a new element at the end of an array.
template <class T> inline void *operator new(unsigned Size, TArray<T> *Array)
{
    return &(*Array)(Array->Add());
}

int __cdecl CompareInfluences(const FVertexInfluence *A, const FVertexInfluence *B);    // 0x143780

// SortInfluences (invented name): sorts an array of influences.
inline void SortInfluences(FVertexInfluence *First, INT Num)
{
    qsort(First, Num, sizeof(FVertexInfluence),
          (int(__cdecl *)(const void *, const void *))CompareInfluences);
}

// CompactModel (invented name): keeps only the wedges and points that the faces use, renumbers the
// faces and influences to match, drops surplus and tiny influences and makes the rest sum to one.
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
        new(&Model->Wedges) FMeshWedge(NewWedges(i));
    Model->Points.Empty();
    for (i = 0; i < NewPoints.Num(); i++)
        new(&Model->Points) FVector(NewPoints(i));

    for (i = 0; i < Model->Influences.Num(); i++)
        Model->Influences(i).PointIndex = PointMap(Model->Influences(i).PointIndex) - 1;
    SortInfluences(&Model->Influences(0), Model->Influences.Num());

    INT LastPoint = -1;
    INT Count = 0;
    for (i = 0; i < Model->Influences.Num(); i++) {
        FVertexInfluence &Influence = Model->Influences(i);
        if (LastPoint != Influence.PointIndex)
            Count = 0;
        LastPoint = Influence.PointIndex;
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
        if (LastPoint != Model->Influences(i).PointIndex) {
            INT NumInfluences = Count;
            Count = 0;
            if (NumInfluences != 0 && TotalWeight != 1.f) {
                FLOAT Scale = 1.f / TotalWeight;
                for (INT j = 0; j < NumInfluences; j++) {
                    FVertexInfluence &Influence = Model->Influences(i - j - 1);
                    Influence.Weight *= Scale;
                }
            }
            TotalWeight = 0.f;
            LastPoint = Model->Influences(i).PointIndex;
        }
        TotalWeight += Model->Influences(i).Weight;
        Count++;
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_145ec0(FStaticLODModel *Models, INT Lod)
{
    Escape(&GMalloc);
    Escape(CompareInfluences);
    CompactModel(&Models[Lod]);
    Escape(&Models[Lod]);
}
