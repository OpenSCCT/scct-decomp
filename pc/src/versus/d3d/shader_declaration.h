#ifndef VERSUS_D3D_SHADER_DECLARATION_H
#define VERSUS_D3D_SHADER_DECLARATION_H

#include "../build.h"
#include "../../unreal_types.h"

class FVertexStream;

#include "../render/vertex_component.h"
struct FStreamDeclaration {
    FVertexComponent Components[8];
    INT NumComponents;

    FStreamDeclaration() : NumComponents(0) {}
    FStreamDeclaration(FVertexStream *Stream);
};

struct FShaderDeclaration {
    FStreamDeclaration Streams[16];
    INT NumStreams;

    FShaderDeclaration();
    ~FShaderDeclaration() {}
    UBOOL operator==(const FShaderDeclaration &Other) const;
};

// Stays a call where it is used.
inline __declspec(noinline) FShaderDeclaration::FShaderDeclaration() : NumStreams(0) {}

#endif
