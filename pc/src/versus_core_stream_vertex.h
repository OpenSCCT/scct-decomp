// versus_core_stream_vertex.h -- one vertex of a vertex stream (Versus)
#ifndef VERSUS_CORE_STREAM_VERTEX_H
#define VERSUS_CORE_STREAM_VERTEX_H

#include "versus_core_math.h"

struct FStreamVertex {
    FStreamVertex() {}

    FVector Position;
    FVector Normal;
    FLOAT U;
    FLOAT V;
};

#endif
