// glass_shader_views.h -- what the glass material is drawn with by shaders of models 2 and 3
#ifndef CAMPAIGN_D3D_GLASS_SHADER_VIEWS_H
#define CAMPAIGN_D3D_GLASS_SHADER_VIEWS_H

#include "../materials/color_conversion.h"
#include "d3d_basic_material.h"
#include "d3d_material_passes.h"
#include "shader_vectors.h"

// What the highlights and the reflection of a glass are drawn with: 0x54 bytes, the basic material in short. The names
// are invented.
struct FD3DGlassMaterial2 {
    FSCX_basic_material_state State;        // 0x0
    UBitmapMaterial *Base;                  // 0x18
    UBitmapMaterial *Normal;                // 0x1c
    UBitmapMaterial *RainNormal;            // 0x20
    UBitmapMaterial *SpecularMask;          // 0x24
    UBitmapMaterial *Environment;           // 0x28
    UBitmapMaterial *HeightMap;             // 0x2c
    UBitmapMaterial *HDRMask;               // 0x30
    BYTE SpecularSource;                    // 0x34
    FLOAT RainScale;                        // 0x38
    bool unk_3c;                            // 0x3c: there is a normal map and unk_38 of the pass
    FLOAT RainFade;                         // 0x40
    FLOAT RainFade2;                        // 0x44
    bool IsRaining;                         // 0x48
    BYTE HeightScale;                       // 0x49
    BYTE HDRMaskMapFactor;                  // 0x4a
    BYTE HDRMaskLevel;                      // 0x4b
    FLOAT BackLight;                        // 0x4c
    FLOAT BackLightScale;                   // 0x50
};

// What the passes of a glass share: 0x20 bytes. The names are invented.
struct FD3DGlassRain {
    IDirect3DTexture9 *Normal;              // 0x0
    IDirect3DTexture9 *RainNormal;          // 0x4
    IDirect3DCubeTexture9 *NormalizeCube;   // 0x8
    IDirect3DTexture9 *unk_c;               // 0xc
    FLOAT Scale;                            // 0x10: of the normal map
    FLOAT Fade;                             // 0x14
    FLOAT Fade2;                            // 0x18
    bool IsRaining;                         // 0x1c
};

void ReadState(FSCX_glass_material_state &Out, USCX_glass_material *Material);                          // 0x3ae0a0
void ReadState(FSCX_glass_material_state &Out, const FSCX_glass_material_state *State);                 // 0x3ae100
void BlendStates(FSCX_glass_material_state &Out, const FSCX_glass_material_state *First,
                 const FSCX_glass_material_state *Second, FLOAT Alpha);                                 // 0x3adde0
void DrawGlassSurface2(FD3DRenderInterface *RI, FMaterialPass *Pass, FD3DGlassMaterial2 &Material, bool WritesDepth,
                       bool HasModel2b);                                                                // 0x3ae250
void DrawGlassSurface3(FD3DRenderInterface *RI, FMaterialPass *Pass, FD3DGlassMaterial2 &Material, bool WritesDepth);  // 0x3afcf0

// Keeps the alpha of the target while something is drawn to it. The names are invented.
static __forceinline void KeepTargetAlpha(FD3DRenderInterface *RI, UD3DRenderDevice *RenDev)
{
    if (RI->UsesSecondTarget()) {
        RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 1);
        RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_ONE);
        RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_ZERO);
        RenDev->SetRenderState(D3DSI_SeparateAlphaBlendEnable, 1);
        RenDev->SetRenderState(D3DSI_SrcBlendAlpha, D3DBLEND_ZERO);
        RenDev->SetRenderState(D3DSI_DestBlendAlpha, D3DBLEND_ONE);
    } else {
        RenDev->SetRenderState(D3DSI_ColorWriteEnable, 7);
    }
}

// The state of a glass that is dry, wet or between. The name is invented.
static __forceinline void ReadBlendedState(FSCX_glass_material_state &Out, FSCX_glass_material_state &Dry,
                                           USCX_glass_material *Material, FD3DRenderInterface *RI)
{
    INT First = RI->unk_160.First;
    INT Second = RI->unk_160.Second;
    FLOAT Alpha = RI->unk_160.Alpha;
    const FSCX_glass_material_state *States[3] = { &Dry, &Material->StateWet, &Material->StateRain };
    if (First != Second && Alpha != 0.f) {
        if (First == 0 || Second == 0)
            ReadState(Dry, Material);
        BlendStates(Out, States[First], States[Second], Alpha);
    } else if (First == 0) {
        ReadState(Out, Material);
    } else {
        ReadState(Out, States[First]);
    }
}

// Moves the coordinates of a texture where the material says so. The name is invented.
static __forceinline void UpdateTextureTransform(UD3DRenderDevice *RenDev, INT Index, UTexTransform *Transform)
{
    if (Transform) {
        Transform->Update(RenDev->RenderInterface.Viewport->LevelTime);
        RenDev->SetTextureTransform(Index, Transform->m_transform);
    }
}

// Whether a number is 0 or more. The name is invented.
static __forceinline bool IsNotNegative(FLOAT Value)
{
    return Value >= 0.f;
}

#endif // CAMPAIGN_D3D_GLASS_SHADER_VIEWS_H
