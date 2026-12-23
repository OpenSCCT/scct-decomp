// versus_vertex_mesh_get_verts.cpp -- the world positions of a vertex mesh's current frame
#include "versus_vertex_mesh_render.h"

#include "versus_asm_transform_point.h"

__forceinline FVector FVector::TransformPointBy(const FCoords &Coords) const
{
    FVector Temp;
    ASMTransformPoint(Coords, *this, Temp);
    return Temp;
}

// UVertMeshInstance::GetMeshVerts
void UVertMeshInstance::GetMeshVerts(AActor *Owner, FVector *Out, INT Stride, INT &Count)
{
    TArray<FVector> Verts;
    UVertMesh *Mesh = (UVertMesh *)GetMesh();
    Verts.AddZeroed(Mesh->VertexCount);
    GetFrame(Owner, 0, &Verts(0), sizeof(FVector), Count, 1);

    FCoords Coords;
    UBOOL bNoOrigin = unk_74;
    if (bNoOrigin) {
        Coords = GMath.UnitCoords * Owner->Location * Owner->Rotation
            * FScale(Mesh->Scale * Owner->DrawScale3D * Owner->DrawScale, 0, SHEER_None);
    } else {
        Coords = GMath.UnitCoords * (Owner->Location + Owner->PrePivot) * Owner->Rotation
            * Mesh->RotOrigin * FScale(Mesh->Scale * Owner->DrawScale3D * Owner->DrawScale, 0, SHEER_None);
        Coords.Origin += Mesh->Origin;
    }
    FVector *Dest = Out;
    for (INT i = 0; i < Count; i++) {
        *Dest = Verts(i).TransformPointBy(Coords);
        Dest = (FVector *)((BYTE *)Dest + Stride);
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_GetMeshVerts(UVertMeshInstance *Instance, AActor *Owner, FVector *Out, INT Stride,
                         INT &Count)
{
    Escape(&GMalloc);
    Escape(&GMath);
    Instance->UVertMeshInstance::GetMeshVerts(Owner, Out, Stride, Count);
}
