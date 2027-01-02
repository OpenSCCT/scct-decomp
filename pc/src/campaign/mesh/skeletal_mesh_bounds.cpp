// skeletal_mesh_bounds.cpp -- the box that a skeletal mesh is hit with and the sphere that it is drawn in
#include "skeletal_views.h"
#include "sphere_views.h"
#include "../actor/actor.h"
#include "../engine/editor_globals.h"

// USkeletalMesh::GetRenderBoundingSphere: the sphere around the mesh and the static meshes that hang on it
FSphere USkeletalMesh::GetRenderBoundingSphere(const AActor *Owner)
{
    UMeshInstance *Instance = MeshGetInstance(Owner);
    if (!GIsEditor && Owner && Owner->bIsPawn && Instance && Instance->BoundingBox.IsValid)
        return Instance->BoundingSphere;
    FSphere Sphere = BoundingSphere;
    for (INT i = 0; i < Owner->Attached.Num(); i++) {
        AActor *Other = Owner->Attached(i);
        if (Other && (!Other->bHidden || Other->bJustVisibleNight) && Other->DrawType == DT_StaticMesh &&
            Other->AttachmentBone != NAME_None && Other->GetPrimitive()) {
            UPrimitive *Primitive = Other->GetPrimitive();
            FSphere OtherSphere = Primitive->GetRenderBoundingSphere(Other).TransformBy(Other->LocalToWorld());
            OtherSphere = OtherSphere.TransformBy(Owner->WorldToLocal());
            Sphere += OtherSphere;
        }
    }
    return Sphere;
}

// USkeletalMesh::GetCollisionBoundingBox: the box around the mesh at the place of its owner
FBox USkeletalMesh::GetCollisionBoundingBox(const AActor *Owner)
{
    UMeshInstance *Instance = MeshGetInstance(Owner);
    if (Owner && Owner->bIsPawn && Instance->BoundingBox.IsValid)
        return Instance->BoundingBox.TransformBy(Instance->MeshToWorld(1));
    return BoundingBox.TransformBy(Instance->MeshToWorld(1));
}
