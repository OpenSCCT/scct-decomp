// mesh_bounds.cpp -- bounds of a mesh and of a mesh instance
//
// Slot names follow the classes' recorded methods in render/small_render_methods.cpp and
// mesh/skeletal_mesh_instance.cpp; the box and the sphere are told apart by the size copied.
#include "../build.h"
#include "../object/object_unmerged.h"
#include "../math/core_math.h"

class AActor;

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
