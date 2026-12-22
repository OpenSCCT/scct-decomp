// versus_trail_emitter_render_types.h -- what a trail emitter needs to draw itself
//
// The names of the two classes are invented: their vtables are at 0x10c0492c and 0x10c04950.
#ifndef VERSUS_TRAIL_EMITTER_RENDER_TYPES_H
#define VERSUS_TRAIL_EMITTER_RENDER_TYPES_H

#include "versus_beam_emitter_render_types.h"
#include "versus_trail_emitter_types.h"

#pragma pack(push, 4)

// A vertex stream that owns its vertices (vtable 0x10c04908).
class FTrailVertexStreamBase : public FVertexStream {
public:
    FTrailVertexStreamBase();                               // RVA 0xc5270
    virtual void VirtualSlot0();

    TArray<FBeamVertex> Vertices;
    unsigned __int64 CacheId;
};

// The vertices of one emitter, filled in when the device asks for them.
class FTrailVertexStream : public FTrailVertexStreamBase {
public:
    FTrailVertexStream(UTrailEmitter *InEmitter, INT InNumVertices, FLevelSceneNode *InSceneNode)
        : Emitter(InEmitter), NumVertices(InNumVertices), SceneNode(InSceneNode) {}
    virtual void VirtualSlot0();

    UTrailEmitter *Emitter;
    INT NumVertices;
    FLevelSceneNode *SceneNode;
};

// The indices of one emitter, filled in when the device asks for them.
class FTrailIndexBuffer : public FIndexBuffer {
public:
    FTrailIndexBuffer(UTrailEmitter *InEmitter, INT InNumIndices);      // RVA 0xc4de0
    virtual void VirtualSlot0();

    UTrailEmitter *Emitter;
    INT NumIndices;
    unsigned __int64 CacheId;
};

#pragma pack(pop)

#endif
