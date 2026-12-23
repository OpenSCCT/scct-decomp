// versus_core_clip_vertex.h -- a vertex that the projector clips (Versus)
#ifndef VERSUS_CORE_CLIP_VERTEX_H
#define VERSUS_CORE_CLIP_VERTEX_H

#include "versus_core_math.h"

// A vertex of the mesh in world space and in the projector's texture space. Name invented.
struct FClipVertex {
    FVector Position;
    FVector Screen;
    FLOAT Alpha;
    BYTE Outcode;
};

#endif
