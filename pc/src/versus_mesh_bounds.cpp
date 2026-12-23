// versus_mesh_bounds.cpp -- bounds of a mesh and of a mesh instance
//
// Slot names follow the classes' recorded methods in versus_small_render_methods.cpp and
// versus_vd5_item_0125.cpp; the box and the sphere are told apart by the size copied.
#include "versus_build.h"
#include "versus_unreal_object.h"

class AActor;

struct FVector {
    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FLOAT X, Y, Z;
};
struct FBox {
    FBox() {}
    FVector Min, Max;
};
struct FSphere {
    FSphere() {}
    FVector Center;
    FLOAT Radius;
};

class UPrimitive : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual FBox GetRenderBoundingBox(const AActor *Owner);
    virtual FSphere GetRenderBoundingSphere(const AActor *Owner);
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();

    FBox BoundingBox;
    FSphere BoundingSphere;
};

class UMeshInstance;

class UMesh : public UPrimitive {
public:
    virtual FBox GetRenderBoundingBox(const AActor *Owner);
    virtual FSphere GetRenderBoundingSphere(const AActor *Owner);
    virtual UMeshInstance *MeshGetInstance(const AActor *Owner);
};

class UMeshInstance : public UPrimitive {
public:
    virtual FSphere GetRenderBoundingSphere(const AActor *Owner);
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual UMesh *GetMesh();
};

// UMesh::GetRenderBoundingBox
FBox UMesh::GetRenderBoundingBox(const AActor *Owner)
{
    return UMesh::MeshGetInstance(Owner)->GetRenderBoundingBox(Owner);
}

// UMesh::GetRenderBoundingSphere
FSphere UMesh::GetRenderBoundingSphere(const AActor *Owner)
{
    return UMesh::MeshGetInstance(Owner)->GetRenderBoundingSphere(Owner);
}

// UMeshInstance::GetRenderBoundingSphere
FSphere UMeshInstance::GetRenderBoundingSphere(const AActor *Owner)
{
    return GetMesh()->BoundingSphere;
}
