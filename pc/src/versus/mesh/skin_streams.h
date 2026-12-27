// skin_streams.h -- the vertex streams and drawn sections of the animated meshes
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// GetCacheId, GetRevision, GetStride, HintDynamic, GetComponents, GetRawStreamData,
// GetNumVertices, LimitVertices.
#ifndef VERSUS_MESH_SKIN_STREAMS_H
#define VERSUS_MESH_SKIN_STREAMS_H

#include "../core/containers.h"
#include "../core/stream_vertex.h"
#include "../render/raw_streams.h"

class USkeletalMeshInstance;

#pragma pack(push, 4)

// The vertices of a vertex mesh: 0x2c bytes
class FMeshVertexStream : public FVertexStream {
public:
    INT                   unk_4;
    TArray<FStreamVertex> Vertices;         // +0x08
    unsigned __int64      CacheId;          // +0x14
    INT                   Revision;         // +0x1c
    UBOOL                 bLimited;         // +0x20
    INT                   unk_24;
    INT                   VertexLimit;      // +0x28

    FMeshVertexStream();                    // 0x86620
    virtual unsigned __int64 GetCacheId();
    virtual INT GetRevision();
    virtual INT GetStride();
    virtual INT GetSize();
    virtual INT HintDynamic();
    virtual INT UseNPatches();
    virtual INT GetComponents(FVertexComponent *Components);
    virtual void GetStreamData(void *Dest);
    virtual void GetRawStreamData(void **Dest, INT FirstVertex);
    virtual INT GetNumVertices();                                           // slot 9
    virtual INT LimitVertices(INT Limit);   // a negative limit lifts it
};

// The vertices of a skinned mesh: 0x2c bytes. With bSkinOnDemand set the instance skins straight
// into the vertex buffer.
class FSkinVertexStream : public FVertexStream {
public:
    INT                    unk_4;
    USkeletalMeshInstance *Instance;        // +0x08
    unsigned __int64       CacheId;         // +0x0c
    INT                    Revision;        // +0x14
    INT                    unk_18;
    UBOOL                  bSkinOnDemand;   // +0x1c
    TArray<FStreamVertex>  Vertices;        // +0x20

    FSkinVertexStream();                    // 0xa5140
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

#pragma pack(pop)

// The triangles of one material with their own streams: 0x5c bytes
struct FSmoothSection {
    _WORD             MaterialIndex;        // +0x00
    _WORD             FirstIndex;           // +0x02
    _WORD             MinIndex;             // +0x04
    _WORD             MaxIndex;             // +0x06
    _WORD             unk_8;
    _WORD             unk_a;
    _WORD             unk_c;
    _WORD             FirstFace;            // +0x0e
    _WORD             NumFaces;             // +0x10
    FMeshVertexStream VertexStream;         // +0x14
    FRawIndexBuffer   IndexBuffer;          // +0x40

    FSmoothSection();                       // 0x86600
    ~FSmoothSection();                      // 0x861a0
};

// The sections of one level of detail: 0x2c bytes. The name is invented.
struct FSmoothSectionList {
    INT                    unk_0;
    FRawIndexBuffer        IndexBuffer;     // +0x04
    TArray<FSmoothSection> Sections;        // +0x20

    FSmoothSectionList();                   // 0xa4230
};

#endif // VERSUS_MESH_SKIN_STREAMS_H
