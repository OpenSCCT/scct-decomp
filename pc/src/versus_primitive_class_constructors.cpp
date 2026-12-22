// versus_primitive_class_constructors.cpp -- constructors of the primitive classes with few members,
// and the functions that place such an object in storage already allocated
//
// The members listed are the ones the constructors set. Members named after an offset are not
// identified.
#include "versus_primitive_import_construction.h"

class UMesh : public UPrimitive {
public:
    UMesh();
    virtual ~UMesh();
    static void InternalConstructor(void *Storage);

    INT unk_50;
    BYTE unk_54[0x8];
};

// A volume bounded by planes (vtable 0x10c03940).
class UConvexVolume : public UPrimitive {
public:
    UConvexVolume();
    virtual ~UConvexVolume();
    static void InternalConstructor(void *Storage);

    TArray<FElement_4> unk_50;
    TArray<FElement_4> unk_5c;
    FLOAT unk_68;
    INT unk_6c;
    INT unk_70;
    INT unk_74;
};

class UMeshInstance : public UPrimitive {
public:
    UMeshInstance() {}
    virtual ~UMeshInstance();
    BYTE unk_50[0x8];
};

class ULodMeshInstance : public UMeshInstance {
public:
    ULodMeshInstance() {}
    virtual ~ULodMeshInstance();
    BYTE unk_58[0x20];
};

// A mesh instance animated by vertex keys (vtable 0x10c0a830).
class UVertMeshInstance : public ULodMeshInstance {
public:
    UVertMeshInstance();
    virtual ~UVertMeshInstance();

    TArray<FVector> unk_78;
    TArray<FVector> unk_84;
    BYTE unk_90[0x9c - 0x90];
    INT unk_9c;
};

// UMesh::UMesh
UMesh::UMesh() : unk_50(0) {}

// UConvexVolume::UConvexVolume
UConvexVolume::UConvexVolume() : unk_68(1.0f), unk_74(0) {}

// UVertMeshInstance::UVertMeshInstance
UVertMeshInstance::UVertMeshInstance() : unk_9c(0) {}

// UMesh::InternalConstructor
void UMesh::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) UMesh;
}

// UConvexVolume::InternalConstructor
void UConvexVolume::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) UConvexVolume;
}

// Scaffolding for the link, not part of the unit.
void Escape(void (*Function)(void *));
void Driver_PrimitiveClassConstructors(void *Storage)
{
    Escape(&UMesh::InternalConstructor);
    Escape(&UConvexVolume::InternalConstructor);
    if (Storage)
        new ((EInternal *)Storage) UVertMeshInstance;
}
