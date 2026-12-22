// versus_skeletal_mesh_lod_generation.cpp -- building one reduced level of detail (Versus 0x1443e0)
#include "versus_skeletal_mesh_lod_generation.h"

void OrderFaces(FStaticLODModel *Model);                    // 0x145a10
void CompactModel(FStaticLODModel *Model);                  // 0x145ec0
void BuildSkinningStreams(FStaticLODModel *Model, USkeletalMesh *Mesh);     // 0x1437e0

// USkeletalMesh::GenerateLodModel: builds the given level of detail from the raw lists. Triangles
// whose corners collapse onto each other at the wanted number of points are left out. A reduction
// of zero removes the last level instead.
void USkeletalMesh::GenerateLodModel(INT Lod, FLOAT Reduction, FLOAT DistanceFactor,
                                     INT MaxInfluences, UBOOL bOrderFaces)
{
    if (Lod > 8 || Lod < 0)
        return;

    Points.Load();
    unk_10c.Load();
    Wedges.Load();
    Triangles.Load();
    Influences.Load();
    CollapseMap.Load();
    FaceLevels.Load();
    unk_10c.Items.Empty();

    if (Reduction == 0.f) {
        if (Lod == LODModels.Num() - 1)
            LODModels.Remove(Lod);
        return;
    }
    while (Lod >= LODModels.Num())
        new(LODModels) FStaticLODModel;

    FStaticLODModel *Model = &LODModels(Lod);
    Model->Clear();
    Model->DistanceFactor = DistanceFactor;

    if (Reduction != 1.f) {
        if (CollapseMap.Items.Num()) {
            INT NumPoints = Points.Items.Num();
            FLOAT Target = Max<FLOAT>(unk_dc, NumPoints * Reduction);
            INT Limit = Min(appRound(Target), NumPoints);
            for (INT i = 0; i < Triangles.Items.Num(); i++) {
                if (FaceLevels.Items(i) <= Limit) {
                    FMeshTriangle Triangle = Triangles.Items(i);
                    FMeshTriangle NewTriangle;
                    NewTriangle.iWedge[0] = NewTriangle.iWedge[1] = NewTriangle.iWedge[2] = 0;
                    for (INT k = 0; k < 3; k++) {
                        INT Wedge = Triangle.iWedge[k];
                        while (Wedges.Items(Wedge).iVertex >= Limit && Wedge) {
                            Wedge = CollapseMap.Items(Wedge);
                            if (Wedge < 0 || Wedge >= Wedges.Items.Num())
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
                        Model->Faces.Items.AddItem(Face);
                    }
                }
            }
        }
    } else {
        Model->Faces.Items.Add(Triangles.Items.Num());
        for (INT i = 0; i < Triangles.Items.Num(); i++) {
            Model->Faces.Items(i).MaterialIndex = Triangles.Items(i).MaterialIndex;
            for (INT k = 0; k < 3; k++)
                Model->Faces.Items(i).iWedge[k] = Triangles.Items(i).iWedge[k];
        }
    }

    Model->Wedges.Items.Add(Wedges.Items.Num());
    for (INT i = 0; i < Wedges.Items.Num(); i++)
        Model->Wedges.Items(i) = Wedges.Items(i);
    Model->Points.Items.Add(Points.Items.Num());
    for (INT i = 0; i < Points.Items.Num(); i++)
        Model->Points.Items(i) = Points.Items(i);
    Model->Influences.Items.AddExpanded(Influences.Items.Num(), sizeof(FVertexInfluence));
    for (INT i = 0; i < Influences.Items.Num(); i++)
        Model->Influences.Items(i) = Influences.Items(i);

    Model->unk_fc = 0.02f;
    Model->MaxInfluences = Clamp<INT>(MaxInfluences, 1, 7);
    if (bOrderFaces)
        OrderFaces(Model);
    CompactModel(Model);
    BuildSkinningStreams(Model, this);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_1443e0(USkeletalMesh *Mesh, INT Lod, FLOAT Reduction, FLOAT Factor, INT Count, UBOOL b)
{
    Escape(&GMalloc);
    Mesh->GenerateLodModel(Lod, Reduction, Factor, Count, b);
    Mesh->GenerateLodModel(0, 1.f, 1.f, 4, 0);
    Mesh->GenerateLodModel(1, 0.7f, 0.5f, 1, 0);
}
