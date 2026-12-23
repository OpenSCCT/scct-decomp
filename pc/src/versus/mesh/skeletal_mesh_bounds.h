// skeletal_mesh_bounds.h -- skeletal meshes as the bounds builder (Versus 0x1456d0) uses them
//
// The layout is the one of mesh/vertex_mesh.h, read from the retail code of the mesh classes. The
// box has the accessors that the shipped editor's build of the same function shows; their names are
// invented.
#ifndef VERSUS_MESH_SKELETAL_MESH_BOUNDS_H
#define VERSUS_MESH_SKELETAL_MESH_BOUNDS_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/feedback_context.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_destroy.h"
#include "../core/array_add_item.h"
#include "../core/lazy_array.h"
#include "../level/primitive.h"

typedef unsigned int size_t;

// The engine packs its structures to four bytes.
#pragma pack(push, 4)

inline FBox::FBox(const FVector &InMin, const FVector &InMax) : Min(InMin), Max(InMax)
{
    Min = GMath_UnitX;
    Max = GMath_Zero;
    *this += InMin;
    *this += InMax;
}

class AActor;

class UMesh : public UPrimitive {
public:
    BYTE unk_50[0xf4 - 0x50];
};

class USkeletalMesh : public UMesh {
public:
    TLazyArray<FVector> Points;                             // 0xf4
};

class UMeshInstance : public UPrimitive {
public:
    virtual AActor *GetActor();
    virtual void VirtualSlot31();
    virtual UMesh *GetMesh();
};

class USkeletalMeshInstance : public UMeshInstance {
public:
    void MeshBuildBounds();
};

#pragma pack(pop)

#endif
