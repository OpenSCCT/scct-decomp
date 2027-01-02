// particle_buffers.h -- the vertices and indices that the emitters hand to a render device
//
// The classes are known from their tables and constructors. Their names are invented after the Versus sources.
#ifndef CAMPAIGN_PARTICLES_PARTICLE_BUFFERS_H
#define CAMPAIGN_PARTICLES_PARTICLE_BUFFERS_H

#include "../core/app_memory.h"
#include "../render/render_interface.h"
#include "../render/vertex_streams.h"
#include "particle_emitter.h"

// The engine packs its structures to four bytes.
#pragma pack(push, 4)

// A corner of what an emitter draws: 0x14 bytes.
struct FParticleVertex {
    FVector Position;
    FColor  Color;
    short   U, V;

    // Only a normal map needs the three axes.
    void SetBasis(const FVector &InNormal, const FVector &InTangentX, const FVector &InTangentY) {}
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

// The three axes of a unit vector, one byte each.
inline DWORD PackNormal(const FVector &Normal)
{
    return ((INT)(Normal.X * 127.5f + 128.f) << 8 | (INT)(Normal.Y * 127.5f + 128.f)) << 8 |
           (INT)(Normal.Z * 127.5f + 128.f);
}

// A corner of a particle that a normal map lights: 0x20 bytes.
struct FLitParticleVertex {
    FVector Position;
    FColor  Color;
    short   U, V;
    DWORD   TangentX;                       // 0x14: a byte for each axis
    DWORD   TangentY;                       // 0x18
    DWORD   Normal;                         // 0x1c

    void SetBasis(const FVector &InNormal, const FVector &InTangentX, const FVector &InTangentY)     // 0x127e60
    {
        Normal = PackNormal(InNormal);
        TangentX = PackNormal(InTangentX);
        TangentY = PackNormal(InTangentY);
    }
};

// The corners of lit particles as the device reads them (table 0x110d3520).
class FLitParticleVertexStream : public FVertexStream {
public:
    TArray<FLitParticleVertex> Vertices;    // 0x14

    FLitParticleVertexStream() { CacheId = MakeCacheID(GNextCacheId, CID_BspVertexStream); }    // 0x125790
    virtual INT  GetRevision() { return 1; }                                                    // 0x1257e0
    virtual INT  GetStride() { return sizeof(FLitParticleVertex); }                             // 0x1257f0
    virtual INT  GetSize() { return Vertices.Num() * sizeof(FLitParticleVertex); }              // 0x125800
    virtual void GetStreamData(void *Dest, INT First, INT Count)                                // 0x125810
    {
        appMemcpy(Dest, &Vertices(First), Count * sizeof(FLitParticleVertex));
    }
    virtual void GetRawStreamData(void **Dest, INT FirstVertex) { *Dest = &Vertices(FirstVertex); }     // 0x125840
};

// The beams of an emitter, worked out when the device asks for them (table 0x110d3290).
class FBeamVertexStream : public FParticleVertexStream {
public:
    UBeamEmitter    *Emitter;               // 0x20
    FLevelSceneNode *SceneNode;             // 0x24
    INT NumParticles;                       // 0x28

    FBeamVertexStream(UBeamEmitter *InEmitter, INT InNumParticles, FLevelSceneNode *InSceneNode)     // 0x122000
        : Emitter(InEmitter), SceneNode(InSceneNode), NumParticles(InNumParticles) {}
    virtual INT  GetSize();                                                                     // 0x122060
    virtual void GetStreamData(void *Dest, INT First, INT Count);                               // 0x122080
};

// The triangles of the beams (table 0x110d3260).
class FBeamIndexBuffer : public FIndexBuffer {
public:
    UBeamEmitter *Emitter;                  // 0x14
    INT NumParticles;                       // 0x18

    FBeamIndexBuffer(UBeamEmitter *InEmitter, INT InNumParticles)                               // 0x11fbf0
        : Emitter(InEmitter), NumParticles(InNumParticles)
    {
        CacheId = MakeCacheID(GNextCacheId, CID_ParticleIndexBuffer);
    }
    virtual INT  GetRevision() { return 1; }                                                    // 0x11fc40
    virtual INT  GetSize();                                                                     // 0x11fc50
    virtual void GetContents(void *Dest);                                                       // 0x11fc60
};

// Two triangles for each of a row of quads (table 0x110d350c).
class FQuadIndexBuffer : public FIndexBuffer {
public:
    INT NumQuads;                           // 0x14

    FQuadIndexBuffer(INT InNumQuads) : NumQuads(InNumQuads)                                     // 0x125430
    {
        CacheId = MakeCacheID(GNextCacheId, CID_ParticleIndexBuffer);
    }
    virtual INT  GetRevision() { return 1; }
    virtual INT  GetSize() { return NumQuads * 6 * sizeof(_WORD); }                             // 0x125490
    virtual void GetContents(void *Dest)                                                        // 0x1254a0
    {
        _WORD *&Index = (_WORD *&)Dest;
        for (INT i = 0; i < NumQuads; i++) {
            *Index++ = i * 4;
            *Index++ = i * 4 + 1;
            *Index++ = i * 4 + 2;
            *Index++ = i * 4 + 2;
            *Index++ = i * 4 + 1;
            *Index++ = i * 4 + 3;
        }
    }
};

// The corners of the sprites of an emitter, worked out when the device asks for them (tables 0x110d353c and 0x110d355c).
template<class VertexType, class StreamType> class TSpriteVertexStream : public StreamType {
public:
    USpriteEmitter  *Emitter;               // 0x20
    INT NumParticles;                       // 0x24
    FLevelSceneNode *SceneNode;             // 0x28
    const FTexFlipParams *FlipParams;       // 0x2c: how the texture is divided into frames, or 0

    TSpriteVertexStream(USpriteEmitter *InEmitter, INT InNumParticles, FLevelSceneNode *InSceneNode,
                        const FTexFlipParams *InFlipParams)                                     // 0x125860, 0x126b30
        : Emitter(InEmitter), NumParticles(InNumParticles), SceneNode(InSceneNode), FlipParams(InFlipParams) {}
    virtual INT  GetSize() { return NumParticles * 4 * sizeof(VertexType); }
    virtual void GetStreamData(void *Dest, INT First, INT Count)                                // 0x1258e0, 0x126bb0
    {
        Emitter->FillVertexBuffer((VertexType *)Dest, SceneNode, FlipParams);
    }
};

// Draws sprites (table 0x110d3500).
struct FSpritePass : public FMaterialPass {
    INT FirstIndex;                         // 0x1c
    INT NumParticles;                       // 0x20

    FSpritePass(const void *InConstants, bool IsLit, INT InNumParticles)                        // 0x1252a0
        : FMaterialPass(IsLit ? 7 : 8, InConstants, true, false), NumParticles(InNumParticles) {}
    virtual void Draw(FRenderInterface *RI)                                                     // 0x1252e0
    {
        RI->DrawIndexedPrimitive(0, FirstIndex, NumParticles * 2, 0, NumParticles * 4 - 1);
    }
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
