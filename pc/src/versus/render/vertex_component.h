// vertex_component.h -- one component of the vertices in a stream (Versus)
#ifndef VERSUS_RENDER_VERTEX_COMPONENT_H
#define VERSUS_RENDER_VERTEX_COMPONENT_H

#include "../build.h"
#include "../../unreal_types.h"

struct FVertexComponent {
    DWORD Type;
    DWORD Function;

    FVertexComponent() {}
};

#endif
