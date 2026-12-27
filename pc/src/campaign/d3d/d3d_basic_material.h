// d3d_basic_material.h -- how the Direct3D interface draws the basic material
#ifndef CAMPAIGN_D3D_D3D_BASIC_MATERIAL_H
#define CAMPAIGN_D3D_D3D_BASIC_MATERIAL_H

#include "../lib/d3dx/math_functions.h"
#include "../render/dynamic_light.h"
#include "../render/surface_constants.h"
#include "d3d_material_passes.h"

// A basic material as one draw call needs it: 0x64 bytes. The names that no material gives are invented.
struct FD3DBasicMaterial {
    FSCX_basic_material_state State;        // 0x0: dry, wet or between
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
    FLOAT HeightScale;                      // 0x4c
    BYTE HDRMaskMapFactor;                  // 0x50
    BYTE HDRMaskLevel;                      // 0x51
    FLOAT HDRScale;                         // 0x54
    BYTE WrapBrightness;                    // 0x58
    BYTE WrapHue;                           // 0x59
    BYTE WrapSaturation;                    // 0x5a
    BYTE WrapLevel;                         // 0x5b
    FLOAT BackLight;                        // 0x5c: how much light comes through from behind, below 0
    FLOAT BackLightScale;                   // 0x60
};

void ReadState(FSCX_basic_material_state &Out, USCX_basic_material *Material);                          // 0x3a47d0
void ReadState(FSCX_basic_material_state &Out, const FSCX_basic_material_state *State);                 // 0x3a4850
void BlendStates(FSCX_basic_material_state &Out, const FSCX_basic_material_state *First,
                 const FSCX_basic_material_state *Second, FLOAT Alpha);                         // 0x3a4340
void ReadBasicMaterial(FD3DBasicMaterial &Out, USCX_basic_material *Material, FD3DRenderInterface *RI,
                       FMaterialPass *Pass);                                                    // 0x3ad830
void DrawBasicMaterial1(FD3DRenderInterface *RI, FMaterialPass *Pass, FD3DBasicMaterial &Material);             // 0x3a8870
void DrawBasicMaterial2(FD3DRenderInterface *RI, FMaterialPass *Pass, FD3DBasicMaterial &Material, bool Option);    // 0x3a89b0
void DrawBasicMaterial3(FD3DRenderInterface *RI, FMaterialPass *Pass, FD3DBasicMaterial &Material);             // 0x3ab2a0

// What the passes of the first shader version tell each other: 0x48 bytes. The names are invented.
struct FD3DBasicPasses1 {
    IDirect3DTexture9 *Base;                // 0x0
    IDirect3DTexture9 *Lightmap;            // 0x4: 0 where the pass has another kind than 0
    IDirect3DTexture9 *Normal;              // 0x8
    IDirect3DTexture9 *SelfNormal;          // 0xc: the same or 0
    IDirect3DTexture9 *SpecularMask;        // 0x10
    IDirect3DTexture9 *RainNormal;          // 0x14
    IDirect3DCubeTexture9 *DiffuseCube;     // 0x18
    IDirect3DCubeTexture9 *NormalizeCube;   // 0x1c
    D3DXVECTOR4 Diffuse;                    // 0x20
    D3DXVECTOR4 Ambient;                    // 0x30: until a pass added it
    bool Drawn;                             // 0x40
    bool DrewMask;                          // 0x41
    bool HasEnvironment;                    // 0x42
    bool HasSpecular;                       // 0x43
    bool DrewLights;                        // 0x44
    bool unk_45;                            // 0x45
    bool DrewDiffuse;                       // 0x46
    bool unk_47;                            // 0x47

    FD3DBasicPasses1()
    {
        Drawn = false;
        DrewMask = false;
        HasSpecular = false;
        HasEnvironment = false;
        DrewLights = false;
        unk_45 = false;
        DrewDiffuse = false;
        unk_47 = false;
    }
};

// What DrawLightPasses is told and what it answers: 0x34 bytes. The names are invented.
struct FD3DLightPasses {
    INT unk_0;                              // 0x0
    D3DXVECTOR4 Diffuse;                    // 0x4
    D3DXVECTOR4 unk_14;                     // 0x14
    bool unk_24;                            // 0x24
    bool Drawn;                             // 0x25: the answer
    FLOAT BackLight;                        // 0x28
    FLOAT BackLightScale;                   // 0x2c
    bool unk_30;                            // 0x30
    bool unk_31;                            // 0x31
};
void DrawLightPasses(FD3DRenderInterface *RI, FMaterialPass *Pass, FD3DLightPasses &Options);           // 0x3be350

// How fast the rain fades with the distance. The name is invented.
template <class OPTIONS>
__forceinline FLOAT GetRainFadeScale(const OPTIONS &Options)
{
    return Options.RainFade2 > Options.RainFade ? 1.f / (Options.RainFade2 - Options.RainFade) : 0.f;
}

// Where the rain starts to fade. The name is invented.
template <class OPTIONS>
__forceinline FLOAT GetRainFadeOffset(const OPTIONS &Options, FLOAT Scale)
{
    return Options.RainFade2 > Options.RainFade ? Scale * Options.RainFade : -1.f;
}

// What the passes for highlights are told: 0x30 bytes. The names are invented.
struct FD3DSpecularPasses1 {
    IDirect3DTexture9 *Normal;              // 0x0
    IDirect3DTexture9 *RainNormal;          // 0x4
    IDirect3DCubeTexture9 *NormalizeCube;   // 0x8
    FPlane Color;                           // 0xc
    BYTE ExponentMapFactor;                 // 0x1c
    BYTE ExponentLevel;                     // 0x1d
    BYTE WaterLevel;                        // 0x1e
    FLOAT RainScale;                        // 0x20
    bool IsRaining;                         // 0x24
    FLOAT RainFade;                         // 0x28
    FLOAT RainFade2;                        // 0x2c
};

// What the pass for a reflected cube map is told: 0x54 bytes. The names are invented.
struct FD3DEnvironmentOptions {
    bool unk_0;                             // 0x0
    bool unk_1;                             // 0x1
    FLOAT unk_4;                            // 0x4
    FLOAT unk_8;                            // 0x8
};
struct FD3DEnvironmentPass1 {
    IDirect3DTexture9 *Normal;              // 0x0
    IDirect3DTexture9 *RainNormal;          // 0x4
    IDirect3DCubeTexture9 *Environment;     // 0x8
    IDirect3DTexture9 *SpecularMask;        // 0xc
    IDirect3DTexture9 *unk_10;              // 0x10
    FPlane Color;                           // 0x14
    FLOAT WaterLevel;                       // 0x24
    FLOAT RainScale;                        // 0x28
    bool IsRaining;                         // 0x2c
    FLOAT RainFade;                         // 0x30
    FLOAT RainFade2;                        // 0x34
    FLOAT unk_38;                           // 0x38
    FLOAT unk_3c;                           // 0x3c
    BYTE unk_40;                            // 0x40
    FLOAT unk_44;                           // 0x44: the height map needs more than 0
    FD3DEnvironmentOptions More;            // 0x48
};
void DrawSpecularSpots(FD3DRenderInterface *RI, FMaterialPass *Pass, FD3DSpecularPasses1 &Options,
                       bool WithShadow);                                                                // 0x3bfd50
void DrawSpecularLights(FD3DRenderInterface *RI, FMaterialPass *Pass, FD3DSpecularPasses1 &Options);    // 0x3bf550
void DrawEnvironment(FD3DRenderInterface *RI, FMaterialPass *Pass, FD3DEnvironmentPass1 &Options);      // 0x3bf490

// The vertex and pixel shaders for each kind of pass. The names are invented.
extern const INT GDiffuseVertexShaders[13];         // 0x1112f190
extern const INT GDiffusePixelShaders[13];          // 0x1112f15c
extern const INT GSpecularMaskVertexShaders[13];    // 0x1112f1fc
extern const INT GSpotLightVertexShaders[13];       // 0x1112f124
extern const INT GSpotLightPixelShaders[13];        // 0x1112f0f0
extern const INT GBaseMaskVertexShaders[13];        // 0x1112f1c4
extern const INT GLightVertexShaders[4];            // 0x1112f87c
extern const INT GFoggedLightVertexShaders[4];      // 0x1112f88c
extern const INT GEnvironmentVertexShaders[13];     // 0x1112f89c
extern const INT GEnvironmentVertexShaders2[13];    // 0x1112f8d0
extern const INT GEnvironmentVertexShaders3[13];    // 0x1112f904
extern const INT GFlatEnvironmentVertexShaders[13];     // 0x1112f938
extern const INT GFlatEnvironmentVertexShaders2[13];    // 0x1112f96c
extern const INT GFlatEnvironmentVertexShaders3[13];    // 0x1112f9a0
extern const INT GSpecularLightPixelShaders[13];    // 0x1112f9d4
extern const INT GSpecularLightVertexShaders[13];   // 0x1112fa08
extern const INT GSpecularSpotPixelShaders[13];     // 0x1112fa3c
extern const INT GSpecularSpotVertexShaders[13];    // 0x1112fa70

// The names of all functions here are invented.
void DrawLitPass(FD3DRenderInterface *RI, FMaterialPass *Pass, UINT Count, FD3DBasicMaterial &Material,
                 FD3DBasicPasses1 &Passes, const D3DXVECTOR4 &LastColor, bool AddDiffuse);                   // 0x3a4ae0
bool SetDiffuseLights(FD3DRenderInterface *RI, FDynamicLightLink *Link, FLOAT BackLight, const D3DXVECTOR4 &Color);  // 0x3a58d0
bool SetSpecularLights(FD3DRenderInterface *RI, FMaterialPass *Pass, const D3DXVECTOR4 &Color, FDynamicLightLink *Link); // 0x3a5a70
void DrawDiffuseLights(FD3DRenderInterface *RI, FMaterialPass *Pass, FD3DBasicMaterial &Material,
                       FD3DBasicPasses1 &Passes);                                                       // 0x3a5be0
bool DrawCombinedPass(FD3DRenderInterface *RI, FMaterialPass *Pass, FD3DBasicMaterial &Material,
                      FD3DBasicPasses1 &Passes);                                                        // 0x3a6570
void DrawLayeredPasses(FD3DRenderInterface *RI, FMaterialPass *Pass, FD3DBasicMaterial &Material,
                       FD3DBasicPasses1 &Passes);                                                       // 0x3a7170
void DrawSpotLights(FD3DRenderInterface *RI, FMaterialPass *Pass, FD3DBasicMaterial &Material,
                     FD3DBasicPasses1 &Passes, bool WithShadow);                                             // 0x3a52d0
void DrawBaseOverLight(FD3DRenderInterface *RI, FMaterialPass *Pass, FD3DBasicMaterial &Material,
                       FD3DBasicPasses1 &Passes);                                                       // 0x3a5f50
void DrawSpecularMask(FD3DRenderInterface *RI, FMaterialPass *Pass, FD3DBasicMaterial &Material,
                      FD3DBasicPasses1 &Passes, FLOAT Scale);                                           // 0x3a62e0
void DrawBasicPasses1(FD3DRenderInterface *RI, FMaterialPass *Pass, FD3DBasicMaterial &Material, FD3DBasicPasses1 Passes);   // 0x3a7d40

#endif // CAMPAIGN_D3D_D3D_BASIC_MATERIAL_H
