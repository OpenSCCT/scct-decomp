// vertex_mesh.cpp -- draws a vertex mesh instance
//
// The number of vertices to draw follows from the size of the mesh on screen. Wedges whose vertex
// is beyond that number are collapsed along the mesh's reduction order.
#include "../core/array_clear_plain.h"
#include "vertex_mesh_render.h"
#include "../core/array_remove.h"

extern "C" double __cdecl tan(double);
#pragma intrinsic(tan)
extern "C" __declspec(dllimport) double __cdecl floor(double);

inline FLOAT appTan(FLOAT Value) { return (FLOAT)tan(Value); }
inline double appFloor(double Value) { return floor(Value); }

#define PI 3.1415926535897932f

// UVertMeshInstance::Render
void UVertMeshInstance::Render(FDynamicActor *DynamicActor, FSceneNode *SceneNode,
                               TList<FDynamicLight *> *Lights,
                               TList<FProjectorRenderInfo *> *Projectors, FRenderInterface *RI)
{
    AActor *Owner = DynamicActor->Actor;
    UVertMesh *Mesh = (UVertMesh *)Owner->Mesh;
    if (!Mesh->Sections.Num())
        Mesh->BuildSections();

    FMatrix LocalToWorld = GIdentityMatrix;
    LocalToWorld = MeshToWorld();
    RI->SetTransform(0, LocalToWorld);

    FLOAT FovScale = appTan(SceneNode->Viewport->Actor->FovAngle * (PI / 360.f));
    FLOAT DetailScale = Mesh->VertexCount * 0.003f + 0.25f;
    FLOAT WidthScale = SceneNode->Viewport->SizeX * 0.00109375f + 0.3f;
    FLOAT Range = Max(1.f, SceneNode->Project(Owner->Location).W - Mesh->LODZDisplace)
        * Mesh->LODDistanceScale * DetailScale * FovScale;
    FLOAT Quality = Owner->LODBias / Range * Owner->DrawScale3D.GetAbsMax() * Mesh->LODStrength
        * Abs(Owner->DrawScale) * WidthScale * 530.f;
    INT Count;
    INT NumVerts = Min(
        (INT)appFloor(Max((FLOAT)Mesh->LODMinVerts, Quality * Mesh->VertexCount) + 0.5f),
        Mesh->VertexCount);

    if (Mesh->Sections.Num() && Owner->unk_228) {
        Count = NumVerts;
        GetFrame(Owner, SceneNode, Mesh->VertexStream.Vertices.Data, sizeof(FStreamVertex), Count,
                 0);

        FRawIndexBuffer IndexBuffer;
        IndexBuffer.Indices.Empty(Mesh->Faces.Num() * 3);
        TArray<INT> SectionFaces;
        TArray<FSmoothSection> &Sections = Mesh->Sections;
        INT i;
        for (i = 0; i < Mesh->Sections.Num(); i++) {
            Mesh->Sections(i).FirstIndex = IndexBuffer.Indices.Num();
            INT FaceIndex = Mesh->Sections(i).FirstFace;
            INT NumFaces = 0;
            for (INT j = 0; j < Mesh->Sections(i).NumFaces; j++, FaceIndex++) {
                if (Mesh->FaceLevel(FaceIndex) <= NumVerts) {
                    FMeshFace Face = Mesh->Faces(FaceIndex);
                    for (INT k = 0; k < 3; k++) {
                        INT Wedge = Face.iWedge[2 - k];
                        INT Vertex;
                        while ((Vertex = Mesh->Wedges(Wedge).iVertex) >= NumVerts)
                            Wedge = Mesh->CollapseWedgeThus(Wedge);
                        IndexBuffer.Indices.AddItem(Wedge);
                    }
                    NumFaces++;
                }
            }
            SectionFaces.AddItem(NumFaces);
        }

        if (!Owner->GetLightingActor()->bUnlit && SceneNode->Viewport->IsLit()) {
            INT MaxLights = Owner->MaxLights;
            INT NumLights = 0;
            RI->EnableLighting(1, 0, 0, 0, DynamicActor->BoundingSphere);
            for (TList<FDynamicLight *> *Light = Lights; Light && NumLights < MaxLights;
                 Light = Light->Next)
                RI->SetLight(NumLights++, Light->Element);
            RI->SetAmbientLight(DynamicActor->AmbientColor);
        } else {
            RI->EnableLighting(1, 0, 0, 0, DynamicActor->BoundingSphere);
            RI->SetAmbientLight(FColor(255, 255, 255, 255));
        }

        INT BaseVertex = RI->SetDynamicStream(0, &Mesh->VertexStream);
        INT FirstIndex = RI->SetDynamicIndexBuffer(&IndexBuffer, BaseVertex);
        for (i = 0; i < Mesh->Sections.Num(); i++) {
            FSmoothSection &Section = Sections(i);
            if (SectionFaces(i) && Mesh->Sections(i).NumFaces) {
                UMaterial *Material = Mesh->UMesh::MeshGetInstance(Owner)->GetMaterial(
                    Mesh->Materials(Section.MaterialIndex).TextureIndex, Owner);
                if (Section.MaterialIndex < DynamicActor->Actor->Skins.Num())
                    RI->SetMaterial(DynamicActor->Actor->GetSkin(Section.MaterialIndex));
                else
                    RI->SetMaterial(Material);
                RI->DrawPrimitive(0, Section.FirstIndex + FirstIndex, SectionFaces(i),
                                  Section.MinIndex, Section.MaxIndex);
            }
        }
    }
}
