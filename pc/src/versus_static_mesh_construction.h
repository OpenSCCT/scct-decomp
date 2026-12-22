// versus_static_mesh_construction.h -- a static mesh as its constructor sees it
//
// The members are those of versus_static_mesh_archive_types.h; the element types of the arrays
// matter here only for their size.
#ifndef VERSUS_STATIC_MESH_CONSTRUCTION_H
#define VERSUS_STATIC_MESH_CONSTRUCTION_H

#include "versus_object_construction.h"

class FArchive;

// Constants the engine reaches through pointers.
extern const FVector *GMath_UnitX;
extern const FVector *GMath_Zero;

// One corner of a primitive's bounds.
// FAKEMATCH: the original is FVector with a copy constructor that copies each component; the shared
// FVector has none.
struct FBoundsCorner {
    FLOAT X, Y, Z;
    FBoundsCorner(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
};

// A primitive's bounding sphere: center and radius.
struct FBoundsSphere {
    FLOAT X, Y, Z, W;
    FBoundsSphere() : X(0.f), Y(0.f), Z(0.f), W(0.f) {}
};

class UPrimitive : public UObject {
public:
    UPrimitive() : BoundsMin(*GMath_UnitX), BoundsMax(*GMath_Zero) {}
    virtual ~UPrimitive();

    FBoundsCorner BoundsMin;                                // +0x28
    FBoundsCorner BoundsMax;                                // +0x34
    FBoundsSphere BoundsSphere;                             // +0x40
};

struct FElement_4 { BYTE unk_0[0x4]; };
struct FElement_8 { BYTE unk_0[0x8]; };
struct FElement_c { BYTE unk_0[0xc]; };
struct FElement_10 { BYTE unk_0[0x10]; };
struct FElement_14 { BYTE unk_0[0x14]; };
struct FElement_18 { BYTE unk_0[0x18]; };

#pragma pack(push, 4)

// The next cache identifier; each cached resource takes one.
extern unsigned __int64 GCacheIdCounter;

inline unsigned __int64 MakeCacheId(DWORD Kind)
{
    return GCacheIdCounter++ * 0x100 + Kind;
}

class FStaticMeshVertexStream {
public:
    FStaticMeshVertexStream();                              // 0xcda60
    virtual void VirtualSlot0();

    TArray<FElement_18> Vertices;
    unsigned __int64 CacheId;
    INT Revision;
};

class FRawColorStream {
public:
    FRawColorStream();                                      // 0x1128d0
    virtual void VirtualSlot0();

    TArray<FElement_4> Colors;
    unsigned __int64 CacheId;
    INT Revision;
};

class FStaticMeshColorStream : public FRawColorStream {     // vtable 0x10c048e4
public:
    FStaticMeshColorStream() {}
    virtual void VirtualSlot0();
};

class FRawIndexBuffer {
public:
    FRawIndexBuffer();                                      // 0x1126e0
    virtual void VirtualSlot0();

    TArray<_WORD> Indices;
    unsigned __int64 CacheId;
    INT Revision;
};

// Elements with a destructor of their own.
struct FStaticMeshUVStream {
    ~FStaticMeshUVStream();                                 // 0xcd430
    BYTE unk_0[0x20];
};
struct FStaticMeshTriangle {
    BYTE unk_0[0x104];
};

// The part of a lazy array that remembers where its data is in the package file.
class FLazyLoader {
public:
    FLazyLoader() : SavedAr(0), SavedPos(0) {}
    virtual void Load() = 0;
    virtual void Unload() = 0;

    FArchive *SavedAr;
    INT SavedPos;
};

template <class T> class TLazyArray : public FLazyLoader, public TArray<T> {
public:
    TLazyArray(INT InNum = 0) : TArray<T>(InNum) {}
    ~TLazyArray();
    virtual void Load();
    virtual void Unload();
};

class UStaticMesh : public UPrimitive {
public:
    UStaticMesh();                                          // 0xcab30
    virtual ~UStaticMesh();

    TArray<FElement_14> Sections;                           // +0x50
    FStaticMeshVertexStream VertexStream;                   // +0x5c
    FStaticMeshColorStream ColorStream;                     // +0x78
    FStaticMeshColorStream AlphaStream;                     // +0x94
    TArray<FStaticMeshUVStream> UVStreams;                  // +0xb0
    INT unk_bc;
    FRawIndexBuffer IndexBuffer;                            // +0xc0
    TArray<FElement_c> Materials;                           // +0xdc
    TSimpleArray<FElement_10> CollisionPlanes;              // +0xe8
    TSimpleArray<FElement_8> CollisionTriangles;            // +0xf0
    TArray<FElement_c> CollisionNodes;                      // +0xf8
    INT unk_104;
    FStaticMeshVertexStream SimpleVertexStream;             // +0x108
    TSimpleArray<FElement_10> SimpleCollisionPlanes;        // +0x124
    TSimpleArray<FElement_8> SimpleCollisionTriangles;      // +0x12c
    TArray<FElement_c> SimpleCollisionNodes;                // +0x134
    UBOOL UseSimpleLineCollision;                           // +0x140
    UBOOL UseSimpleBoxCollision;                            // +0x144
    UBOOL UseVertexColor;                                   // +0x148
    TLazyArray<FStaticMeshTriangle> RawTriangles;           // +0x14c
    TLazyArray<FStaticMeshTriangle> SimpleRawTriangles;     // +0x164
    INT InternalVersion;                                    // +0x17c
    UObject *LegacyVertexBuffer;                            // +0x180
    UObject *LegacyIndexBuffer;                             // +0x184
    UObject *unk_188;
    INT unk_18c;
    INT unk_190;
};

#pragma pack(pop)

#endif // VERSUS_STATIC_MESH_CONSTRUCTION_H
