// versus_render_stream_slots.cpp -- sizes, cache ids and access functions of the render resources
//
// Every function here is one slot of the vtable of its class. The classes are the ones earlier
// units recovered; each lists only the members the functions reach. Slot names follow what the
// callers of the slots do with them.

typedef unsigned char BYTE;
typedef unsigned short _WORD;
typedef unsigned long DWORD;
typedef int INT;
typedef DWORD UBOOL;
typedef float FLOAT;
typedef unsigned __int64 QWORD;

struct FVector {
    FLOAT X, Y, Z;
};

struct FColor {
    BYTE B, G, R, A;
};

template<class T> class TArray {
public:
    INT Num() const { return ArrayNum; }

    T *Data;
    INT ArrayNum;
    INT ArrayMax;
};

struct FVertexComponent {
    INT Type;
    INT Function;
};

enum ETextureFormat { TEXF_RGBA8 = 5 };

class UStaticMesh;
class FStaticMeshBatch;
class FRenderInterface;
class UMaterial;
class UModel;

#pragma pack(push, 4)

class FRenderResource {
public:
    virtual QWORD GetCacheId() = 0;
    virtual INT GetRevision() = 0;
};

class FVertexStream : public FRenderResource {
public:
    virtual INT GetStride() = 0;
    virtual INT GetSize() = 0;
    virtual INT HintDynamic() = 0;
    virtual INT UseNPatches() = 0;
    virtual INT GetComponents(FVertexComponent *Components) = 0;
    virtual void GetStreamData(void *Dest) = 0;
    virtual void GetRawStreamData(void **Dest, INT FirstVertex) = 0;
};

class FIndexBuffer : public FRenderResource {
public:
    virtual INT GetSize() = 0;
    virtual void GetContents(void *Data) = 0;
};

struct FCanvasVertex {
    FVector Point;
    FColor Color;
    FLOAT U, V;
};

// Tiles and text collected for one draw call.
class FCanvasUtil : public FVertexStream {
public:
    INT PrimitiveType;                          // 0x04
    UMaterial *Material;                        // 0x08
    INT NumPrimitives;                          // 0x0c
    FRenderInterface *RI;                       // 0x10
    FLOAT ScreenToCanvas[4][4];                 // 0x14
    FLOAT CanvasToScreen[4][4];                 // 0x54
    TArray<FCanvasVertex> Vertices;             // 0x94
    QWORD CacheId;                              // 0xa0

    virtual QWORD GetCacheId();
    virtual INT GetSize();
};

// A stream of vertex colors.
class FRawColorStream : public FVertexStream {
public:
    TArray<FColor> Colors;                      // 0x04

    virtual INT GetSize();
};

// A stream of vertices of 32 bytes.
struct FStreamVertex {
    FVector Point;
    FVector Normal;
    FLOAT U, V;
};

class FStreamVertexStream : public FVertexStream {
public:
    TArray<FStreamVertex> Vertices;             // 0x04

    virtual INT GetSize();
};

// A texture of one texel.
class FSolidColorTexture {
public:
    virtual void *GetRawTextureData(INT MipIndex);
    virtual void GetTextureData(INT MipIndex, void *Dest, INT Pitch, ETextureFormat Format,
                                UBOOL ColoredMips);

    FColor Color;                               // 0x04
};

// The vertices of a batch of static meshes.
class FStaticMeshBatchVertexStream : public FVertexStream {
public:
    FStaticMeshBatch *Batch;                    // 0x04
    QWORD CacheId;                              // 0x08
    INT Size;                                   // 0x10

    virtual INT GetSize();
};

struct FSpriteVertex {
    FVector Point;
    FColor Color;
    FLOAT U, V;
};

// The four corners of a light's corona.
class FCoronaVertexStream : public FVertexStream {
public:
    FSpriteVertex Vertices[4];                  // 0x04
    QWORD CacheId;                              // 0x64

    virtual INT GetSize();
};

// A dynamic vertex buffer that stands for the stream it was last given.
class FVertexPool : public FVertexStream {
public:
    QWORD CacheId;                              // 0x04
    INT Size;                                   // 0x0c
    INT Revision;                               // 0x10
    INT unk_14;                                 // 0x14
    FVertexStream *Stream;                      // 0x18

    virtual INT GetStride();
    virtual INT GetComponents(FVertexComponent *Components);
    virtual void GetStreamData(void *Dest);
    virtual void GetRawStreamData(void **Dest, INT FirstVertex);
};

// The triangles of a static mesh batch in the order of their distance.
class FStaticMeshBatchSortedIndexBuffer : public FIndexBuffer {
public:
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
struct FBspNodeList {
    UModel *Model;
    INT SectionIndex;
    INT NumNodes;
    INT NumTriangles;                           // 0x0c
};

// The triangles of a list of surfaces.
class FIndexBuffer_14f4a0 : public FIndexBuffer {
public:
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
