// mesh_instance_mesh_forwarders.cpp -- a mesh instance asks its mesh for the bounds
#include "../build.h"
#include "../object/object_unmerged.h"
#include "../math/core_math.h"
#include "../level/primitive.h"
#include "../math/identity_matrix.h"

class AActor;

class UMeshInstance : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual UPrimitive *GetMesh();                                      // slot 32, +0x80

    FBox GetCollisionBoundingBox(const AActor *Owner);
    FSphere GetCollisionBoundingSphere(const AActor *Owner);
    FMatrix MeshToWorld();
};

// UMeshInstance::GetCollisionBoundingBox
FBox UMeshInstance::GetCollisionBoundingBox(const AActor *Owner)
{
    return GetMesh()->GetRenderBoundingBox(Owner);
}

// UMeshInstance::GetCollisionBoundingSphere
FSphere UMeshInstance::GetCollisionBoundingSphere(const AActor *Owner)
{
    return GetMesh()->GetRenderBoundingSphere(Owner);
}

// UMeshInstance::MeshToWorld
FMatrix UMeshInstance::MeshToWorld()
{
    return GIdentityMatrix;
}
