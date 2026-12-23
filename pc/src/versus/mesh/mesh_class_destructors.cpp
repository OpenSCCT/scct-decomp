// mesh_class_destructors.cpp -- destructors of the mesh classes and mesh instances
//
// Each destructor runs UObject::ConditionalDestroy before the members and the parent class
// are destroyed.
#include "../core/member_array_types.h"
#include "../object/object_destroy.h"

// A rain primitive: two arrays after the parent class.
class UERainPrimitive : public UPrimitive {
public:
    virtual ~UERainPrimitive();

    BYTE unk_54[0x4];
    TArray<FElement_18> unk_58;
    BYTE unk_64[0x10];
    TArray<_WORD> unk_74;
};

// A record of a mesh's sections: an array of 32-byte elements and an array of words.
struct FMeshRecord_5c {
    BYTE unk_0[0x1c];
    TArray<FElement_20> unk_1c;
    BYTE unk_28[0x1c];
    TArray<_WORD> unk_44;
    BYTE unk_50[0xc];
};

// A mesh section: a list of words and a list of records.
struct FMeshSection_2c {
    BYTE unk_0[0x8];
    TArray<_WORD> unk_8;
    BYTE unk_14[0xc];
    TArray<FMeshRecord_5c> unk_20;
};

// An animation sequence of a mesh; its destructor is at RVA 0x86010.
struct FMeshAnimSequence {
    ~FMeshAnimSequence();
    BYTE unk_0[0x2c];
};

// A mesh class that is not identified: its vtable is at 0x10c0a6b0.
class ULodMesh_c0a6b0 : public ULodMesh {
public:
    virtual ~ULodMesh_c0a6b0();

    TArray<FElement_4> unk_f4;
    TArray<FElement_4> unk_100;
    TArray<FElement_4> unk_10c;
    TArray<FMeshAnimSequence> unk_118;
    TArray<FElement_18> unk_124;
    TArray<FElement_10> unk_130;
    BYTE unk_13c[0x10];
    TArray<FElement_20> unk_14c;
    BYTE unk_158[0x18];
    FMeshSection_2c unk_170[4];
};

// A mesh instance class that is not identified: its vtable is at 0x10c0a830.
class ULodMeshInstance_c0a830 : public ULodMeshInstance {
public:
    virtual ~ULodMeshInstance_c0a830();

    TArray<FVector> unk_78;
    TArray<FVector> unk_84;
};

class USkeletalMeshInstance : public ULodMeshInstance {
public:
    virtual ~USkeletalMeshInstance();

    BYTE unk_78[0x9c - 0x78];
    TArray<FElement_20> unk_9c;
    TArray<struct FElement_a52a0> unk_a8;
    TArray<FElement_30> unk_b4;
    BYTE unk_c0[0x100 - 0xc0];
    TArray<FElement_90> unk_100;
    TArray<FElement_3c> unk_10c;
    TArray<FElement_44> unk_118;
    TArray<FElement_44> unk_124;
    BYTE unk_130[0x8];
    TArray<FElement_10> unk_138;
    TArray<FVector> unk_144;
    TArray<FName> unk_150;
    BYTE unk_15c[0x178 - 0x15c];
    TArray<FElement_30> unk_178;
    BYTE unk_184[0x360 - 0x184];
    TArray<FVector> unk_360;
};

// An element with a destructor of its own at RVA 0xa52a0.
struct FElement_a52a0 {
    ~FElement_a52a0();
    BYTE unk_0[0x18];
};

// UERainPrimitive::~UERainPrimitive
UERainPrimitive::~UERainPrimitive()
{
    ConditionalDestroy();
}

// ULodMeshInstance_c0a830::~ULodMeshInstance_c0a830
ULodMeshInstance_c0a830::~ULodMeshInstance_c0a830()
{
    ConditionalDestroy();
}

// ULodMesh::~ULodMesh
ULodMesh::~ULodMesh()
{
    ConditionalDestroy();
}

// ULodMesh_c0a6b0::~ULodMesh_c0a6b0
ULodMesh_c0a6b0::~ULodMesh_c0a6b0()
{
    ConditionalDestroy();
}

// USkeletalMeshInstance::~USkeletalMeshInstance
USkeletalMeshInstance::~USkeletalMeshInstance()
{
    ConditionalDestroy();
}

// Scaffolding for the link, not part of the unit.
void Driver_MeshDestructors(UERainPrimitive *Rain, ULodMeshInstance_c0a830 *Instance,
                            ULodMesh *Mesh, USkeletalMeshInstance *Skeletal)
{
    Rain->UERainPrimitive::~UERainPrimitive();
    Instance->ULodMeshInstance_c0a830::~ULodMeshInstance_c0a830();
    Mesh->ULodMesh::~ULodMesh();
    Skeletal->USkeletalMeshInstance::~USkeletalMeshInstance();
}
void Driver_MeshArrays(ULodMesh_c0a6b0 *Mesh, USkeletalMeshInstance *Instance)
{
    Mesh->ULodMesh_c0a6b0::~ULodMesh_c0a6b0();
    Mesh->unk_118.~TArray();
    Mesh->unk_170[0].~FMeshSection_2c();
    Mesh->unk_170[0].unk_20.~TArray();
    Mesh->unk_170[0].unk_20(0).~FMeshRecord_5c();
    Instance->unk_a8.~TArray();
}
