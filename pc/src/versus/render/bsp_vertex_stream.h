// bsp_vertex_stream.h -- the vertices of a section of a model
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// GetCacheId, GetRevision, GetStride, HintDynamic, GetComponents, GetRawStreamData.
#ifndef VERSUS_RENDER_BSP_VERTEX_STREAM_H
#define VERSUS_RENDER_BSP_VERTEX_STREAM_H

#include "../core/containers.h"
#include "../math/core_math.h"
#include "render_streams.h"

// 0x28 bytes
struct FBspVertex {
    FVector Position;                       // +0x00
    FVector Normal;                         // +0x0c
    FLOAT U;                                // +0x18
    FLOAT V;                                // +0x1c
    FLOAT U2;                               // +0x20
    FLOAT V2;                               // +0x24
};

#pragma pack(push, 4)

// 0x1c bytes, virtual table 0x303b58
class FBspVertexStream : public FVertexStream {
public:
    TArray<FBspVertex> Vertices;            // +0x04
    QWORD CacheId;                          // +0x10
    INT Revision;                           // +0x18

    FBspVertexStream();
    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual INT GetStride();
    virtual INT GetSize();
    virtual INT HintDynamic() { return 0; }
    virtual INT UseNPatches() { return 0; }
    virtual INT GetComponents(FVertexComponent *Components);
    virtual void GetStreamData(void *Dest);
    virtual void GetRawStreamData(void **Dest, INT FirstVertex);
};

#pragma pack(pop)

#endif
