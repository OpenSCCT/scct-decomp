// surface_constants.h -- FSurfaceConstants, what the renderer tells a surface material beside the material itself
#ifndef CAMPAIGN_RENDER_SURFACE_CONSTANTS_H
#define CAMPAIGN_RENDER_SURFACE_CONSTANTS_H

#include "../lib/d3dx/math_functions.h"
#include "dynamic_light.h"

class FBaseTexture;
class UCubemap;

// The constants of a FMaterialPass for the materials of the level, the characters and the meshes. All names are
// invented.
struct FSurfaceConstants {
    BYTE unk_0[0x4];
    FDynamicLightLink *SpotLights;  // 0x4: the lights with a texture
    FDynamicLightLink *unk_8;       // 0x8
    FDynamicLightLink *Lights;      // 0xc
    FDynamicLightLink *unk_10;      // 0x10
    FBaseTexture *unk_14;           // 0x14: takes the place of a black texture
    UCubemap *Environment;          // 0x18: takes the place of the material's
    FLOAT EnvironmentScale;         // 0x1c
    FLOAT HDRScale;                 // 0x20
    D3DXVECTOR4 Ambient;            // 0x24
    bool unk_34;                    // 0x34
    bool unk_35;                    // 0x35
    bool unk_36;                    // 0x36
    bool HasEnvironment;            // 0x37
    bool unk_38;                    // 0x38
    bool unk_39;                    // 0x39
    BYTE unk_3a[0x1];
    bool unk_3b;                    // 0x3b
    FLOAT EnvironmentFade;          // 0x3c
    FLOAT EnvironmentKeep;          // 0x40
    INT CombinedPasses;             // 0x44: 1 for the light without direction and 1 for each light
    UINT LightCount;                // 0x48
};

#endif // CAMPAIGN_RENDER_SURFACE_CONSTANTS_H
