// versus_vertex_mesh_get_verts.cpp -- the world positions of a vertex mesh's current frame
#include "versus_vertex_mesh_render.h"

// The hand-written x87 block that retail has on its own at 0x40a30 and expands inside callers.
__forceinline void ASMTransformPoint(const FCoords &Coords, const FVector &InVector,
                                      FVector &OutVector)
{
    __asm {
        mov esi, InVector
        mov edx, Coords
        mov edi, OutVector
        fld dword ptr [esi]
        fld dword ptr [esi + 4]
        fld dword ptr [esi + 8]
        fxch st(2)
        fsub dword ptr [edx]
        fxch
        fsub dword ptr [edx + 4]
        fxch st(2)
        fsub dword ptr [edx + 8]
        fxch
        fld st(0)
        fmul dword ptr [edx + 12]
        fld st(1)
        fmul dword ptr [edx + 24]
        fxch st(2)
        fmul dword ptr [edx + 36]
        fxch st(4)
        fld st(0)
        fmul dword ptr [edx + 16]
        fld st(1)
        fmul dword ptr [edx + 28]
        fxch st(2)
        fmul dword ptr [edx + 40]
        fxch
        faddp st(3), st(0)
        faddp st(5), st(0)
        faddp st(2), st(0)
        fxch st(2)
        fld st(0)
        fmul dword ptr [edx + 20]
        fld st(1)
        fmul dword ptr [edx + 32]
        fxch st(2)
        fmul dword ptr [edx + 44]
        fxch
        faddp st(4), st(0)
        faddp st(4), st(0)
        faddp st(1), st(0)
        fxch
        fstp dword ptr [edi]
        fstp dword ptr [edi + 4]
        fstp dword ptr [edi + 8]
    }
}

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
