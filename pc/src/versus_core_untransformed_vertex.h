// versus_core_untransformed_vertex.h -- a vertex of Engine.VertexBuffer (Versus)
#ifndef VERSUS_CORE_UNTRANSFORMED_VERTEX_H
#define VERSUS_CORE_UNTRANSFORMED_VERTEX_H

#include "versus_core_math.h"

struct FUntransformedVertex {
    FVector Position;
    FVector Normal;
    DWORD Color;
    FLOAT U, V;
    FLOAT U2, V2;
};

#endif
