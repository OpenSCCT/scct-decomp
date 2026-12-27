// render_streams.cpp -- sizes, cache ids and access functions of the render resources
//
// Every function here is one slot of the vtable of its class. The classes are the ones earlier
// units recovered; each lists only the members the functions reach. Slot names follow what the
// callers of the slots do with them.

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/stream_vertex.h"
#include "../materials/texture_format.h"
#include "../core/containers.h"
#include "../materials/solid_color_texture.h"
#include "raw_streams.h"

#include "vertex_component.h"
#include "../canvas/canvas_util.h"
#include "sprite_vertex_stream.h"
class UStaticMesh;
struct FStaticMeshBatch;
class FRenderInterface;
class UMaterial;
class UModel;

#pragma pack(push, 4)

class FStreamVertexStream : public FVertexStream {
public:
    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual INT GetStride();
    virtual INT HintDynamic();
    virtual INT UseNPatches();
    virtual INT GetComponents(FVertexComponent *Components);
    virtual void GetStreamData(void *Dest);
    virtual void GetRawStreamData(void **Dest, INT FirstVertex);
    TArray<FStreamVertex> Vertices;             // 0x04

    virtual INT GetSize();
};

// The vertices of a batch of static meshes.
class FStaticMeshBatchVertexStream : public FVertexStream {
public:
    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual INT GetStride();
    virtual INT HintDynamic();
    virtual INT UseNPatches();
    virtual INT GetComponents(FVertexComponent *Components);
    virtual void GetStreamData(void *Dest);
    virtual void GetRawStreamData(void **Dest, INT FirstVertex);
    FStaticMeshBatch *Batch;                    // 0x04
    QWORD CacheId;                              // 0x08
    INT Size;                                   // 0x10

    virtual INT GetSize();
};

// The triangles of a static mesh batch in the order of their distance.
class FStaticMeshBatchSortedIndexBuffer : public FIndexBuffer {
public:
    virtual INT GetRevision();
    virtual INT GetSize();
    virtual void GetContents(void *Dest);
    FStaticMeshBatch *Batch;                    // 0x04
    INT *ElementIndices;                        // 0x08
    INT NumElements;                            // 0x0c
    FVector ViewOrigin;                         // 0x10
    QWORD CacheId;                              // 0x1c

    virtual QWORD GetCacheId();
};

// The triangles of a static mesh section in the order of their distance.
class FSortedIndexBuffer : public FIndexBuffer {
public:
    virtual INT GetRevision();
    virtual INT GetSize();
    virtual void GetContents(void *Dest);
    UStaticMesh *StaticMesh;                    // 0x04
    INT SectionIndex;                           // 0x08
    FVector ViewOrigin;                         // 0x0c
    BYTE unk_18[0x28 - 0x18];
    _WORD BaseVertexIndex;                      // 0x28
    UBOOL ReverseOrder;                         // 0x2c
    QWORD CacheId;                              // 0x30

    virtual QWORD GetCacheId();
};

struct FTriangleIndices {
    _WORD Vertices[3];
};

// The surfaces an index buffer or a light's vertex stream is made for.
class FBspNodeList {
public:
    UModel *Model;
    INT SectionIndex;
    INT NumNodes;
    INT NumTriangles;                           // 0x0c
};

// The triangles of a list of surfaces.
class FIndexBuffer_14f4a0 : public FIndexBuffer {
public:
    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual void GetContents(void *Dest);
    FBspNodeList *List;                        // 0x04

    virtual INT GetSize();
};

struct FBspLightVertex {
    FVector Point;
    FColor Color;
    BYTE unk_10[0x20 - 0x10];
};

// The vertices of the surfaces a dynamic light reaches.
class FBspLightVertexStream : public FVertexStream {
public:
    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual INT GetStride();
    virtual INT HintDynamic();
    virtual INT UseNPatches();
    virtual INT GetComponents(FVertexComponent *Components);
    virtual void GetStreamData(void *Dest);
    virtual void GetRawStreamData(void **Dest, INT FirstVertex);
    QWORD CacheId;                              // 0x04
    FBspNodeList *Section;                      // 0x0c

    virtual INT GetSize();
};

#pragma pack(pop)

// 0x112670: slot 0 of FCanvasUtil
QWORD FCanvasUtil::GetCacheId()
{
    return CacheId;
}

// 0x112680: slot 3 of FCanvasUtil
INT FCanvasUtil::GetSize()
{
    return Vertices.Num() * sizeof(FCanvasVertex);
}

// 0x112930: slot 3 of the color stream
INT FRawColorStream::GetSize()
{
    return Colors.Num() * sizeof(FColor);
}

// 0x112a20: slot 15 of FSolidColorTexture
void FSolidColorTexture::GetTextureData(INT MipIndex, void *Dest, INT Pitch, ETextureFormat Format,
                                        UBOOL ColoredMips)
{
    *static_cast<FColor *>(Dest) = Color;
}

// 0x112a30: slot 14 of FSolidColorTexture
void *FSolidColorTexture::GetRawTextureData(INT MipIndex)
{
    return &Color;
}

// 0x112aa0: slot 3 of FStaticMeshBatchVertexStream
INT FStaticMeshBatchVertexStream::GetSize()
{
    return Size;
}

// 0x117f80: slot 3 of FCoronaVertexStream
INT FCoronaVertexStream::GetSize()
{
    return sizeof(Vertices);
}

// 0x1466c0: slot 2 of FVertexPool
INT FVertexPool::GetStride()
{
    return Stream->GetStride();
}

// 0x1466d0: slot 6 of FVertexPool
INT FVertexPool::GetComponents(FVertexComponent *Components)
{
    return Stream->GetComponents(Components);
}

// 0x1466e0: slot 7 of FVertexPool
void FVertexPool::GetStreamData(void *Dest)
{
    Stream->GetStreamData(Dest);
}

// 0x1466f0: slot 8 of FVertexPool
void FVertexPool::GetRawStreamData(void **Dest, INT FirstVertex)
{
    Stream->GetRawStreamData(Dest, FirstVertex);
}

// 0x14b3d0: slot 0 of FStaticMeshBatchSortedIndexBuffer
QWORD FStaticMeshBatchSortedIndexBuffer::GetCacheId()
{
    return CacheId;
}

// 0x14c4f0: slot 0 of FSortedIndexBuffer
QWORD FSortedIndexBuffer::GetCacheId()
{
    return CacheId;
}

// 0x14f500: slot 2 of FIndexBuffer_14f4a0
INT FIndexBuffer_14f4a0::GetSize()
{
    return List->NumTriangles * sizeof(FTriangleIndices);
}

// 0x14fbf0: slot 3 of FBspLightVertexStream
INT FBspLightVertexStream::GetSize()
{
    return Section->NumTriangles * 3 * sizeof(FBspLightVertex);
}

// 0x1fd540: slot 3 of the stream of 32-byte vertices
INT FStreamVertexStream::GetSize()
{
    return Vertices.Num() * sizeof(FStreamVertex);
}
