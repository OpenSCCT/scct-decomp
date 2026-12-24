// particle_buffers.h -- the vertices and indices that the emitters hand to a render device
//
// The classes are known from their tables and constructors. Their names are invented after the Versus sources.
#ifndef CAMPAIGN_PARTICLES_PARTICLE_BUFFERS_H
#define CAMPAIGN_PARTICLES_PARTICLE_BUFFERS_H

#include "../core/app_memory.h"
#include "../render/render_interface.h"
#include "../render/vertex_streams.h"

class UBeamEmitter;
class USparkEmitter;
class USpriteEmitter;
class FLevelSceneNode;

// The engine packs its structures to four bytes.
#pragma pack(push, 4)

// A corner of what an emitter draws: 0x14 bytes.
struct FParticleVertex {
    FVector Position;
    FColor  Color;
    short   U, V;
};

// The corners that an emitter draws: 0x20 bytes (table 0x110d3274).
class FParticleVertexStream : public FVertexStream {
public:
    TArray<FParticleVertex> Vertices;       // 0x14

    FParticleVertexStream() { CacheId = MakeCacheID(GNextCacheId, CID_BspVertexStream); }       // 0x121e20
    virtual INT  GetRevision() { return 1; }                                                    // 0x121e70
    virtual INT  GetStride() { return sizeof(FParticleVertex); }                                // 0x121e80
    virtual INT  GetSize() { return Vertices.Num() * sizeof(FParticleVertex); }                 // 0x121e90
    virtual void GetStreamData(void *Dest, INT First, INT Count)                                // 0x121ea0
    {
        appMemcpy(Dest, &Vertices(First), Count * sizeof(FParticleVertex));
    }
    virtual void GetRawStreamData(void **Dest, INT FirstVertex) { *Dest = &Vertices(FirstVertex); }     // 0x121ee0
};

// The sparks of an emitter, worked out when the device asks for them (table 0x110d3428).
class FSparkVertexStream : public FParticleVertexStream {
public:
    USparkEmitter *Emitter;                 // 0x20
    INT NumParticles;                       // 0x24

    FSparkVertexStream(USparkEmitter *InEmitter, INT InNumParticles)                            // 0x124690
        : Emitter(InEmitter), NumParticles(InNumParticles) {}
    virtual INT  GetSize();                                                                     // 0x1246f0
    virtual void GetStreamData(void *Dest, INT First, INT Count);                               // 0x124710
};

#pragma pack(pop)

#endif // CAMPAIGN_PARTICLES_PARTICLE_BUFFERS_H
