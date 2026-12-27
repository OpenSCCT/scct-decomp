// render_streams.h -- the interfaces of the vertices and indices that a render interface can draw
//
// Every class that derives from them has its own copy of each slot in its virtual table.
// None of the method names stands in a text of the game: they are invented after what they return.
#ifndef VERSUS_RENDER_RENDER_STREAMS_H
#define VERSUS_RENDER_RENDER_STREAMS_H

#include "render_resource.h"
#include "vertex_component.h"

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
    virtual void GetContents(void *Dest) = 0;
};

#endif
