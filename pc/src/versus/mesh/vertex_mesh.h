// vertex_mesh.h -- meshes animated by whole vertex frames, and their instances
//
// The layout is read from the retail code of the mesh classes (constructors, destructors and the
// functions in versus_vertex_mesh_*.cpp). Member names describe how the code uses each member; the
// ones without a use are named by offset.
#ifndef VERSUS_MESH_VERTEX_MESH_H
#define VERSUS_MESH_VERTEX_MESH_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/stream_vertex.h"
#include "../core/mesh_records.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_destroy.h"
#include "../core/array_clear.h"
#include "../core/array_add_item.h"
#include "../level/primitive.h"
#include "lod_mesh_records.h"

typedef unsigned int size_t;

// The engine packs its structures to four bytes.
#pragma pack(push, 4)

template <class T> inline void *operator new(size_t Size, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}

inline FBox::FBox(const FVector *Points, INT Count) : Min(GMath_UnitX), Max(GMath_Zero)
{
    for (INT i = 0; i < Count; i++)
        *this += Points[i];
}

// A list of vertices with a cache identifier.
class FMeshVertexStream {
public:
    FMeshVertexStream();
    virtual void VirtualSlot0();

    INT unk_4;
    TArray<FStreamVertex> Vertices;
    unsigned __int64 CacheId;
    INT Revision;
    INT unk_20;
    INT unk_24;
    INT unk_28;
};

// A list of 16-bit indices with a cache identifier.
class FRawIndexBuffer {
public:
    FRawIndexBuffer();
    virtual void VirtualSlot0();

    TArray<_WORD> Indices;
    unsigned __int64 CacheId;
    INT Revision;
};

// A run of triangles drawn with one material.
struct FSmoothSection {
    FSmoothSection();

    _WORD MaterialIndex;
    _WORD FirstIndex;
    _WORD MinIndex;
    _WORD MaxIndex;
    _WORD unk_8[3];
    _WORD FirstFace;
    _WORD NumFaces;
    FMeshVertexStream VertexStream;
    FRawIndexBuffer IndexBuffer;
};

class AActor;
class UMeshInstance;

class UMesh : public UPrimitive {
public:
    virtual UMeshInstance *MeshGetInstance(const AActor *Owner);

    UMeshInstance *DefaultInstance;
};

class ULodMesh : public UMesh {
public:
    INT unk_54;
    INT unk_58;
    TArray<FMeshVert> Verts;
    BYTE unk_68[0xa4 - 0x68];
    TArray<FMeshFace> Faces;
    BYTE unk_b0[0xbc - 0xb0];
    TArray<FMeshWedge> Wedges;
    BYTE unk_c8[0xf4 - 0xc8];
};

// Engine.VertMesh, named by its class registration (RVA 0xa2214). It keeps every animation frame as
// a full list of vertices.
class UVertMesh : public ULodMesh {
public:
    INT BuildSections();

    BYTE unk_f4[0x124 - 0xf4];
    TArray<FBox> BoundingBoxes;
    TArray<FSphere> BoundingSpheres;
    INT FrameVerts;
    INT AnimFrames;
    FMeshVertexStream VertexStream;
    BYTE unk_170[0x190 - 0x170];
    TArray<FSmoothSection> Sections;
};

class UMeshInstance : public UPrimitive {
public:
    virtual AActor *GetActor();
    virtual void VirtualSlot31();
    virtual UMesh *GetMesh();
};

class ULodMeshInstance : public UMeshInstance {
};

class UVertMeshInstance : public ULodMeshInstance {
public:
    void MeshBuildBounds();
};

#pragma pack(pop)

#endif
