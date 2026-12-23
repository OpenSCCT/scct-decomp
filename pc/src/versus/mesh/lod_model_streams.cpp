// lod_model_streams.cpp -- turning a skeletal detail level into the streams it renders from
#include "lod_model_streams.h"
#include "../core/array_clear.h"

// BuildSkinningStreams (invented name): fills the skinning stream, the skinning points, the
// index buffer and the material sections from the wedges, faces, points and influences.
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
                   Model->Influences(NextInfluence).PointIndex == Point) {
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

// Scaffolding for the link, not part of the unit: the end of the caller, 0x1443e0. It must sit in
// this file for the link to choose the retail argument registers.
void Escape(void *);
void CollectActiveBones(FStaticLODModel *Model, USkeletalMesh *Mesh);
void Driver_GenerateLodModel(USkeletalMesh *Mesh, FStaticLODModel *Models, INT Lod)
{
    FStaticLODModel *Model = &Models[Lod];
    Escape(&GMalloc);
    CollectActiveBones(Model, Mesh);
    BuildSkinningStreams(Model, Mesh);
}
