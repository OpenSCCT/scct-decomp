// lod_mesh.h -- the meshes with levels of detail and the state their instances share
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// MeshGetInstanceClass, GetActor, SetActor, SetStatus.
#ifndef VERSUS_MESH_LOD_MESH_H
#define VERSUS_MESH_LOD_MESH_H

#include "../core/mesh_records.h"
#include "lod_mesh_records.h"
#include "mesh.h"

// Engine.LodMesh: 0xf4 bytes, virtual table 0x30a730
class ULodMesh : public UMesh {
public:
    INT                   InternalVersion;  // +0x54
    INT                   VertexCount;      // +0x58
    TArray<FMeshVert>     Verts;            // +0x5c
    TArray<UMaterial *>   Materials;        // +0x68
    FVector               Scale;            // +0x74
    FVector               Origin;           // +0x80
    FRotator              RotOrigin;        // +0x8c
    TArray<_WORD>         FaceLevel;        // +0x98
    TArray<FMeshFace>     Faces;            // +0xa4
    TArray<_WORD>         CollapseWedgeThus;    // +0xb0
    TArray<FMeshWedge>    Wedges;           // +0xbc
    TArray<FMeshMaterial> MaterialInfos;    // +0xc8, name invented
    FLOAT                 LODStrength;      // +0xd4
    FLOAT                 LODDistanceScale; // +0xd8
    INT                   LODMinVerts;      // +0xdc
    INT                   unk_e0;
    FLOAT                 LODZDisplace;     // +0xe4
    INT                   unk_e8;
    INT                   unk_ec;
    INT                   unk_f0;

    ULodMesh();                             // 0xa3d40
    virtual ~ULodMesh();
    virtual void Serialize(FArchive &Ar);
    virtual UClass *MeshGetInstanceClass();
    virtual void MemFootprint(INT *A, INT *B, INT C);                       // slot 31

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    static void InternalConstructor(void *Mem);
};

#pragma pack(push, 4)

// Engine.LodMeshInstance: 0x78 bytes, virtual table 0x30a950
class ULodMeshInstance : public UMeshInstance {
public:
    UMesh  *Mesh;                           // +0x50
    AActor *Owner;                          // +0x54
    INT     Status;                         // +0x58
    __int64 LastFrame;                      // +0x5c
    FLOAT   LastAnimFrame;                  // +0x64
    INT     unk_68;
    INT     unk_6c;
    UBOOL   unk_70;
    UBOOL   unk_74;

    ULodMeshInstance() {}
    virtual ~ULodMeshInstance();
    virtual AActor *GetActor();
    virtual void SetActor(AActor *InOwner);
    virtual UMesh *GetMesh();
    virtual void SetMesh(UMesh *InMesh);
    virtual void SetStatus(INT InStatus);
    virtual INT GetStatus();
    virtual void GetMeshVerts(AActor *InOwner, FVector *Out, INT Stride, INT &Count);   // slot 71

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    static void InternalConstructor(void *Mem);
};

#pragma pack(pop)

#endif // VERSUS_MESH_LOD_MESH_H
