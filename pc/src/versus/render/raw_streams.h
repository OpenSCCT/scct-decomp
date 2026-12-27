// raw_streams.h -- the index buffers and vertex streams that meshes and models store
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// GetCacheId, GetRevision, GetStride, HintDynamic, GetComponents, GetRawStreamData, SetStream.
#ifndef VERSUS_RENDER_RAW_STREAMS_H
#define VERSUS_RENDER_RAW_STREAMS_H

#include "../core/containers.h"
#include "render_streams.h"

struct FColor;

#pragma pack(push, 4)

// 0x1c bytes, six slots, virtual table 0x3037f4
class FRawIndexBuffer : public FIndexBuffer {
public:
    TArray<_WORD> Indices;                  // +0x04
    QWORD CacheId;                          // +0x10
    INT Revision;                           // +0x18

    FRawIndexBuffer();
    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual INT GetSize();
    virtual void GetContents(void *Dest);

    virtual INT Stripify();
    virtual void CacheOptimize();
};

// 0x1c bytes
class FRawColorStream : public FVertexStream {
public:
    TArray<FColor> Colors;                  // +0x04
    QWORD CacheId;                          // +0x10
    INT Revision;                           // +0x18

    FRawColorStream();
    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual INT GetStride();
    virtual INT GetSize();
    virtual INT HintDynamic();
    virtual INT UseNPatches();
    virtual INT GetComponents(FVertexComponent *Components);
    virtual void GetStreamData(void *Dest);
    virtual void GetRawStreamData(void **Dest, INT FirstVertex);
};

// A stream of fixed size that the skeletal meshes fill anew for each instance: 0x24 bytes. The
// name is invented.
class FVertexPool : public FVertexStream {
public:
    QWORD CacheId;                          // +0x04
    INT Size;                               // +0x0c
    INT Revision;                           // +0x10
    INT LastRevision;                       // +0x14, what GetRevision returned last
    FVertexStream *Stream;                  // +0x18
    FVertexPool *NextPool;                  // +0x1c
    INT UnusedFrames;                       // +0x20

    FVertexPool(INT InSize, FVertexPool *InNextPool);
    ~FVertexPool()
    {
        if (NextPool)
            delete NextPool;
    }
    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual INT GetStride();
    virtual INT GetSize();
    virtual INT HintDynamic();
    virtual INT UseNPatches();
    virtual INT GetComponents(FVertexComponent *Components);
    virtual void GetStreamData(void *Dest);
    virtual void GetRawStreamData(void **Dest, INT FirstVertex);

    void SetStream(FVertexStream *InStream)
    {
        if (Stream != InStream) {
            Stream = InStream;
            if (InStream)
                Revision = ++LastRevision;
        }
        UnusedFrames = 500;
    }
};

#pragma pack(pop)

#endif
