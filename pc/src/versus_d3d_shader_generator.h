// versus_d3d_shader_generator.h -- writes the vertex shaders of the Direct3D device (Versus)
#ifndef VERSUS_D3D_SHADER_GENERATOR_H
#define VERSUS_D3D_SHADER_GENERATOR_H

class UD3DRenderDevice;

// Writes and assembles the vertex shader for a set of flags. The name is a placeholder.
struct UnnamedShaderGenerator {
    UD3DRenderDevice *RenDev;

    DWORD GenerateShader(DWORD Flags);                      // 0x6ae90
};

#endif
