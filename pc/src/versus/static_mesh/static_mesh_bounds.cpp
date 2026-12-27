// static_mesh_bounds.cpp -- bounds of a static mesh
//
// The table of UStaticMesh (0x10c04820) has both functions in the slots that level/primitive.h names.
// Other primitives share them, because the linker keeps one copy of equal functions.
#include "../build.h"
#include "../object/object_unmerged.h"
#include "../math/core_math.h"
#include "../level/primitive.h"

class UStaticMesh : public UPrimitive {
public:
    virtual FBox GetRenderBoundingBox(const AActor *Owner);
    virtual FSphere GetRenderBoundingSphere(const AActor *Owner);
};

// UStaticMesh::GetRenderBoundingBox
FBox UStaticMesh::GetRenderBoundingBox(const AActor *Owner)
{
    return BoundingBox;
}

// UStaticMesh::GetRenderBoundingSphere
FSphere UStaticMesh::GetRenderBoundingSphere(const AActor *Owner)
{
    return BoundingSphere;
}
