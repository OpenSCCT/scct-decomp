// versus_render_stream_accessors.cpp -- cache ids, revisions, strides and sizes of the vertex
// streams and index buffers
//
// The interface names are those of versus_render_streams.h. The class names are invented unless a
// script class owns the stream; the layouts are the ones the drawing code of each class recovered.
#include "versus_static_mesh_arrays.h"
#include "versus_render_streams.h"

struct FVector { FLOAT X, Y, Z; };

#pragma pack(push, 4)

struct FMeshStreamVertex {
    FVector Position;
    FVector Normal;
    FLOAT U, V;
};

// The vertices of a vertex mesh (vtable 0x10c0bd48).
class FMeshVertexStream : public FVertexStream {
public:
    virtual unsigned __int64 GetCacheId();
    virtual INT GetRevision();
    virtual INT GetSize();
    virtual INT GetNumVertices();       // slot 9

    INT unk_4;
    TArray<FMeshStreamVertex> Vertices;
    unsigned __int64 CacheId;           // +0x14
    INT Revision;                       // +0x1c
};

struct FSpriteParticleVertex {
    FVector Position;
    DWORD Color;
    FLOAT Coordinates[4];
};

// A stream that owns its sprite vertices (vtable 0x10c0bcf0).
class FSpriteVertexStream : public FVertexStream {
public:
    virtual unsigned __int64 GetCacheId();

    TArray<FSpriteParticleVertex> Vertices;
    unsigned __int64 CacheId;           // +0x10
};

// The corners of one sprite emitter's particles (vtable 0x10c0bd14).
class FSpriteParticleVertexStream : public FSpriteVertexStream {
public:
    virtual INT GetSize();

    class USpriteEmitter *Emitter;
    INT NumParticles;                   // +0x1c
    class FLevelSceneNode *SceneNode;
};

// Two triangles for each particle (vtable 0x10c0bd38).
class FSpriteParticleIndexBuffer : public FIndexBuffer {
public:
    virtual INT GetSize();

    INT NumParticles;
    unsigned __int64 CacheId;
};

struct FStreamVertex {
    FVector Position;
    DWORD Color;
    FLOAT U, V;
};

// A stream that owns its trail vertices (vtable 0x10c04908).
class FTrailVertexStreamBase : public FVertexStream {
public:
    TArray<FStreamVertex> Vertices;
    unsigned __int64 CacheId;
};

// The vertices of one trail emitter (vtable 0x10c0492c).
class FTrailVertexStream : public FTrailVertexStreamBase {
public:
    virtual INT GetSize();

    class UTrailEmitter *Emitter;
    INT NumVertices;                    // +0x1c
    class FLevelSceneNode *SceneNode;
};

// The indices of one trail emitter (vtable 0x10c04950).
class FTrailIndexBuffer : public FIndexBuffer {
public:
    virtual INT GetSize();

    class UTrailEmitter *Emitter;
    INT NumIndices;                     // +0x08
    unsigned __int64 CacheId;
};

struct FStaticMeshUV {
    FLOAT U, V;
};

// One set of texture coordinates of a static mesh (vtable 0x10c048bc).
class FStaticMeshUVStream : public FVertexStream {
public:
    virtual INT GetStride();
    virtual INT GetSize();

    TArray<FStaticMeshUV> UVs;
    INT CoordinateIndex;
    unsigned __int64 CacheId;
    INT Revision;
};

// The rain's drops (vtable 0x10c03d78).
class FRainVertexStream : public FVertexStream {
public:
    virtual INT GetSize();

    TArray<FStreamVertex> Vertices;
    unsigned __int64 CacheId;
};

struct FModelVertex {
    FVector Position;
    FVector Normal;
    FLOAT U, V;
    FLOAT U2, V2;
};

// The vertices of a model (vtable 0x10c03b58).
class FModelVertexStream : public FVertexStream {
public:
    virtual INT GetSize();

    TArray<FModelVertex> Vertices;
    unsigned __int64 CacheId;
    INT Revision;
};

struct FLineVertex {
    FVector Point;
    DWORD Color;
};

// Lines collected for one draw call (vtable 0x10c03788).
class FLineBatcher : public FVertexStream {
public:
    virtual INT GetSize();

    TArray<FLineVertex> Vertices;
    unsigned __int64 CacheId;
};

#pragma pack(pop)

// FMeshVertexStream::GetCacheId
unsigned __int64 FMeshVertexStream::GetCacheId()
{
    return CacheId;
}

// FMeshVertexStream::GetRevision
INT FMeshVertexStream::GetRevision()
{
    return Revision;
}

// FMeshVertexStream::GetSize: only the vertices LimitVertices lets through.
INT FMeshVertexStream::GetSize()
{
    return GetNumVertices() * sizeof(FMeshStreamVertex);
}

// FSpriteParticleVertexStream::GetSize: four corners for each particle.
INT FSpriteParticleVertexStream::GetSize()
{
    return NumParticles * 4 * sizeof(FSpriteParticleVertex);
}

// FSpriteParticleIndexBuffer::GetSize
INT FSpriteParticleIndexBuffer::GetSize()
{
    return NumParticles * 6 * sizeof(_WORD);
}

// FSpriteVertexStream::GetCacheId
unsigned __int64 FSpriteVertexStream::GetCacheId()
{
    return CacheId;
}

// FTrailVertexStream::GetSize
INT FTrailVertexStream::GetSize()
{
    return NumVertices * sizeof(FStreamVertex);
}

// FTrailIndexBuffer::GetSize
INT FTrailIndexBuffer::GetSize()
{
    return NumIndices * sizeof(_WORD);
}

// FStaticMeshUVStream::GetStride
INT FStaticMeshUVStream::GetStride()
{
    return sizeof(FStaticMeshUV);
}

// FStaticMeshUVStream::GetSize
INT FStaticMeshUVStream::GetSize()
{
    return UVs.Num() * sizeof(FStaticMeshUV);
}

// FRainVertexStream::GetSize
INT FRainVertexStream::GetSize()
{
    return Vertices.Num() * sizeof(FStreamVertex);
}

// FModelVertexStream::GetSize
INT FModelVertexStream::GetSize()
{
    return Vertices.Num() * sizeof(FModelVertex);
}

// FLineBatcher::GetSize
INT FLineBatcher::GetSize()
{
    return Vertices.Num() * sizeof(FLineVertex);
}
