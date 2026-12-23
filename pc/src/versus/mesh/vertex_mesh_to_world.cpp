// vertex_mesh_to_world.cpp -- the transformation from a vertex mesh to the world
#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "vertex_mesh_render.h"

// UVertMeshInstance::MeshToWorld
FMatrix UVertMeshInstance::MeshToWorld()
{
    AActor *Actor = Owner;
    UVertMesh *VertMesh = Mesh;
    UBOOL bNoOrigin = unk_74;
    FMatrix Result;
    if (bNoOrigin)
        Result = FScaleMatrix(Actor->DrawScale * Actor->DrawScale3D * VertMesh->Scale)
                 * FRotationMatrix(Actor->Rotation) * FTranslationMatrix(Actor->Location);
    else
        Result = FScaleMatrix(Actor->DrawScale * Actor->DrawScale3D * VertMesh->Scale)
                 * FRotationMatrix(VertMesh->RotOrigin) * FRotationMatrix(Actor->Rotation)
                 * FTranslationMatrix(OwnerActor()->Location + OwnerActor()->PrePivot);

    FVector XAxis(Result.M[0][0], Result.M[1][0], Result.M[2][0]);
    FVector YAxis(Result.M[0][1], Result.M[1][1], Result.M[2][1]);
    FVector ZAxis(Result.M[0][2], Result.M[1][2], Result.M[2][2]);
    if (!bNoOrigin) {
        Result.M[3][0] += -VertMesh->Origin | XAxis;
        Result.M[3][1] += -VertMesh->Origin | YAxis;
        Result.M[3][2] += -VertMesh->Origin | ZAxis;
    }
    return Result;
}
