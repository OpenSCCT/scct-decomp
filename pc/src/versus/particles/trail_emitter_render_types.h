// trail_emitter_render_types.h -- what a trail emitter needs to draw itself
// The names of the two classes are invented: their vtables are at 0x10c0492c and 0x10c04950.
#ifndef VERSUS_PARTICLES_TRAIL_EMITTER_RENDER_TYPES_H
#define VERSUS_PARTICLES_TRAIL_EMITTER_RENDER_TYPES_H

#include "beam_emitter_render_types.h"
#include "trail_emitter_types.h"

#pragma pack(push, 4)

// A vertex stream that owns its vertices (vtable 0x10c04908).
class FTrailVertexStreamBase : public FVertexStream {
public:
    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual INT GetStride();
    virtual INT GetSize();
    virtual INT HintDynamic();
    virtual INT UseNPatches();
    virtual INT GetComponents(FVertexComponent *Components);
    virtual void GetStreamData(void *Dest);
    virtual void GetRawStreamData(void **Dest, INT FirstVertex);
    FTrailVertexStreamBase();                               // 0xc5270

    TArray<FBeamVertex> Vertices;
    unsigned __int64 CacheId;
};

// The vertices of one emitter, filled in when the device asks for them.
class FTrailVertexStream : public FTrailVertexStreamBase {
public:
    FTrailVertexStream(UTrailEmitter *InEmitter, INT InNumVertices, FLevelSceneNode *InSceneNode)
        : Emitter(InEmitter), NumVertices(InNumVertices), SceneNode(InSceneNode) {}
    virtual QWORD GetCacheId();

    UTrailEmitter *Emitter;
    INT NumVertices;
    FLevelSceneNode *SceneNode;
};

// The indices of one emitter, filled in when the device asks for them.
class FTrailIndexBuffer : public FIndexBuffer {
public:
    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual INT GetSize();
    virtual void GetContents(void *Dest);
    FTrailIndexBuffer(UTrailEmitter *InEmitter, INT InNumIndices);      // 0xc4de0

    UTrailEmitter *Emitter;
    INT NumIndices;
    unsigned __int64 CacheId;
};

#pragma pack(pop)

#endif
