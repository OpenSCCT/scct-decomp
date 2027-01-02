// basic_shader_model3.h -- the tables of the basic material with shaders of model 3
#ifndef CAMPAIGN_D3D_BASIC_SHADER_MODEL3_H
#define CAMPAIGN_D3D_BASIC_SHADER_MODEL3_H

#include "d3d_basic_material.h"
#include "glass_surface_views.h"

// Where the shaders of model 3 have room for a light with a texture. All names are invented.
struct FD3DSpotSlot {
    INT Option;             // 0x0: the switch of both shaders
    INT SpecularOption;     // 0x4: the switch for its highlight
    INT Position;           // 0x8: a constant of the vertex shader
    INT Matrix;             // 0xc: the first of four
    INT Stage;              // 0x10: of the texture
    INT Diffuse;            // 0x14: constants of the pixel shader
    INT Specular;           // 0x18
    INT Wrap;               // 0x1c
};
// From the first slot on, or from the last one on beside lights without a texture.
extern const FD3DSpotSlot GSpotSlots[2][3];     // 0x1112f358
// The shaders for each kind of pass. The names are invented.
extern const INT GBasicPixelShaders3[13];       // 0x1112f418
extern const INT GBasicVertexShaders3[13];      // 0x1112f44c

#endif
