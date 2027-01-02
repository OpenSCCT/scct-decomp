// tone_mapping.h -- what the tone mapping of the bright parts of a frame works with
#ifndef CAMPAIGN_D3D_TONE_MAPPING_H
#define CAMPAIGN_D3D_TONE_MAPPING_H

#include "../actor/level_infos.h"
#include "d3d_render_device.h"
#include "../lib/d3dx/math_types.h"
#include "shader_vectors.h"

// The settings TM_ of the level in the form that the shaders want: 0x48 bytes. A curve is a scale
// and an offset that bring the luminance to 0 to 1, then the step and the start of the result.
// All names are invented.
struct FToneMapping {
    FLOAT AdaptationTime;                   // 0x0
    FLOAT GlowStrength;                     // 0x4
    FLOAT GlowOffset;                       // 0x8
    FLOAT DarkCurve[4];                     // 0xc
    FLOAT BrightCurve[4];                   // 0x1c
    FLOAT NormalEnd;                        // 0x2c
    FLOAT BrightnessMax;                    // 0x30
    FLOAT BrightnessMin;                    // 0x34
    FLOAT LogScale, LogOffset;              // 0x38: of the luminance as it is stored
    FLOAT InverseLogScale, InverseLogOffset;        // 0x40
};

void GetToneMapping(FLOAT *Values, ALevelInfo *Level, bool NightVision);              // 0x38e060

// One step of making a picture smaller. All names are invented.
struct FD3DReduction {
    IDirect3DSurface9 *Target;              // 0x0
    UINT Size;                              // 0x4: of the target, in both directions
    IDirect3DTexture9 *Source;              // 0x8
    FLOAT SourceWidth, SourceHeight;        // 0xc
    FLOAT Width, Height;                    // 0x14: the part of the source that counts, 1 for all
    FLOAT X, Y;                             // 0x1c: where it starts
};

// Multiplies four numbers and gives the result. The name is invented.
static __forceinline D3DXVECTOR4 GetScaled(const D3DXVECTOR4 &Vector, FLOAT Scale)
{
    D3DXVECTOR4 Result = Vector;
    ScaleVector(Result, Scale);
    return Result;
}

// Where the vertex shader finds a texture for a quad over the whole target. The name is invented.
D3DXVECTOR4 *GetQuadTransform(D3DXVECTOR4 *Out, UINT Width, UINT Height, UINT X,
                              UINT Y);                                              // 0x391900

// VIEW: part of FD3DRenderInterface, to be joined with d3d_render_interface.h. The names are
// invented.
class FD3DToneMapper : public FD3DRenderInterface {
public:
    void Reduce(UINT Width, UINT Height, const FD3DReduction *Steps, UINT Count, INT FirstShader,
                INT Shader, const FLOAT *Constants, INT NumConstants, bool Spread);     // 0x394d90
    void ReduceScene(UINT Width, UINT Height, INT FirstShader, INT Shader, const FLOAT *Constants,
                     INT NumConstants, bool Spread);                                    // 0x39bcd0
    void FillTarget(IDirect3DSurface9 *Target, const D3DXVECTOR4 &Color);           // 0x3998a0
    void ToneMap2(bool Blend, bool NightVision, bool Reset);                        // 0x39fb70
    void ToneMap3(bool Blend, bool NightVision, bool Reset);                        // 0x39def0
    void ToneMap4(bool Blend, bool NightVision);                                    // 0x39cb10
    void ToneMap(bool Blend, bool NightVision);                                     // 0x3a3020
};

#endif // CAMPAIGN_D3D_TONE_MAPPING_H
