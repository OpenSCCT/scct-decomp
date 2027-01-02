// actor_skeleton.cpp -- AActor and APawn: two calls into the skeleton of the mesh
#include "../object/class.h"
#include "pawns.h"
#include "skeleton_controls.h"

// AActor::VirtualSlot146: lets the skeleton forget one of its aim bones. The class has no name for it.
void AActorSkeleton::ForgetAimBone()
{
    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass()))
        ((USkeletonControls *)Mesh->MeshGetInstance(this))->ForgetAimBone();
}

// APawn::AddDeltaToHumanik: moves the goals of the limbs by Delta. The name is that of the native.
void APawn::AddDeltaToHumanik(const FVector &Delta)
{
    if (Mesh && Mesh->IsA(USkeletalMesh::StaticClass())) {
        Mesh->MeshGetInstance(this);
        if (MeshInstance)
            ((USkeletonControls *)MeshInstance)->MoveHumanik(Delta);
    }
}
