// glass_surface_views.h -- what draws the lights and the reflection on glass, shader models 2 and 3
#ifndef CAMPAIGN_D3D_GLASS_SURFACE_VIEWS_H
#define CAMPAIGN_D3D_GLASS_SURFACE_VIEWS_H

#include "../core/app_memory.h"
#include "glass_shader_views.h"

// VIEW: part of UD3DRenderDevice, to be joined with d3d/d3d_render_device.h
class UD3DShaderRecorder : public UD3DRenderDevice {
public:
    // 0x38c0b0
    void RecordShader(const UBOOL *ConstantOptions, const UBOOL *Options, UINT Family);
};

// The pass with the reflection of the surroundings, for both shader models. The names are invented.
void DrawEnvironment2(FD3DRenderInterface *RI, FMaterialPass *Pass,
                      FD3DEnvironmentPass1 &Options);   // 0x3bf4b0
void DrawEnvironment3(FD3DRenderInterface *RI, FMaterialPass *Pass,
                      FD3DEnvironmentPass1 &Options);   // 0x3bf4d0

// Where a light with a texture finds its registers and its switches. The names are invented.
struct FD3DSpotRegisters {
    INT Switch;                             // 0x0: turns the light on
    INT SpecularSwitch;                     // 0x4: turns its highlight on
    INT Position;                           // 0x8: constants of the vertex shader
    INT Matrix;                             // 0xc
    INT Stage;                              // 0x10: of its texture
    INT Diffuse;                            // 0x14: constants of the pixel shader
    INT Specular;                           // 0x18
};

// How strong a light is for these shaders. The name is invented.
static __forceinline FLOAT GetIntensity(BYTE Value)
{
    return Value * (2.f / 255.f);
}

#endif
