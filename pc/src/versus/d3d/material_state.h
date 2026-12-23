// material_state.h -- the pass and stage state that the material setups of the Direct3D
// render interface fill in. The name of the stage record is invented. The offsets come from the
// binary, the texture operations and arguments are Direct3D 8's. d3d/material_types.h
// includes this after the vector and matrix types.

#ifndef VERSUS_D3D_MATERIAL_STATE_H
#define VERSUS_D3D_MATERIAL_STATE_H

#include "../lib/directx/d3d8_device.h"



enum ETexClampMode {
    TC_Wrap,
    TC_Clamp
};

enum EFillMode {
    FM_Wireframe,
    FM_Solid = 2
};

// How a modifier mixes the material with what is behind it. The names are UnrealScript's.
enum EFrameBufferBlending {
    FB_Overwrite,
    FB_Modulate,
    FB_AlphaBlend,
    FB_AlphaModulate_MightNotFogCorrectly,
    FB_Translucent,
    FB_Darken,
    FB_Brighten,
    FB_Invisible,
    FB_ShadowBlend
};

class FD3DTexture;

// One texture stage. 0x7c bytes.
struct FD3DStageState {
    FD3DTexture *Texture;         // 0x00
    DWORD AddressU;                     // 0x04
    DWORD AddressV;                     // 0x08
    DWORD AddressW;                     // 0x0c
    FLOAT MipBias;                      // 0x10
    DWORD ColorOp;                      // 0x14
    DWORD AlphaOp;                      // 0x18
    DWORD ColorArg0;                    // 0x1c
    DWORD ColorArg1;                    // 0x20
    DWORD ColorArg2;                    // 0x24
    DWORD AlphaArg1;                    // 0x28
    DWORD AlphaArg2;                    // 0x2c
    DWORD TexCoordIndex;                // 0x30
    DWORD TextureTransformFlags;        // 0x34
    UBOOL UseMatrix;                    // 0x38
    FMatrix Matrix;                     // 0x3c
};

// One rendering pass. The class name comes from its allocation tag.
class FD3DMaterialState {
public:
    UBOOL AlphaBlending;                // 0x00
    UBOOL AlphaTest;                    // 0x04
    BYTE AlphaRef;                      // 0x08
    UBOOL ZTest;                        // 0x0c
    UBOOL ZWrite;                       // 0x10
    UBOOL TwoSided;                     // 0x14
    INT FillMode;                       // 0x18
    DWORD TextureFactor;                // 0x1c
    DWORD SrcBlend;                     // 0x20
    DWORD DestBlend;                    // 0x24
    UBOOL OverrideFogColor;             // 0x28
    FColor FogColor;                    // 0x2c
    INT StagesUsed;                     // 0x30
    FD3DStageState Stages[8];              // 0x34
    DWORD PixelShader;                  // 0x414
    INT NumPixelShaderConstants;        // 0x418
    FPlane PixelShaderConstants[1];     // 0x41c
    INT Dirty;                          // 0x42c
};

// The states that are free for reuse.
class FD3DMaterialStateArray {
public:
    FD3DMaterialState **Data;
    INT ArrayNum;
    INT ArrayMax;

    FD3DMaterialState *Get(FD3DMaterialState *Template);
};

#endif
