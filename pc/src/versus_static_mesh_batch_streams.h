// versus_static_mesh_batch_streams.h -- static mesh sections of one material, merged into shared
// vertex and index buffers
//
// The names of the native mesh, batch and render data members are descriptive, as in
// versus_static_mesh_render_types.h, whose batch classes describe the same storage from outside.
#ifndef VERSUS_STATIC_MESH_BATCH_STREAMS_H
#define VERSUS_STATIC_MESH_BATCH_STREAMS_H

#include "versus_render_streams.h"
#include "versus_static_mesh_arrays.h"
#include "versus_mem_mark.h"

// The engine packs its structures to four bytes.
#pragma pack(push, 4)

template <class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }
template <class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FLOAT SizeSquared() const { return X * X + Y * Y + Z * Z; }
};

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : FVector(InX, InY, InZ), W(InW) {}
    FPlane(const FVector &V) : FVector(V), W(0.f) {}
    FPlane operator-(FPlane V) const
    {
        FPlane Result;
        Result.X = X - V.X;
        Result.Y = Y - V.Y;
        Result.Z = Z - V.Z;
        Result.W = W - V.W;
        return Result;
    }
};

struct FMatrix {
    FLOAT M[4][4];

    FPlane TransformFPlane(const FPlane &P) const;              // 0x4fe60
    FVector TransformFVector(const FVector &V) const
    {
        return TransformFPlane(FPlane(V.X, V.Y, V.Z, 1.f));
    }
    FPlane TransformNormal(const FVector &V) const
    {
        return TransformFPlane(FPlane(V.X, V.Y, V.Z, 0.f));
    }
};

struct FColor {
    BYTE B, G, R, A;

    FColor() {}
    FColor(BYTE InR, BYTE InG, BYTE InB, BYTE InA) : B(InB), G(InG), R(InR), A(InA) {}
    void operator+=(FColor Other);                              // 0x121880, saturates
};

struct FStaticMeshVertex {
    FVector Position;
    FVector Normal;
};

struct FStaticMeshUV {
    FLOAT U, V;
};

struct FStaticMeshVertexStream {
    void *VTable;
    TArray<FStaticMeshVertex> Vertices;                         // 0x04
    BYTE unk_10[0x1c - 0x10];
};

struct FStaticMeshColorStream {
    void *VTable;
    TArray<FColor> Colors;                                      // 0x04
    BYTE unk_10[0x1c - 0x10];
};

struct FStaticMeshUVStream {
    void *VTable;
    TArray<FStaticMeshUV> UVs;                                  // 0x04
    BYTE unk_10[0x20 - 0x10];
};

struct FStaticMeshIndexBuffer {
    void *VTable;
    TArray<_WORD> Indices;                                      // 0x04
    BYTE unk_10[0x1c - 0x10];
};

struct FStaticMeshSection {
    INT unk_0;
    UBOOL IsStrip;                                              // 0x04
    _WORD FirstIndex;                                           // 0x08
    _WORD MinVertexIndex;                                       // 0x0a
    _WORD MaxVertexIndex;                                       // 0x0c
    _WORD NumTriangles;                                         // 0x0e
    _WORD NumPrimitives;                                        // 0x10
};

class UStaticMesh {
public:
    BYTE unk_0[0x50];
    TArray<FStaticMeshSection> Sections;                        // 0x50
    FStaticMeshVertexStream VertexStream;                       // 0x5c
    FStaticMeshColorStream ColorStream;                         // 0x78
    FStaticMeshColorStream AlphaStream;                         // 0x94
    TArray<FStaticMeshUVStream> UVStreams;                      // 0xb0
    INT unk_bc;
    FStaticMeshIndexBuffer IndexBuffer;                         // 0xc0
};

class UStaticMeshInstance {
public:
    BYTE unk_0[0x28];
    TArray<FStaticMeshLightInfo> Lights;                        // 0x28
    FStaticMeshColorStream ColorStream;                         // 0x34
};

// The render data of an actor.
struct FDynamicActor {
    AActor *Actor;                                              // 0x00
    INT Revision;
    FLOAT Determinant;                                          // 0x08
    INT unk_c;
    FMatrix LocalToWorld;                                       // 0x10
    FMatrix WorldToLocal;                                       // 0x50
    BYTE unk_90[0xa8 - 0x90];
    FPlane BoundingSphere;                                      // 0xa8
    FColor AmbientColor;                                        // 0xb8
};

class AActor {
public:
    FDynamicActor *GetActorRenderData();                        // 0x90c90

    BYTE unk_0[0x100];
    UStaticMesh *StaticMesh;                                    // 0x100
    BYTE unk_104[0x12c - 0x104];
    FDynamicActor *ActorRenderData;                             // 0x12c
    BYTE unk_130[0x134 - 0x130];
    INT RenderRevision;                                         // 0x134
    BYTE unk_138[0x22c - 0x138];
    UStaticMeshInstance *StaticMeshInstance;                    // 0x22c
    BYTE unk_230[0x2ec - 0x230];
    BITFIELD unk_2ec_0 : 24;                                    // 0x2ec
    BITFIELD bUnlit : 1;
    BITFIELD unk_2ec_25 : 7;
};

class FStaticMeshBatch;

// One section of one actor.
struct FStaticMeshBatchElement {
    AActor *Actor;                                              // 0x00
    INT SectionIndex;                                           // 0x04
    INT FirstIndex;                                             // 0x08
    INT NumPrimitives;                                          // 0x0c
    _WORD MinVertexIndex;                                       // 0x10
    _WORD MaxVertexIndex;                                       // 0x12
};

class FStaticMeshBatchVertexStream : public FVertexStream {
public:
    FStaticMeshBatch *Batch;                                    // 0x04
    unsigned __int64 CacheId;                                   // 0x08
    INT Size;                                                   // 0x10
    INT NumUVs;                                                 // 0x14
    INT Stride;                                                 // 0x18
    UBOOL HasNormals;                                           // 0x1c

    virtual unsigned __int64 GetCacheId();
    virtual INT GetRevision();
    virtual INT GetStride();
    virtual INT GetSize();
    virtual INT HintDynamic();
    virtual INT UseNPatches();
    virtual INT GetComponents(FVertexComponent *Components);
    virtual void GetStreamData(void *Dest);
    virtual void GetRawStreamData(void **Dest, INT FirstVertex);
};

class FStaticMeshBatchIndexBuffer : public FIndexBuffer {
public:
    FStaticMeshBatch *Batch;                                    // 0x04
    unsigned __int64 CacheId;                                   // 0x08
    INT Size;                                                   // 0x10

    virtual unsigned __int64 GetCacheId();
    virtual INT GetRevision();
    virtual INT GetSize();
    virtual void GetContents(void *Data);
};

class FStaticMeshBatch {
public:
    void *Material;                                             // 0x00
    UBOOL Sorted;                                               // 0x04
    TArray<FStaticMeshBatchElement> Elements;                   // 0x08
    FStaticMeshBatchVertexStream Vertices;                      // 0x14
    FStaticMeshBatchIndexBuffer Indices;                        // 0x34
};

// Elements of a batch whose nearby triangles are sorted back to front from a view point.
class FStaticMeshBatchSortedIndexBuffer : public FIndexBuffer {
public:
    FStaticMeshBatch *Batch;                                    // 0x04
    INT *ElementIndices;                                        // 0x08
    INT NumElements;                                            // 0x0c
    FVector ViewOrigin;                                         // 0x10
    unsigned __int64 CacheId;                                   // 0x1c
    INT Size;                                                   // 0x24

    virtual unsigned __int64 GetCacheId();
    virtual INT GetRevision();
    virtual INT GetSize();
    virtual void GetContents(void *Data);
};

#pragma pack(pop)

#endif // VERSUS_STATIC_MESH_BATCH_STREAMS_H
