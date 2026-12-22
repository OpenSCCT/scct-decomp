// versus_d3d_material_stages.h -- the render device and the current render state as the material
// setups of the Direct3D render interface see them. The offsets come from the binary.

#ifndef VERSUS_D3D_MATERIAL_STAGES_H
#define VERSUS_D3D_MATERIAL_STAGES_H

#include "versus_d3d_material_types.h"

class FD3DTexture {
public:
    BYTE unk_0[0x30];
    void *CubeTexture;                  // 0x30
};

struct IDirect3DDevice8;

class UD3DRenderDevice {
public:
    void SetBorderColor(DWORD Stage, DWORD Color);

    BYTE unk_0[0x4c];
    UBOOL DetailTextures;               // 0x4c
    BYTE unk_50[0x4100 - 0x50];
    UBOOL unk_4100;                     // 0x4100
    BYTE unk_4104[0x412c - 0x4104];
    FLOAT DetailTexMipBias;             // 0x412c
    BYTE unk_4130[0x41d0 - 0x4130];
    DWORD MaxTextureBlendStages;        // 0x41d0
    DWORD MaxSimultaneousTextures;      // 0x41d4
    BYTE unk_41d8[0x4658 - 0x41d8];
    DWORD DefaultTexAddress;            // 0x4658
    BYTE unk_465c[0x46a4 - 0x465c];
    IDirect3DDevice8 *Direct3DDevice8;  // 0x46a4
    BYTE unk_46a8[0x30d20 - 0x46a8];
    DWORD BorderColors[8];              // 0x30d20
    BYTE unk_30d40[0x30fa4 - 0x30d40];
    DWORD LitSpecularLightmapShader;    // 0x30fa4
    DWORD LitSpecularBlendShader;       // 0x30fa8
    DWORD LitSpecularAmbientShader;     // 0x30fac
    DWORD LitSpecularDynamicShader;     // 0x30fb0
};

// The part of the current render state that the material code reads.
struct FRenderState {
    BYTE unk_0[0x78];
    FMatrix WorldToCamera;              // 0x78
    BYTE unk_b8[0x18c - 0xb8];
    UBOOL DetailTextureEnabled;         // 0x18c
    UBOOL UseDynamicLighting;           // 0x190
    UBOOL UseStaticLighting;            // 0x194
    UBOOL LightingModulate2X;           // 0x198
    BYTE unk_19c[4];
    FD3DTexture *Lightmap;              // 0x1a0
    BYTE unk_1a4[0x534 - 0x1a4];
    FD3DMaterialState *Passes[8];              // 0x534
    INT NumPasses;                      // 0x554
};

template<class T> T *CheckMaterial(FD3DRenderInterface *RI, UMaterial *Material,
    FModifierInfo *ModifierInfo, UBOOL UseFallback);

template<class T> inline T Min(const T A, const T B)
{
    return A <= B ? A : B;
}

template<class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}

#endif
