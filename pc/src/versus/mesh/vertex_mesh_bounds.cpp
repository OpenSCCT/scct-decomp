// vertex_mesh_bounds.cpp -- bounding volumes of every animation frame of a vertex mesh
#include "vertex_mesh.h"
#include "../core/feedback_context.h"
#include "../core/array_remove.h"

// UVertMeshInstance::MeshBuildBounds
void UVertMeshInstance::MeshBuildBounds()
{
    UVertMesh *Mesh = (UVertMesh *)GetMesh();
    GWarn->StatusUpdatef(0, 0, L"Bounding mesh");

    TArray<FVector> AllFrames;
    for (INT i = 0; i < Mesh->AnimFrames; i++) {
        TArray<FVector> OneFrame;
        for (INT j = 0; j < Mesh->FrameVerts; j++) {
            FVector Vertex = Mesh->Verts(i * Mesh->FrameVerts + j).Vector();
            OneFrame.AddItem(Vertex);
            AllFrames.AddItem(Vertex);
        }
        Mesh->BoundingBoxes(i) = FBox(&OneFrame(0), OneFrame.Num());
        Mesh->BoundingSpheres(i) = FSphere(&OneFrame(0), OneFrame.Num());
    }
    Mesh->BoundingBox = FBox(&AllFrames(0), AllFrames.Num());
    Mesh->BoundingSphere = FSphere(&AllFrames(0), AllFrames.Num());
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_Bounds(UVertMeshInstance *Instance)
{
    Escape(&GMalloc);
    Instance->MeshBuildBounds();
}
