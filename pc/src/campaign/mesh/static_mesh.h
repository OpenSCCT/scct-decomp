// static_mesh.h -- UStaticMesh, a mesh without bones, and what it is made of
//
// Offsets, sizes and element types come from the constructor (0xc2010), Serialize (0xc4e50) and the functions of
// static_mesh.cpp. Names are taken over from the Versus sources where the member does the same work there.
#ifndef CAMPAIGN_MESH_STATIC_MESH_H
#define CAMPAIGN_MESH_STATIC_MESH_H

#include "../core/lazy_array.h"
#include "../level/primitive.h"
#include "../render/vertex_streams.h"

class UMaterial;

// The engine packs its structures to four bytes.
#pragma pack(push, 4)

// The triangles of one material: 0x1c bytes. The property "Materials" shows an array of them in the editor. The
// constructor sets the last five members in the order of the Versus one, which proves their names.
struct FStaticMeshSection {
    UMaterial *Material;            // 0x00
    INT        unk_4;
    INT        unk_8;
    INT        unk_c;               // in packages from version 121 on
    _WORD      NumTriangles;        // 0x10
    _WORD      NumPrimitives;       // 0x12
    _WORD      FirstIndex;          // 0x14
    _WORD      MinVertexIndex;      // 0x16
    _WORD      MaxVertexIndex;      // 0x18
    _WORD      unk_1a;
};

FArchive &operator<<(FArchive &Ar, FStaticMeshSection &Section);            // 0xb6b70

// A corner of a static mesh: 0x1c bytes. 0xb8760 compares two of them: the position exactly, the numbers of 16 bits
// and three bytes of each of the last members with a tolerance.
struct FStaticMeshVertex {
    FVector Position;
    short   U, V;                   // 0x0c, in fixed point (0xb67f0)
    DWORD   unk_10;
    DWORD   unk_14;
    DWORD   unk_18;
};

// The corners of a static mesh as a vertex buffer: 0x34 bytes (table 0x110ce25c).
class FStaticMeshVertexStream : public FVertexStream {
public:
    TArray<FStaticMeshVertex> Vertices;     // 0x14
    INT                       NumVertices;  // 0x20, counts when Vertices is empty
    INT                       unk_24;
    INT                       Revision;     // 0x28
    INT                       unk_2c;       // what VirtualSlot1 answers
    INT                       Size;         // 0x30, in bytes when Vertices is empty

    FStaticMeshVertexStream() : unk_24(0)
    {
        CacheId = MakeCacheID(GNextStaticMeshCacheId, CID_StaticMeshStream);
        Revision = 0;
        unk_2c = 0;
        Size = 0;
        NumVertices = 0;
    }
    void Serialize(FArchive &Ar, UBOOL bKeepOnDevice);                      // 0xc1210
    virtual INT  GetRevision();                                             // 0xc1a80
    virtual INT  VirtualSlot1();                                            // 0xc1aa0
    virtual void VirtualSlot2(INT InSlot1, INT InSize);                     // 0xc1ab0
    virtual INT  GetStride();                                               // 0xc1a90
    virtual INT  GetSize();                                                 // 0xc1ae0
    virtual void GetStreamData(void *Dest, INT First, INT Count);           // 0xc1af0
    virtual void GetRawStreamData(void **Dest, INT FirstVertex);            // 0xc1b20
};

// A node of the tree that sorts the triangles by place: 0x28 bytes (0xbfc10). A node with triangles has a box, any
// other has the numbers of four further nodes. The name is invented.
struct FStaticMeshTreeNode {
    TSArray<_WORD> Triangles;       // 0x00
    INT            unk_8;
    union {
        struct { FLOAT Min[3], Max[3]; BYTE IsValid; } Box;     // 0x0c, an FBox
        short Children[4];                                      // 0x0c
    };
};

// Some triangles and the box around them: 0x24 bytes (0xbfcb0). The name is invented.
struct FStaticMeshTriangleGroup {
    TSArray<_WORD> Triangles;
    FBox           Box;
};

// A triangle as the editor made it: 0x84 bytes (0xb6ab0).
struct FStaticMeshTriangle {
    FStaticMeshVertex Vertices[3];  // 0x00
    FVector           Normal;       // 0x54, name unproved
    FVector           unk_60;       // this one and the next are not stored
    FVector           unk_6c;
    UMaterial        *Material;     // 0x78
    INT               unk_7c;
    INT               unk_80;
};

FArchive &operator<<(FArchive &Ar, FStaticMeshVertex &Vertex);              // 0xb67f0
FArchive &operator<<(FArchive &Ar, FStaticMeshTriangle &Triangle);          // 0xb6ab0
FArchive &operator<<(FArchive &Ar, FStaticMeshTreeNode &Node);              // 0xbfc10
FArchive &operator<<(FArchive &Ar, FStaticMeshTriangleGroup &Group);        // 0xbfcb0

// Colors as a vertex buffer: 0x2c bytes (table 0x110d9ab8). The name comes from the tag of its allocation.
class FRawColorStream : public FVertexStream {
public:
    TArray<FColor> Colors;          // 0x14
    INT            Revision;        // 0x20
    INT            unk_24;          // what VirtualSlot1 answers
    INT            unk_28;

    FRawColorStream();                                                      // 0x1a79d0
    void Serialize(FArchive &Ar, UBOOL bKeepOnDevice);                      // 0x1a7a20
    virtual INT  GetRevision();                                             // 0x1a5050
    virtual INT  VirtualSlot1();                                            // 0xc1b80
    virtual void VirtualSlot2(INT InSlot1, INT In28);                       // 0xc1b90
    virtual INT  GetStride();                                               // 0x1a5060
    virtual INT  GetSize();                                                 // 0x1a5b30
    virtual void GetStreamData(void *Dest, INT First, INT Count);           // 0x1a5b40
    virtual void GetRawStreamData(void **Dest, INT FirstVertex);            // 0x1a5b60
};

// Engine.StaticMesh: 0x1e4 bytes, 33 virtual functions (table at 0x110ce298). Names that no evidence gives are
// invented; members whose purpose is not known are named by their offset.
class UStaticMesh : public UPrimitive {
public:
    TArray<FStaticMeshSection>          Materials;              // 0x54, a property
    TArray<FStaticMeshSection>          unk_60;                 // the sections of unk_15c
    TArray<INT>                         unk_6c;
    TArray<INT>                         unk_78;
    TSArray<BYTE>                       CollisionTriangles;     // 0x84, three corners and a section each, in bytes
                                                                // or in words
    TSArray<FStaticMeshTriangleGroup>   unk_8c;
    TArray<FStaticMeshTreeNode>         CollisionNodes;         // 0x94
    TSArray<FVector>                    CollisionVertices;      // 0xa0
    TSArray<UObject *>                  unk_a8;
    DWORD                               CollisionFlags;         // 0xb0, 1: CollisionTriangles holds bytes
    INT                                 UseVertexColor;         // 0xb4
    TLazyArray<FStaticMeshTriangle>     RawTriangles;           // 0xb8
    TLazyArray<DWORD>                   unk_d0;
    INT                                 unk_e8;
    INT                                 unk_ec;
    INT                                 unk_f0;
    INT                                 unk_f4;
    FStaticMeshVertexStream             VertexStream;           // 0xf8
    FRawColorStream                    *ColorStream;            // 0x12c, only with UseVertexColor
    FRawIndexBuffer                     IndexBuffer;            // 0x130
    FRawIndexBuffer                     unk_15c;
    FRawIndexBuffer                     unk_188;
    INT                                 unk_1b4;
    INT                                 unk_1b8;
    INT                                 unk_1bc;
    INT                                 unk_1c0;                // half the number of indices in unk_188
    INT                                 SaveCount;              // 0x1c4, grows with every saving
    INT                                 unk_1c8;
    INT                                 unk_1cc;
    INT                                 unk_1d0;
    INT                                 unk_1d4;
    FLOAT                               unk_1d8;
    INT                                 unk_1dc;
    BYTE                                bWritesDepth;           // 0x1e0, of any material
    BYTE                                bTranslucent;           // 0x1e1
    BYTE                                bSelfLit;               // 0x1e2

    UStaticMesh();                                                                          // 0xc2010
    virtual ~UStaticMesh() { ConditionalDestroy(); }                                        // 0xc4320

    void StaticConstructor();                                                               // 0xb8980
    void UpdateMaterialFlags();                                                             // 0xb77b0
    void CollectTextures(TArray<UTexture *> &Textures);                                     // 0xb7870

    virtual void PostLoad();                                                                // 8: 0xb5de0
    virtual void Destroy();                                                                 // 9: 0xc4a00
    virtual void Serialize(FArchive &Ar);                                                   // 10: 0xc4e50
    virtual void PostEditChange();                                                          // 16: 0xb7a00
    virtual UBOOL PointCheck(FCheckResult &Result, AActor *Owner, FVector Location,
                             FVector Extent, DWORD ExtraNodeFlags);                         // 24: 0xba5e0
    virtual UBOOL LineCheck(FCheckResult &Result, AActor *Owner, FVector End, FVector Start,
                            FVector Extent, DWORD TraceFlags);                              // 25: 0xbdf00
    virtual FBox GetRenderBoundingBox(const AActor *Owner);                                 // 26: 0xb57e0
    virtual FSphere GetRenderBoundingSphere(const AActor *Owner);                           // 27: 0xb7840
    virtual FBox GetCollisionBoundingBox(const AActor *Owner);                              // 28: 0xb8bf0
    virtual void RebuildLighting(AActor *Owner, UBOOL bOption);                             // 29: 0xb5ae0
    virtual FVector GetEncroachExtent(AActor *Owner);                                       // 30: 0xb7940
    virtual FVector GetEncroachCenter(AActor *Owner);                                       // 31: 0xb79a0
    virtual void VirtualSlot32(INT, INT, INT, INT);                                         // 32: 0xc0310

    DECLARE_LAZY_CLASS_IN(UStaticMesh, L"Engine")
};

#pragma pack(pop)

// What one light does to a part of an instance: 0x10 bytes (0xc1190). The names are invented.
struct FStaticMeshLightInfo {
    AActor       *Light;            // unproved
    TArray<BYTE>  Visibility;       // 0x04
};

// The baked colors of an instance: 0x30 bytes (table 0x110ce278). The name is invented.
class FStaticMeshColorStream : public FRawColorStream {
public:
    INT NumVertices;                // 0x2c, answers for Colors when they are only on the device

    FStaticMeshColorStream() : NumVertices(0) {}                            // 0xc1b60
    void Serialize(FArchive &Ar, UBOOL bKeepOnDevice)
    {
        FRawColorStream::Serialize(Ar, bKeepOnDevice);
        if (Ar.GetPackageVer() >= 0x77)
            Ar << NumVertices;
    }
    virtual INT GetSize();                                                  // 0xc1bb0
};

// Engine.StaticMeshInstance: 0x68 bytes, 24 virtual functions (table 0x110cec48). What an actor keeps of its own
// for its static mesh.
class UStaticMeshInstance : public UObject {
public:
    TArray<TArray<FStaticMeshLightInfo> > Lights;               // 0x28, name unproved
    FStaticMeshColorStream                ColorStream;          // 0x34
    INT                                   SaveCount;            // 0x64, name unproved

    UStaticMeshInstance() : SaveCount(0) {}                                                 // 0xc64a0
    virtual ~UStaticMeshInstance() { ConditionalDestroy(); }                                // 0xc6510
    virtual void Serialize(FArchive &Ar);                                                   // 10: 0xc0610

    DECLARE_LAZY_CLASS_IN(UStaticMeshInstance, L"Engine")
};

#endif // CAMPAIGN_MESH_STATIC_MESH_H
