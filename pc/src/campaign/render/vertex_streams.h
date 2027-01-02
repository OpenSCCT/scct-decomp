// vertex_streams.h -- the vertex and index buffers that the engine hands to a render device
//
// The names of the classes and functions are taken over from Versus. Versus asks a virtual function for
// the cache identifier, Campaign keeps it in the base class.
#ifndef CAMPAIGN_RENDER_VERTEX_STREAMS_H
#define CAMPAIGN_RENDER_VERTEX_STREAMS_H

#include "../core/array_archive.h"
#include "../core/mem_cache.h"
#include "../math/core_math.h"

class UStaticMesh;

// How buffers are loaded. The names are invented.
extern UBOOL GSaveCacheIds;         // 0x112327e8: a package holds the cache identifiers too
extern UBOOL GDeviceCanLoad;        // 0x11232820
extern UBOOL GLoadToDevice;         // 0x11232824: the contents of a buffer need not stay in memory

// The lowest byte of a cache identifier says what it stands for. The names are invented.
enum ECacheIDBase {
    CID_DynamicTexture = 0x34,
    CID_BspVertexStream = 0x36,
    CID_StaticMeshStream = 0x37,
    CID_ParticleIndexBuffer = 0x38,
    CID_RawIndexBuffer = 0x39
};

// The numbers that the next cache identifier takes. The program has one counter for the buffers of static meshes
// (0xc1a20, 0xc2010, 0x1a6d50, 0x1a79d0) and one for all other vertex streams. The names are invented.
extern DWORD GNextCacheId;              // 0x111f6818
extern DWORD GNextStaticMeshCacheId;    // 0x111f8a74

inline QWORD MakeCacheID(DWORD &Counter, ECacheIDBase Base)
{
    return (QWORD)Counter++ * 256 + Base;
}

// The engine packs its structures to four bytes.
#pragma pack(push, 4)

// Something that a render device keeps a copy of: 0x14 bytes.
class FRenderResource {
public:
    QWORD CacheId;          // 0x04
    INT   unk_c;            // 0 at first
    INT   unk_10;           // -1 at first

    FRenderResource() : unk_c(0), unk_10(-1) {}

    virtual INT  GetRevision() = 0;                                     // 0
    virtual INT  VirtualSlot1() { return 0; }                           // 1: 0x74fe0
    virtual void VirtualSlot2(INT, INT) {}                              // 2: 0x74ff0
};

class FVertexStream : public FRenderResource {
public:
    virtual INT  GetStride() = 0;                                       // 3
    virtual INT  GetSize() = 0;                                         // 4
    virtual void GetStreamData(void *Dest, INT First, INT Count) = 0;   // 5
    virtual void GetRawStreamData(void **Dest, INT FirstVertex) = 0;    // 6
};

class FIndexBuffer : public FRenderResource {
public:
    virtual INT  GetSize() = 0;                                         // 3
    virtual void GetContents(void *Dest) = 0;                           // 4
};

// A corner of a surface of the level: 0x1c bytes (0x7ed20).
struct FBspVertex {
    FVector Position;
    FLOAT   U, V;           // of the material; unproved
    FLOAT   U2, V2;         // of the light map; unproved
};

FArchive &operator<<(FArchive &Ar, FBspVertex &Vertex);                 // 0x7ed20

// The corners of the surfaces of a level that share a material: 0x24 bytes (table 0x110c173c).
class FBspVertexStream : public FVertexStream {
public:
    TArray<FBspVertex> Vertices;    // 0x14
    INT                Revision;    // 0x20

    friend FArchive &operator<<(FArchive &Ar, FBspVertexStream &Stream)
    {
        return Ar << Stream.Vertices << Stream.Revision;
    }

    FBspVertexStream();                                                 // 0x838e0
    virtual INT  GetRevision();                                         // 0x83930
    virtual INT  GetStride();                                           // 0x83940
    virtual INT  GetSize();                                             // 0x83950
    virtual void GetStreamData(void *Dest, INT First, INT Count);       // 0x83960
    virtual void GetRawStreamData(void **Dest, INT FirstVertex);        // 0x83990
};

// Indices of 16 bits: 0x2c bytes (table 0x110d99f0).
class FRawIndexBuffer : public FIndexBuffer {
public:
    TArray<_WORD> Indices;          // 0x14
    INT           Revision;         // 0x20
    INT           unk_24;
    INT           unk_28;           // the size in bytes when Indices is empty

    FRawIndexBuffer();                                                  // 0x1a6d50
    virtual INT  GetRevision();                                         // 0x1a5040
    virtual INT  VirtualSlot1();                                        // 0x1a6da0
    virtual void VirtualSlot2(INT, INT);                                // 0x1a6db0
    virtual INT  GetSize();                                             // 0x1a5af0
    virtual void GetContents(void *Dest);                               // 0x1a5b00
    virtual INT  Stripify();                                            // 0x1a5f20
    virtual void Stripify(UStaticMesh *Mesh);                           // 0x1a71a0
};

#pragma pack(pop)

FArchive &operator<<(FArchive &Ar, FRawIndexBuffer &Buffer);            // 0x1a73c0

#endif // CAMPAIGN_RENDER_VERTEX_STREAMS_H
