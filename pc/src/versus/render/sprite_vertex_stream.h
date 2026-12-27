// sprite_vertex_stream.h -- the vertices of sprites
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// GetCacheId, GetRevision, GetStride, HintDynamic, GetComponents, GetRawStreamData.
#ifndef VERSUS_RENDER_SPRITE_VERTEX_STREAM_H
#define VERSUS_RENDER_SPRITE_VERTEX_STREAM_H

#include "../core/containers.h"
#include "../math/core_math.h"
#include "render_streams.h"

// The vertex of the particle emitters is defined with them.
struct FSpriteParticleVertex;

// 0x18 bytes
struct FSpriteVertex {
    FVector Position;                       // +0x00
    FColor Color;                           // +0x0c
    FLOAT U;                                // +0x10
    FLOAT V;                                // +0x14

    FSpriteVertex() {}
    void Set(const FVector &InPosition, const FColor &InColor, const FLOAT InU, const FLOAT InV)
    {
        Position = InPosition;
        U = InU;
        V = InV;
        Color = InColor;
    }
};

#pragma pack(push, 4)

// 0x18 bytes
class FSpriteVertexStream : public FVertexStream {
public:
    TArray<FSpriteParticleVertex> Vertices; // +0x04
    QWORD CacheId;                          // +0x10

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

// The four corners of one sprite: 0x6c bytes, virtual table 0x303560. The name is invented.
class FCoronaVertexStream : public FVertexStream {
public:
    FSpriteVertex Vertices[4];              // +0x04
    QWORD CacheId;                          // +0x64

    FCoronaVertexStream();
    virtual QWORD GetCacheId();
    virtual INT GetRevision() { return 1; }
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
