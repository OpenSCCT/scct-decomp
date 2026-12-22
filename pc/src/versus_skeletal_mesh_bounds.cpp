// versus_skeletal_mesh_bounds.cpp -- bounding volumes of a skeletal mesh's reference pose
// (Versus 0x1456d0).
#include "versus_skeletal_mesh_bounds.h"

// USkeletalMeshInstance::MeshBuildBounds: fits the box and the sphere around the points of the
// reference pose, then makes the box twice as large, except downwards, where it grows by a tenth of
// its half height.
void USkeletalMeshInstance::MeshBuildBounds()
{
    USkeletalMesh *Mesh = (USkeletalMesh *)GetMesh();
    GWarn->StatusUpdatef(0, 0, L"Bounding skeletal mesh");
    Mesh->Points.Load();

    TArray<FVector> Points;
    for (INT i = 0; i < Mesh->Points.Num(); i++)
        Points.AddItem(Mesh->Points(i));
    Mesh->BoundingBox = FBox(&Points(0), Points.Num());
    Mesh->BoundingSphere = FSphere(&Points(0), Points.Num());

    // The frame keeps the temporary of a scaled vector for the upper corner. A factor of one leaves
    // no other trace; whether the lower corner had one too cannot be seen.
    FBox Box = Mesh->BoundingBox;
    FVector Center = Box.GetCenter();
    FVector NewMin = Box.GetMin() + (Box.GetMin() - Center);
    NewMin.Z = Box.GetMin().Z + (Box.GetMin().Z - Center.Z) * 0.1f;
    FVector NewMax = Box.GetMax() + (Box.GetMax() - Center) * 1.f;
    Mesh->BoundingBox = FBox(NewMin, NewMax);
    Mesh->BoundingSphere.W *= 1.4f;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_SkeletalBounds(USkeletalMeshInstance *Instance)
{
    Escape(&GMalloc);
    Instance->MeshBuildBounds();
}
