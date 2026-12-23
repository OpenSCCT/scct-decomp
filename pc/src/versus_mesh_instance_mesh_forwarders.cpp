// versus_mesh_instance_mesh_forwarders.cpp -- a mesh instance asks its mesh for the bounds
#include "versus_build.h"
#include "versus_unreal_object.h"

class AActor;

struct FVector { FLOAT X, Y, Z; };

struct FBox {
    FVector Min;
    FVector Max;
    BYTE IsValid;
};

struct FSphere {
    FVector Center;
    FLOAT Radius;
};

struct FMatrix { FLOAT M[4][4]; };

extern FMatrix GIdentityMatrix;

class UPrimitive : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual FBox GetCollisionBoundingBox(const AActor *Owner);          // slot 24, +0x60
    virtual FSphere GetCollisionBoundingSphere(const AActor *Owner);    // slot 25, +0x64
};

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
    return GetMesh()->GetCollisionBoundingBox(Owner);
}

// UMeshInstance::GetCollisionBoundingSphere
FSphere UMeshInstance::GetCollisionBoundingSphere(const AActor *Owner)
{
    return GetMesh()->GetCollisionBoundingSphere(Owner);
}

// UMeshInstance::MeshToWorld
FMatrix UMeshInstance::MeshToWorld()
{
    return GIdentityMatrix;
}
