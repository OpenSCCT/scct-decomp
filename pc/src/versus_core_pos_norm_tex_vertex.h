// versus_core_pos_norm_tex_vertex.h -- the element of Engine.VertexStreamPosNormTex (Versus)
#ifndef VERSUS_CORE_POS_NORM_TEX_VERTEX_H
#define VERSUS_CORE_POS_NORM_TEX_VERTEX_H

// The includer brings FVector.

#include "unreal_types.h"

// The element of Engine.VertexStreamPosNormTex.
struct FPosNormTexVertex {
    FVector Position;
    FVector Normal;
    FLOAT unk_18;
    FLOAT unk_1c;
    FLOAT unk_20;
    FLOAT unk_24;
};

#endif
