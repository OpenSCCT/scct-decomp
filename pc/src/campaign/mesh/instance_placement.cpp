// instance_placement.cpp -- where a mesh, its bones and its bounds are in the world
#include "../core/feedback_context.h"
#include "../engine/editor_globals.h"
#include "../math/app_math.h"
#include "skeletal_mesh.h"

// USkeletalMeshInstance::SetScale: scales the mesh itself. The name is the one of the Versus source.
void USkeletalMeshInstance::SetScale(FVector NewScale)
{
    USkeletalMesh *Mesh = (USkeletalMesh *)GetMesh();
    Mesh->Scale = NewScale;
    Mesh->LodRadius = Max(Abs(Mesh->Scale.X), Max(Abs(Mesh->Scale.Y), Abs(Mesh->Scale.Z))) * Mesh->BoundingSphere.W * (5.f / 128.f);
}

// USkeletalMeshInstance::MeshBuildBounds: fits the box and the sphere around the points of the reference pose, then makes
// the box larger. It grows less downwards. The name is the one of the Versus source.
void USkeletalMeshInstance::MeshBuildBounds()
{
    USkeletalMesh *Mesh = (USkeletalMesh *)GetMesh();
    GWarn->StatusUpdatef(0, 0, L"Bounding skeletal mesh");
    Mesh->BoundingBox = FBox(&Mesh->Points(0), Mesh->Points.Num());
    Mesh->BoundingSphere = FSphere(&Mesh->Points(0), Mesh->Points.Num());

    FBox Box = Mesh->BoundingBox;
    FVector Center = (Box.Min + Box.Max) * 0.5f;
    Mesh->BoundingBox.Min = (Box.Min - Center) + Box.Min;
    Mesh->BoundingBox.Max = (Box.Max - Center) + Box.Max;
    Mesh->BoundingBox.Min.Z = (Box.Min.Z - Center.Z) * 0.1f + Box.Min.Z;
    Mesh->BoundingSphere.W *= 1.4f;
}

// USkeletalMeshInstance::MeshToWorld: the matrix from the mesh to the world. The name is the one of the Versus source.
FMatrix USkeletalMeshInstance::MeshToWorld(UBOOL bIgnorePivot)
{
    FMatrix Result;
    FVector Pivot = Owner->PrePivot;
    Pivot.Z += StepDamping;
    if (bIgnorePivot)
        Pivot = GDefaultVector;
    if (bNoPivot)
        Result = FScaleMatrix(Owner->DrawScale3D * Owner->DrawScale * Mesh->Scale) * FRotationMatrix(Owner->Rotation) *
                 FTranslationMatrix(Owner->Location);
    else
        Result = FScaleMatrix(Owner->DrawScale3D * Owner->DrawScale * Mesh->Scale) * FRotationMatrix(Mesh->RotOrigin) *
                 FRotationMatrix(Owner->Rotation) * FTranslationMatrix(Pivot + Owner->Location);
    if (!bNoOrigin) {
        Result.M[3][0] += -Mesh->Origin | FVector(Result.M[0][0], Result.M[1][0], Result.M[2][0]);
        Result.M[3][1] += -Mesh->Origin | FVector(Result.M[0][1], Result.M[1][1], Result.M[2][1]);
        Result.M[3][2] += -Mesh->Origin | FVector(Result.M[0][2], Result.M[1][2], Result.M[2][2]);
    }
    return Result;
}

// USkeletalMesh::GetRenderBoundingBox: the box of the mesh and of the static meshes that hang on it
FBox USkeletalMesh::GetRenderBoundingBox(const AActor *Owner)
{
    FBox Box = BoundingBox;
    UBOOL bInRootSpace = 0;
    USkeletalMeshInstance *Instance = (USkeletalMeshInstance *)MeshGetInstance(Owner);
    if (!GIsEditor && Owner && Instance && (Owner->bIsPawn || (Instance->IsAnimating(0) && Instance->unk_198 < 4))) {
        if (Instance->BoundingBox.IsValid) {
            bInRootSpace = 1;
            Box = Instance->BoundingBox;
        }
    }
    for (INT i = 0; i < Owner->Attached.Num(); i++) {
        AActor *Other = Owner->Attached(i);
        if (Other && (!Other->bHidden || Other->bJustVisibleNight) && Other->DrawType == DT_StaticMesh &&
            Other->AttachmentBone != NAME_None && Other->GetPrimitive()) {
            FBox OtherBox = Other->GetPrimitive()->GetRenderBoundingBox(Other);
            OtherBox = OtherBox.TransformBy(Other->LocalToWorld());
            if (bInRootSpace)
                OtherBox = OtherBox.TransformBy(Instance->RootCoords.Inverse());
            else
                OtherBox = OtherBox.TransformBy(Owner->WorldToLocal());
            Box += OtherBox;
        }
    }
    return Box;
}
