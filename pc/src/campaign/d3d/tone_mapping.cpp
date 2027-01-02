// tone_mapping.cpp -- the tone mapping of a frame: its glow and the brightness that the eye has
// got used to
#include "../actor/controllers.h"
#include "../core/app_cycles.h"
#include "../core/machine_info.h"
#include "d3d_globals.h"
#include "d3d_resources.h"
#include "tone_mapping.h"

// FD3DToneMapper::Reduce: draws each step from its source to its target. The first step has a
// shader of its own. It is left out when the caller gives no size. With Spread the two smallest
// pictures are then added to the larger ones before them. The name is invented.
void FD3DToneMapper::Reduce(UINT Width, UINT Height, const FD3DReduction *Steps, UINT Count,
                            INT FirstShader, INT Shader, const FLOAT *Constants, INT NumConstants,
                            bool Spread)
{
    RenDev->SetQuadStreams();
    RenDev->SetVertexShader(47, 5);
    RenDev->SetPlainPixelShader(FirstShader);
    if (NumConstants)
        RenDev->Device->SetPixelShaderConstantF(0, Constants, NumConstants);
    RenDev->SetRenderState(D3DSI_CullMode, D3DCULL_NONE);
    RenDev->SetRenderState(D3DSI_ZEnable, 0);
    RenDev->SetRenderState(D3DSI_StencilEnable, 0);
    RenDev->SetSamplerState(0, D3DSI_AddressU, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(0, D3DSI_AddressV, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(1, D3DSI_AddressU, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(1, D3DSI_AddressV, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(2, D3DSI_AddressU, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(2, D3DSI_AddressV, D3DTADDRESS_CLAMP);

    UINT i = Width == 0 && Height == 0 ? 1 : 0;
    for (; i < Count; i++) {
        const FD3DReduction &Step = Steps[i];
        SetTargets(Step.Target, 0);
        SetViewport(0, 0, Step.Size, Step.Size);
        RenDev->SetTexture(0, Step.Source);
        RenDev->SetTexture(1, Step.Source);
        RenDev->SetTexture(2, Step.Source);
        RenDev->SetTexture(3, Step.Source);

        FLOAT Left = Step.X == 0.f ? -1.f / Step.SourceWidth
            : 1.f / RenDev->TargetWidth - 1.f / Step.SourceWidth;
        FLOAT Right = Step.X == 0.f ? 1.f / Step.SourceWidth
            : 1.f / RenDev->TargetWidth + 1.f / Step.SourceWidth;
        FLOAT Top = Step.Y == 0.f ? -1.f / Step.SourceHeight
            : 1.f / RenDev->TargetHeight - 1.f / Step.SourceHeight;
        FLOAT Bottom = Step.Y == 0.f ? 1.f / Step.SourceHeight
            : 1.f / RenDev->TargetHeight + 1.f / Step.SourceHeight;
        FLOAT Offsets[4][4] = {
            { Step.Width, -Step.Height, Left + Step.X, Step.Height + Step.Y + Bottom },
            { Step.Width, -Step.Height, Right + Step.X, Step.Height + Step.Y + Bottom },
            { Step.Width, -Step.Height, Left + Step.X, Step.Height + Step.Y + Top },
            { Step.Width, -Step.Height, Right + Step.X, Step.Height + Step.Y + Top }
        };
        RenDev->SetVertexShaderConstants(20, Offsets[0], 4);
        RenDev->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 4, 0, 2);
        if (i == 0 && FirstShader != Shader)
            RenDev->SetPlainPixelShader(Shader);
    }

    if (Spread) {
        struct FSpread {
            IDirect3DSurface9 *Target;
            UINT Size;
            IDirect3DTexture9 *Source;
            FLOAT SourceSize;
        };
        FSpread Spreads[2] = {
            { RenDev->BlurSurfaces[3], 32, RenDev->BlurTextures[4], 16.f },
            { RenDev->BlurSurfaces[2], 64, RenDev->BlurTextures[3], 32.f }
        };
        RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 1);
        RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_ONE);
        RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_ONE);
        for (INT j = 0; j < 2; j++) {
            SetTargets(Spreads[j].Target, 0);
            SetViewport(0, 0, Spreads[j].Size, Spreads[j].Size);
            RenDev->SetTexture(0, Spreads[j].Source);
            RenDev->SetTexture(1, Spreads[j].Source);
            RenDev->SetTexture(2, Spreads[j].Source);
            RenDev->SetTexture(3, Spreads[j].Source);

            FLOAT Pixel = 1.f / Spreads[j].SourceSize;
            FLOAT Half = 0.5f * Pixel;
            FLOAT Middle = 0.75f * Pixel;
            FLOAT Offsets[4][4] = {
                { 1.f, -1.f, Middle - Half, 1.f + (Middle + Half) },
                { 1.f, -1.f, Middle + Half, 1.f + (Middle + Half) },
                { 1.f, -1.f, Middle - Half, 1.f - Half + Middle },
                { 1.f, -1.f, Middle + Half, 1.f - Half + Middle }
            };
            RenDev->SetVertexShaderConstants(20, Offsets[0], 4);
            RenDev->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 4, 0, 2);
        }
    }
    RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 0);
    RenDev->SetRenderState(D3DSI_ZEnable, 1);
    RenDev->SetRenderState(D3DSI_StencilEnable, 1);
    RenDev->SetSamplerState(0, D3DSI_AddressU, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(0, D3DSI_AddressV, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(1, D3DSI_AddressU, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(1, D3DSI_AddressV, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(2, D3DSI_AddressU, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(2, D3DSI_AddressV, D3DTADDRESS_WRAP);
}

// FD3DToneMapper::ReduceScene: fills the five blur textures, each from the one before, the first
// from the copy of the scene. The name is invented.
// FAKEMATCH: the same four quotients. The outer casts to FLOAT change no value. They only decide
// the order of two instructions, and nothing else shows that the original had them.
void FD3DToneMapper::ReduceScene(UINT Width, UINT Height, INT FirstShader, INT Shader,
                                 const FLOAT *Constants, INT NumConstants, bool Spread)
{
    FD3DReduction Steps[5] = {
        { RenDev->BlurSurfaces[0], 256, RenDev->SceneCopy,
          (FLOAT)RenDev->TargetWidth, (FLOAT)RenDev->TargetHeight,
          (FLOAT)(Width / (FLOAT)RenDev->TargetWidth),
          (FLOAT)(Height / (FLOAT)RenDev->TargetHeight),
          (FLOAT)(GUnk_11230370 / (FLOAT)RenDev->TargetWidth),
          (FLOAT)(GUnk_1123036c / (FLOAT)RenDev->TargetHeight) },
        { RenDev->BlurSurfaces[1], 128, RenDev->BlurTextures[0], 256.f, 256.f, 1.f, 1.f, 0.f, 0.f },
        { RenDev->BlurSurfaces[2], 64, RenDev->BlurTextures[1], 128.f, 128.f, 1.f, 1.f, 0.f, 0.f },
        { RenDev->BlurSurfaces[3], 32, RenDev->BlurTextures[2], 64.f, 64.f, 1.f, 1.f, 0.f, 0.f },
        { RenDev->BlurSurfaces[4], 16, RenDev->BlurTextures[3], 32.f, 32.f, 1.f, 1.f, 0.f, 0.f }
    };
    Reduce(Width, Height, Steps, 5, FirstShader, Shader, Constants, NumConstants, Spread);
}

// FD3DToneMapper::ToneMap4: copies the frame that lies in the texture with 16 bits a channel to
// the screen, with the glow of its bright parts and the brightness that the eye has got used to. It
// has no buffer of its own for the frame before the glow. The name is invented.
void FD3DToneMapper::ToneMap4(bool Blend, bool NightVision)
{
    if (RenDev->unk_4c5e && RenDev->BackBuffer != RenDev->HdrSceneSurface)
        return;

    ALevelInfo *Level = Viewport->Actor->Level;
    FToneMapping Settings;
    GetToneMapping(&Settings.AdaptationTime, Level, NightVision);

    RenDev->SetQuadStreams();
    RenDev->SetRenderState(D3DSI_CullMode, D3DCULL_NONE);
    RenDev->SetRenderState(D3DSI_ZEnable, 0);
    RenDev->SetRenderState(D3DSI_StencilEnable, 0);
    RenDev->SetSamplerState(0, D3DSI_AddressU, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(0, D3DSI_AddressV, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(1, D3DSI_AddressU, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(1, D3DSI_AddressV, D3DTADDRESS_CLAMP);

    // The glow: the bright parts of the frame in a smaller picture.
    RenDev->SetVertexShader3(11, 5);
    SetTargets(RenDev->BlurSurfaces[0], 0);
    RenDev->SetPlainPixelShader3(11);
    D3DSURFACE_DESC Desc;
    RenDev->HdrScene->GetLevelDesc(0, &Desc);
    FLOAT PixelWidth = 1.f / Desc.Width;
    FLOAT PixelHeight = 1.f / Desc.Height;
    FLOAT GlowValues[5][4] = {
        { 0.f, 0.f, 4.f, Level->HDR_GlowStart * 4.f },
        { PixelWidth, PixelHeight, PixelWidth, -PixelHeight },
        { -PixelWidth, PixelHeight, -PixelWidth, -PixelHeight },
        { Settings.BrightnessMax, Settings.BrightnessMin, Settings.LogScale, Settings.LogOffset },
        { Settings.GlowStrength, Settings.GlowOffset * 4.f, 0.f, 0.f }
    };
    D3DXVECTOR4 Weights = GetScaled(D3DXVECTOR4(0.3f, 0.59f, 0.11f, 0.f), 0.25f);
    SetVertexVector(RenDev, 20, D3DXVECTOR4(1.f, -1.f, 1.f / Desc.Width * 0.5f,
                                             1.f / Desc.Height * 0.5f + 1.f));
    RenDev->SetPixelShaderConstants(1, GlowValues[0], 5);
    SetPixelVector(RenDev, 6, Weights);
    UBOOL UseLuminance = RenDev->unk_4d4d;
    RenDev->SetPixelShaderOption(0, UseLuminance);
    IDirect3DTexture9 *LastFrame;
    if (Blend)
        LastFrame = RenDev->SceneCopy;
    else
        LastFrame = GetTexture(GetSharedTexture(0))->Texture;
    RenDev->SetTexture(0, RenDev->HdrScene);
    RenDev->SetTexture(1, LastFrame);
    RenDev->SetTexture(2, 0);
    RenDev->SetTexture(3, 0);
    RenDev->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 4, 0, 2);
    ReduceScene(0, 0, 1, 1, 0, 0, true);
    if (RenDev->unk_4d4d) {
        FD3DReduction Steps[4] = {
            { RenDev->LuminanceSurfaces[0], 8,
              RenDev->BlurTextures[4], 8.f, 8.f, 1.f, 1.f, 0.f, 0.f },
            { RenDev->LuminanceSurfaces[1], 4,
              RenDev->LuminanceTextures[0], 4.f, 4.f, 1.f, 1.f, 0.f, 0.f },
            { RenDev->LuminanceSurfaces[2], 2,
              RenDev->LuminanceTextures[1], 2.f, 2.f, 1.f, 1.f, 0.f, 0.f },
            { RenDev->LuminanceSurfaces[4], 1,
              RenDev->LuminanceTextures[2], 1.f, 1.f, 1.f, 1.f, 0.f, 0.f }
        };
        Reduce(16, 16, Steps, 4, 3, 1, 0, 0, false);
    }
    RenDev->SetSamplerState(0, D3DSI_AddressU, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(0, D3DSI_AddressV, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(1, D3DSI_AddressU, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(1, D3DSI_AddressV, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(2, D3DSI_AddressU, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(2, D3DSI_AddressV, D3DTADDRESS_CLAMP);
    RenDev->SetRenderState(D3DSI_ZEnable, 0);
    RenDev->SetVertexShader3(11, 5);

    // The eye gets used to the luminance of the frame.
    if (RenDev->unk_4d4d) {
        static DWORD LastCycles = appCycles();      // 0x112303c0
        DWORD Cycles = appCycles();
        DOUBLE Passed = (Cycles - LastCycles) * GSecondsPerCycle / Settings.AdaptationTime;
        FLOAT Rate = Passed < 1.0 ? Passed : 1.0;
        LastCycles = Cycles;
        SetTargets(RenDev->LuminanceSurfaces[3], 0);
        RenDev->SetTexture(0, RenDev->LuminanceTextures[4]);
        SetVertexVector(RenDev, 20, D3DXVECTOR4(1.f, -1.f, 0.f, 1.f));
        RenDev->SetPlainPixelShader3(8);
        SetPixelVector(RenDev, 0, D3DXVECTOR4(Settings.InverseLogScale, Settings.InverseLogOffset,
                                              Settings.NormalEnd, Rate));
        RenDev->SetPixelShaderConstants(1, Settings.DarkCurve, 1);
        RenDev->SetPixelShaderConstants(2, Settings.BrightCurve, 1);
        SetPixelVector(RenDev, 3, D3DXVECTOR4(Settings.BrightnessMax, 0.f, 0.f, 0.f));
        RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 1);
        RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_SRCALPHA);
        RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_INVSRCALPHA);
        RenDev->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 4, 0, 2);
        RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 0);
    }

    // The frame, its glow and the luminance together give the screen.
    SetTargets(RenDev->DefaultTarget, RenDev->DefaultDepth);
    RenDev->BackBuffer = RenDev->DefaultTarget;
    RenDev->DepthBuffer = RenDev->DefaultDepth;
    RenDev->SetTexture(0, RenDev->HdrScene);
    RenDev->SetTexture(1, RenDev->BlurTextures[0]);
    RenDev->SetTexture(2, RenDev->BlurTextures[1]);
    RenDev->SetTexture(3, RenDev->BlurTextures[2]);
    RenDev->SetTexture(4, RenDev->BlurTextures[3]);
    RenDev->SetTexture(5, RenDev->LuminanceTextures[3]);
    RenDev->SetPlainPixelShader3(14);
    static FLOAT BlurScales[4] = { 0.35f, 0.4f, 0.8f, 1.f };        // 0x111c3130
    static FLOAT BlurWeights[4] = { 0.2f, 0.3f, 0.3f, 0.3f };       // 0x111c3140
    FLOAT BlurValues[13][4] = {
        { 1.f / Desc.Width, 1.f / Desc.Height, 0.5f / Desc.Width, 0.5f / Desc.Height },
        { BlurScales[0] * (1.f / 256.f), BlurScales[0] * (1.f / 256.f),
          BlurScales[0] * (1.f / 256.f), BlurScales[0] * (-1.f / 256.f) },
        { BlurScales[0] * (-1.f / 256.f), BlurScales[0] * (1.f / 256.f),
          BlurScales[0] * (-1.f / 256.f), BlurScales[0] * (-1.f / 256.f) },
        { BlurWeights[0], BlurWeights[0], BlurWeights[0], BlurWeights[0] },
        { BlurScales[1] * 0.f, BlurScales[1] * (1.f / 128.f),
          BlurScales[1] * (1.f / 128.f), BlurScales[1] * 0.f },
        { BlurScales[1] * (-1.f / 128.f), BlurScales[1] * 0.f,
          BlurScales[1] * 0.f, BlurScales[1] * (-1.f / 128.f) },
        { BlurWeights[1], BlurWeights[1], BlurWeights[1], BlurWeights[1] },
        { BlurScales[2] * (1.f / 64.f), BlurScales[2] * (1.f / 64.f),
          BlurScales[2] * (1.f / 64.f), BlurScales[2] * (-1.f / 64.f) },
        { BlurScales[2] * (-1.f / 64.f), BlurScales[2] * (1.f / 64.f),
          BlurScales[2] * (-1.f / 64.f), BlurScales[2] * (-1.f / 64.f) },
        { BlurWeights[2], BlurWeights[2], BlurWeights[2], BlurWeights[2] },
        { BlurScales[3] * 0.f, BlurScales[3] * (1.f / 32.f),
          BlurScales[3] * 0.f, BlurScales[3] * (-1.f / 32.f) },
        { BlurScales[3] * (-1.f / 32.f), BlurScales[3] * 0.f,
          BlurScales[3] * (1.f / 32.f), BlurScales[3] * 0.f },
        { BlurWeights[3], BlurWeights[3], BlurWeights[3], BlurWeights[3] }
    };
    FLOAT Offsets[4][4] = {
        { 1.f, -1.f, 1.f / 256.f, 1.f + 1.f / 256.f },
        { 1.f, -1.f, 1.f / 128.f, 1.f + 1.f / 128.f },
        { 1.f, -1.f, 1.f / 64.f, 1.f + 1.f / 64.f },
        { 1.f, -1.f, 1.f / 32.f, 1.f + 1.f / 32.f }
    };
    RenDev->SetVertexShaderConstants(20, Offsets[0], 4);
    RenDev->SetPixelShaderConstants(0, BlurValues[0], 13);
    RenDev->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 4, 0, 2);
    RenDev->SetTexture(0, 0);
    RenDev->SetTexture(1, 0);
    RenDev->SetTexture(2, 0);
    RenDev->SetTexture(3, 0);
    RenDev->SetTexture(4, 0);
    RenDev->SetTexture(5, 0);
    RenDev->SetRenderState(D3DSI_ZEnable, 1);
    RenDev->SetRenderState(D3DSI_StencilEnable, 1);
    RenDev->SetSamplerState(0, D3DSI_AddressU, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(0, D3DSI_AddressV, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(1, D3DSI_AddressU, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(1, D3DSI_AddressV, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(2, D3DSI_AddressU, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(2, D3DSI_AddressV, D3DTADDRESS_WRAP);
    SetViewport(GUnk_11230370, GUnk_1123036c, Viewport->SizeX, Viewport->SizeY);
    RenDev->Device->StretchRect(RenDev->BlurSurfaces[3], 0, RenDev->unk_4c10, 0, D3DTEXF_NONE);
}

// FD3DToneMapper::ToneMap3: does the same through a copy of the frame that the glow starts from
// and with more samples. The shaders are of model 3. The name is invented.
void FD3DToneMapper::ToneMap3(bool Blend, bool NightVision, bool Reset)
{
    if (RenDev->unk_4c5e && RenDev->BackBuffer != RenDev->HdrSceneSurface)
        return;

    ALevelInfo *Level = Viewport->Actor->Level;
    FToneMapping Settings;
    GetToneMapping(&Settings.AdaptationTime, Level, NightVision);

    RenDev->SetQuadStreams();
    RenDev->SetRenderState(D3DSI_CullMode, D3DCULL_NONE);
    RenDev->SetRenderState(D3DSI_ZEnable, 0);
    RenDev->SetRenderState(D3DSI_StencilEnable, 0);
    RenDev->SetSamplerState(0, D3DSI_AddressU, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(0, D3DSI_AddressV, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(1, D3DSI_AddressU, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(1, D3DSI_AddressV, D3DTADDRESS_CLAMP);
    RenDev->SetVertexShader3(11, 5);

    D3DSURFACE_DESC Desc;
    RenDev->HdrScene->GetLevelDesc(0, &Desc);
    UBOOL UseLuminance = RenDev->unk_4d4d;
    RenDev->SetPixelShaderOption(0, UseLuminance);
    RenDev->SetTexture(0, RenDev->HdrScene);
    RenDev->SetSamplerState(0, D3DSI_MinFilter, D3DTEXF_POINT);
    RenDev->SetSamplerState(0, D3DSI_MagFilter, D3DTEXF_POINT);

    FLOAT GlowValues[2][4] = {
        { 4.f, Level->HDR_GlowStart, Settings.GlowStrength, Settings.GlowOffset },
        { Settings.BrightnessMax, Settings.BrightnessMin, Settings.LogScale, Settings.LogOffset }
    };
    FLOAT LuminanceWeights[4] = { 0.3f, 0.59f, 0.11f, 0.f };
    D3DXVECTOR4 Transform;
    RenDev->SetPixelShaderConstants(0, GlowValues[0], 2);
    RenDev->SetPixelShaderConstants(2, LuminanceWeights, 1);

    // The samples of the glow: four side by side, then four one below the other.
    FLOAT GlowOffsets[2][4][4] = {
        {
            { 1.f, -1.f, -1.f / 800.f, 1.f + 0.5f / 600.f },
            { 1.f, -1.f, -0.5f / 800.f, 1.f + 0.5f / 600.f },
            { 1.f, -1.f, 0.5f / 800.f, 1.f + 0.5f / 600.f },
            { 1.f, -1.f, 1.f / 800.f, 1.f + 0.5f / 600.f }
        }, {
            { 1.f, -1.f, 0.5f / 256.f, 1.f - 2.f / 600.f },
            { 1.f, -1.f, 0.5f / 256.f, 1.f - 1.f / 600.f },
            { 1.f, -1.f, 0.5f / 256.f, 1.f + 1.f / 600.f },
            { 1.f, -1.f, 0.5f / 256.f, 1.f + 2.f / 600.f }
        }
    };
    if (Blend) {
        RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 1);
        RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_ONE);
        RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_ONE);
        RenDev->SetRenderState(D3DSI_SeparateAlphaBlendEnable, 1);
        RenDev->SetRenderState(D3DSI_SrcBlendAlpha, D3DBLEND_ONE);
        RenDev->SetRenderState(D3DSI_DestBlendAlpha, D3DBLEND_ZERO);
    }
    SetVertexVector(RenDev, 20, *GetQuadTransform(&Transform, Desc.Width, Desc.Height, 0, 0));
    SetTargets(RenDev->SceneCopySurface, 0);
    RenDev->SetPlainPixelShader3(12);
    RenDev->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 4, 0, 2);
    RenDev->SetSamplerState(0, D3DSI_MinFilter, D3DTEXF_LINEAR);
    RenDev->SetSamplerState(0, D3DSI_MagFilter, D3DTEXF_LINEAR);
    if (Blend) {
        RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 0);
        RenDev->SetRenderState(D3DSI_SeparateAlphaBlendEnable, 0);
    }

    // The glow: the frame becomes narrower, then lower.
    RenDev->SetVertexShaderConstants(20, GlowOffsets[0][0], 4);
    SetTargets(RenDev->unk_4c00, 0);
    RenDev->SetTexture(0, RenDev->SceneCopy);
    RenDev->SetPlainPixelShader3(1);
    RenDev->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 4, 0, 2);
    RenDev->SetVertexShaderConstants(20, GlowOffsets[1][0], 4);
    SetTargets(RenDev->unk_4d4d ? RenDev->BlurSurfaces2[0] : RenDev->BlurSurfaces[0], 0);
    RenDev->SetPlainPixelShader3(1);
    RenDev->SetTexture(0, RenDev->unk_4bfc);
    RenDev->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 4, 0, 2);
    if (RenDev->unk_4d4d) {
        SetTargets(RenDev->BlurSurfaces[0], 0);
        RenDev->SetTexture(0, RenDev->BlurTextures2[0]);
        SetVertexVector(RenDev, 20, *GetQuadTransform(&Transform, 256, 256, 0, 0));
        RenDev->SetPlainPixelShader3(13);
        RenDev->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 4, 0, 2);
    }
    ReduceScene(0, 0, 2, 2, 0, 0, true);
    if (RenDev->unk_4d4d) {
        FD3DReduction Steps[4] = {
            { RenDev->LuminanceSurfaces[0], 8,
              RenDev->BlurTextures[4], 8.f, 8.f, 1.f, 1.f, 0.f, 0.f },
            { RenDev->LuminanceSurfaces[1], 4,
              RenDev->LuminanceTextures[0], 4.f, 4.f, 1.f, 1.f, 0.f, 0.f },
            { RenDev->LuminanceSurfaces[2], 2,
              RenDev->LuminanceTextures[1], 2.f, 2.f, 1.f, 1.f, 0.f, 0.f },
            { RenDev->LuminanceSurfaces[4], 1,
              RenDev->LuminanceTextures[2], 1.f, 1.f, 1.f, 1.f, 0.f, 0.f }
        };
        Reduce(16, 16, Steps, 4, 3, 1, 0, 0, false);
    }
    RenDev->SetSamplerState(0, D3DSI_AddressU, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(0, D3DSI_AddressV, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(1, D3DSI_AddressU, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(1, D3DSI_AddressV, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(2, D3DSI_AddressU, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(2, D3DSI_AddressV, D3DTADDRESS_CLAMP);
    RenDev->SetRenderState(D3DSI_ZEnable, 0);
    RenDev->SetVertexShader3(11, 5);

    // The eye gets used to the luminance of the frame.
    if (RenDev->unk_4d4d) {
        static DWORD LastCycles = appCycles();      // 0x112303ec
        static INT PassesLeft = 0;                  // 0x112303e8
        // How much of the last luminance goes: 1 takes the new one as it is.
        static FLOAT AdaptationRate = 1.f;          // 0x111c3150
        bool Update = Reset || PassesLeft == 0;
        if (Update) {
            DWORD Cycles = appCycles();
            DOUBLE Rate = (Cycles - LastCycles) * GSecondsPerCycle / Settings.AdaptationTime;
            AdaptationRate = Rate < 1.0 ? Rate : 1.0;
            LastCycles = Cycles;
            PassesLeft = RenDev->NumTargetSets - 1;
        } else {
            PassesLeft--;
        }
        SetTargets(RenDev->LuminanceSurfaces[3], 0);
        RenDev->SetTexture(0, RenDev->LuminanceTextures[4]);
        SetVertexVector(RenDev, 20, D3DXVECTOR4(1.f, -1.f, 0.f, 1.f));
        RenDev->SetPlainPixelShader3(8);
        SetPixelVector(RenDev, 0, D3DXVECTOR4(Settings.InverseLogScale, Settings.InverseLogOffset,
                                              Settings.NormalEnd, AdaptationRate));
        RenDev->SetPixelShaderConstants(1, Settings.DarkCurve, 1);
        RenDev->SetPixelShaderConstants(2, Settings.BrightCurve, 1);
        SetPixelVector(RenDev, 3, D3DXVECTOR4(Settings.BrightnessMax, 0.f, 0.f, 0.f));
        RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 1);
        RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_SRCALPHA);
        RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_INVSRCALPHA);
        RenDev->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 4, 0, 2);
        RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 0);
    }

    RenDev->SetTexture(1, RenDev->BlurTextures[0]);
    RenDev->SetTexture(2, RenDev->BlurTextures[1]);
    RenDev->SetTexture(3, RenDev->BlurTextures[2]);
    RenDev->SetTexture(4, RenDev->BlurTextures[3]);
    RenDev->SetTexture(5, RenDev->LuminanceTextures[3]);
    RenDev->SetSamplerState(0, D3DSI_MinFilter, D3DTEXF_POINT);
    RenDev->SetSamplerState(0, D3DSI_MagFilter, D3DTEXF_POINT);
    RenDev->SetSamplerState(5, D3DSI_MinFilter, D3DTEXF_POINT);
    RenDev->SetSamplerState(5, D3DSI_MagFilter, D3DTEXF_POINT);

    // The glow spreads.
    static D3DXVECTOR4 BlurScales(0.35f, 0.4f, 0.8f, 1.f);          // 0x112303d8
    static D3DXVECTOR4 BlurWeights(0.2f, 0.3f, 0.3f, 0.3f);         // 0x112303c8
    FLOAT Offsets[16][4] = {
        { 1.f, -1.f, BlurScales.x * (1.f / 256.f) + 1.f / 256.f,
          BlurScales.x * (1.f / 256.f) + (1.f + 1.f / 256.f) },
        { 1.f, -1.f, BlurScales.x * (1.f / 256.f) + 1.f / 256.f,
          (1.f + 1.f / 256.f) - BlurScales.x * (1.f / 256.f) },
        { 1.f, -1.f, 1.f / 256.f - BlurScales.x * (1.f / 256.f),
          BlurScales.x * (1.f / 256.f) + (1.f + 1.f / 256.f) },
        { 1.f, -1.f, 1.f / 256.f - BlurScales.x * (1.f / 256.f),
          (1.f + 1.f / 256.f) - BlurScales.x * (1.f / 256.f) },
        { 1.f, -1.f, BlurScales.y * 0.f + 1.f / 128.f,
          BlurScales.y * (1.f / 128.f) + (1.f + 1.f / 128.f) },
        { 1.f, -1.f, BlurScales.y * (1.f / 128.f) + 1.f / 128.f,
          BlurScales.y * 0.f + (1.f + 1.f / 128.f) },
        { 1.f, -1.f, 1.f / 128.f - BlurScales.y * (1.f / 128.f),
          BlurScales.y * 0.f + (1.f + 1.f / 128.f) },
        { 1.f, -1.f, BlurScales.y * 0.f + 1.f / 128.f,
          (1.f + 1.f / 128.f) - BlurScales.y * (1.f / 128.f) },
        { 1.f, -1.f, BlurScales.z * (1.f / 64.f) + 1.f / 64.f,
          BlurScales.z * (1.f / 64.f) + (1.f + 1.f / 64.f) },
        { 1.f, -1.f, BlurScales.z * (1.f / 64.f) + 1.f / 64.f,
          (1.f + 1.f / 64.f) - BlurScales.z * (1.f / 64.f) },
        { 1.f, -1.f, 1.f / 64.f - BlurScales.z * (1.f / 64.f),
          BlurScales.z * (1.f / 64.f) + (1.f + 1.f / 64.f) },
        { 1.f, -1.f, 1.f / 64.f - BlurScales.z * (1.f / 64.f),
          (1.f + 1.f / 64.f) - BlurScales.z * (1.f / 64.f) },
        { 1.f, -1.f, BlurScales.w * 0.f + 1.f / 32.f,
          BlurScales.w * (1.f / 32.f) + (1.f + 1.f / 32.f) },
        { 1.f, -1.f, BlurScales.w * 0.f + 1.f / 32.f,
          (1.f + 1.f / 32.f) - BlurScales.w * (1.f / 32.f) },
        { 1.f, -1.f, 1.f / 32.f - BlurScales.w * (1.f / 32.f),
          BlurScales.w * 0.f + (1.f + 1.f / 32.f) },
        { 1.f, -1.f, BlurScales.w * (1.f / 32.f) + 1.f / 32.f,
          BlurScales.w * 0.f + (1.f + 1.f / 32.f) }
    };
    RenDev->SetVertexShaderConstants(0x66, Offsets[0], 16);
    RenDev->SetPixelShaderConstants(0, &BlurWeights.x, 1);
    SetTargets(RenDev->BlurSurfaces2[0], 0);
    RenDev->SetVertexShader3(12, 5);
    RenDev->SetPlainPixelShader3(10);
    RenDev->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 4, 0, 2);

    // The frame, its glow and the luminance together give the screen.
    SetTargets(RenDev->DefaultTarget, RenDev->DefaultDepth);
    RenDev->BackBuffer = RenDev->DefaultTarget;
    RenDev->DepthBuffer = RenDev->DefaultDepth;
    RenDev->SetTexture(0, RenDev->HdrScene);
    RenDev->SetTexture(1, RenDev->BlurTextures2[0]);
    SetVertexVector(RenDev, 0x66, *GetQuadTransform(&Transform, Desc.Width, Desc.Height, 0, 0));
    SetVertexVector(RenDev, 0x67, *GetQuadTransform(&Transform, 256, 256, 0, 0));
    RenDev->SetPlainPixelShader3(15);
    RenDev->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 4, 0, 2);
    RenDev->SetTexture(0, 0);
    RenDev->SetTexture(1, 0);
    RenDev->SetTexture(2, 0);
    RenDev->SetTexture(3, 0);
    RenDev->SetTexture(4, 0);
    RenDev->SetTexture(5, 0);
    RenDev->SetRenderState(D3DSI_ZEnable, 1);
    RenDev->SetRenderState(D3DSI_StencilEnable, 1);
    RenDev->SetSamplerState(0, D3DSI_AddressU, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(0, D3DSI_AddressV, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(1, D3DSI_AddressU, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(1, D3DSI_AddressV, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(2, D3DSI_AddressU, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(2, D3DSI_AddressV, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(0, D3DSI_MinFilter, D3DTEXF_LINEAR);
    RenDev->SetSamplerState(0, D3DSI_MagFilter, D3DTEXF_LINEAR);
    RenDev->SetSamplerState(5, D3DSI_MinFilter, D3DTEXF_LINEAR);
    RenDev->SetSamplerState(5, D3DSI_MagFilter, D3DTEXF_LINEAR);
    SetViewport(GUnk_11230370, GUnk_1123036c, Viewport->SizeX, Viewport->SizeY);
    RenDev->Device->StretchRect(RenDev->BlurSurfaces[3], 0, RenDev->unk_4c10, 0, D3DTEXF_NONE);
    SetTargets(RenDev->DefaultTarget, RenDev->HdrDepth);
}

// FD3DToneMapper::ToneMap2: does the same with the frame in two scene textures. The shaders are
// of model 2. The name is invented.
void FD3DToneMapper::ToneMap2(bool Blend, bool NightVision, bool Reset)
{
    if (!unk_4b0)
        return;
    RenDev->Device->SetRenderTarget(1, 0);
    unk_4b0 = false;

    ALevelInfo *Level = Viewport->Actor->Level;
    FToneMapping Settings;
    GetToneMapping(&Settings.AdaptationTime, Level, NightVision);

    RenDev->SetQuadStreams();
    RenDev->SetRenderState(D3DSI_CullMode, D3DCULL_NONE);
    RenDev->SetRenderState(D3DSI_ZEnable, 0);
    RenDev->SetRenderState(D3DSI_StencilEnable, 0);
    RenDev->SetSamplerState(0, D3DSI_AddressU, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(0, D3DSI_AddressV, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(1, D3DSI_AddressU, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(1, D3DSI_AddressV, D3DTADDRESS_CLAMP);
    RenDev->SetVertexShader(47, 5);

    D3DSURFACE_DESC Desc;
    RenDev->SceneTexture->GetLevelDesc(0, &Desc);
    RenDev->SetTexture(0, RenDev->SceneTexture);
    RenDev->SetTexture(1, RenDev->SceneTexture2);
    RenDev->SetSamplerState(0, D3DSI_MinFilter, D3DTEXF_POINT);
    RenDev->SetSamplerState(0, D3DSI_MagFilter, D3DTEXF_POINT);
    RenDev->SetSamplerState(1, D3DSI_MinFilter, D3DTEXF_POINT);
    RenDev->SetSamplerState(1, D3DSI_MagFilter, D3DTEXF_POINT);

    FLOAT GlowValues[2][4] = {
        { 4.f, Level->HDR_GlowStart, Settings.GlowStrength, Settings.GlowOffset },
        { Settings.BrightnessMax, Settings.BrightnessMin, Settings.LogScale, Settings.LogOffset }
    };
    FLOAT LuminanceWeights[4] = { 0.3f, 0.59f, 0.11f, 0.f };
    D3DXVECTOR4 Transform;
    RenDev->SetPixelShaderConstants(0, GlowValues[0], 2);
    RenDev->SetPixelShaderConstants(2, LuminanceWeights, 1);

    // The samples of the glow: four side by side, then four one below the other.
    FLOAT GlowOffsets[2][4][4] = {
        {
            { 1.f, -1.f, -1.f / 800.f, 1.f + 0.5f / 600.f },
            { 1.f, -1.f, -0.5f / 800.f, 1.f + 0.5f / 600.f },
            { 1.f, -1.f, 0.5f / 800.f, 1.f + 0.5f / 600.f },
            { 1.f, -1.f, 1.f / 800.f, 1.f + 0.5f / 600.f }
        }, {
            { 1.f, -1.f, 0.5f / 256.f, 1.f - 2.f / 600.f },
            { 1.f, -1.f, 0.5f / 256.f, 1.f - 1.f / 600.f },
            { 1.f, -1.f, 0.5f / 256.f, 1.f + 1.f / 600.f },
            { 1.f, -1.f, 0.5f / 256.f, 1.f + 2.f / 600.f }
        }
    };
    if (Blend) {
        RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 1);
        RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_ONE);
        RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_ONE);
        RenDev->SetRenderState(D3DSI_SeparateAlphaBlendEnable, 1);
        RenDev->SetRenderState(D3DSI_SrcBlendAlpha, D3DBLEND_ONE);
        RenDev->SetRenderState(D3DSI_DestBlendAlpha, D3DBLEND_ZERO);
    }
    SetVertexVector(RenDev, 20, *GetQuadTransform(&Transform, Desc.Width, Desc.Height, 0, 0));
    SetTargets(RenDev->SceneCopySurface, 0);
    RenDev->SetPixelShaderFamily(22);
    RenDev->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 4, 0, 2);
    RenDev->SetSamplerState(0, D3DSI_MinFilter, D3DTEXF_LINEAR);
    RenDev->SetSamplerState(0, D3DSI_MagFilter, D3DTEXF_LINEAR);
    RenDev->SetSamplerState(1, D3DSI_MinFilter, D3DTEXF_LINEAR);
    RenDev->SetSamplerState(1, D3DSI_MagFilter, D3DTEXF_LINEAR);
    if (Blend) {
        RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 0);
        RenDev->SetRenderState(D3DSI_SeparateAlphaBlendEnable, 0);
    }

    // The glow: the frame becomes narrower, then lower.
    RenDev->SetVertexShaderConstants(20, GlowOffsets[0][0], 4);
    SetTargets(RenDev->unk_4c00, 0);
    RenDev->SetTexture(0, RenDev->SceneCopy);
    RenDev->SetTexture(1, RenDev->SceneCopy);
    RenDev->SetTexture(2, RenDev->SceneCopy);
    RenDev->SetTexture(3, RenDev->SceneCopy);
    RenDev->SetPlainPixelShader(1);
    RenDev->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 4, 0, 2);
    RenDev->SetVertexShaderConstants(20, GlowOffsets[1][0], 4);
    SetTargets(RenDev->unk_4d4d ? RenDev->BlurSurfaces2[0] : RenDev->BlurSurfaces[0], 0);
    RenDev->SetPlainPixelShader(1);
    RenDev->SetTexture(0, RenDev->unk_4bfc);
    RenDev->SetTexture(1, RenDev->unk_4bfc);
    RenDev->SetTexture(2, RenDev->unk_4bfc);
    RenDev->SetTexture(3, RenDev->unk_4bfc);
    RenDev->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 4, 0, 2);
    if (RenDev->unk_4d4d) {
        SetTargets(RenDev->BlurSurfaces[0], 0);
        RenDev->SetTexture(0, RenDev->BlurTextures2[0]);
        SetVertexVector(RenDev, 20, *GetQuadTransform(&Transform, 256, 256, 0, 0));
        RenDev->SetPixelShaderFamily(23);
        RenDev->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 4, 0, 2);
    }
    ReduceScene(0, 0, 2, 2, 0, 0, true);
    if (RenDev->unk_4d4d) {
        FD3DReduction Steps[4] = {
            { RenDev->LuminanceSurfaces[0], 8,
              RenDev->BlurTextures[4], 8.f, 8.f, 1.f, 1.f, 0.f, 0.f },
            { RenDev->LuminanceSurfaces[1], 4,
              RenDev->LuminanceTextures[0], 4.f, 4.f, 1.f, 1.f, 0.f, 0.f },
            { RenDev->LuminanceSurfaces[2], 2,
              RenDev->LuminanceTextures[1], 2.f, 2.f, 1.f, 1.f, 0.f, 0.f },
            { RenDev->LuminanceSurfaces[4], 1,
              RenDev->LuminanceTextures[2], 1.f, 1.f, 1.f, 1.f, 0.f, 0.f }
        };
        Reduce(16, 16, Steps, 4, 3, 1, 0, 0, false);
    }
    RenDev->SetSamplerState(0, D3DSI_AddressU, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(0, D3DSI_AddressV, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(1, D3DSI_AddressU, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(1, D3DSI_AddressV, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(2, D3DSI_AddressU, D3DTADDRESS_CLAMP);
    RenDev->SetSamplerState(2, D3DSI_AddressV, D3DTADDRESS_CLAMP);
    RenDev->SetRenderState(D3DSI_ZEnable, 0);
    RenDev->SetVertexShader(47, 5);

    // The eye gets used to the luminance of the frame.
    if (RenDev->unk_4d4d) {
        static DWORD LastCycles = appCycles();      // 0x11230418
        static INT PassesLeft = 0;                  // 0x11230414
        // How much of the last luminance goes: 1 takes the new one as it is.
        static FLOAT AdaptationRate = 1.f;          // 0x111c3154
        bool Update = Reset || PassesLeft == 0;
        if (Update) {
            DWORD Cycles = appCycles();
            DOUBLE Rate = (Cycles - LastCycles) * GSecondsPerCycle / Settings.AdaptationTime;
            AdaptationRate = Rate < 1.0 ? Rate : 1.0;
            LastCycles = Cycles;
            PassesLeft = RenDev->NumTargetSets - 1;
        } else {
            PassesLeft--;
        }
        SetTargets(RenDev->LuminanceSurfaces[3], 0);
        RenDev->SetTexture(0, RenDev->LuminanceTextures[4]);
        SetVertexVector(RenDev, 20, D3DXVECTOR4(1.f, -1.f, 0.f, 1.f));
        RenDev->SetPixelShaderFamily(17);
        SetPixelVector(RenDev, 0, D3DXVECTOR4(Settings.InverseLogScale, Settings.InverseLogOffset,
                                              Settings.NormalEnd, AdaptationRate));
        RenDev->SetPixelShaderConstants(1, Settings.DarkCurve, 1);
        RenDev->SetPixelShaderConstants(2, Settings.BrightCurve, 1);
        SetPixelVector(RenDev, 3, D3DXVECTOR4(Settings.BrightnessMax, 0.f, 0.f, 0.f));
        RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 1);
        RenDev->SetRenderState(D3DSI_SrcBlend, D3DBLEND_SRCALPHA);
        RenDev->SetRenderState(D3DSI_DestBlend, D3DBLEND_INVSRCALPHA);
        RenDev->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 4, 0, 2);
        RenDev->SetRenderState(D3DSI_AlphaBlendEnable, 0);
    }

    // The glow spreads.
    static D3DXVECTOR4 BlurScales(0.35f, 0.4f, 0.8f, 1.f);          // 0x11230404
    static D3DXVECTOR4 BlurWeights(0.2f, 0.3f, 0.3f, 0.3f);         // 0x112303f4
    FLOAT SmallOffsets[8][4] = {
        { 1.f, -1.f, BlurScales.x * (1.f / 256.f) + 1.f / 256.f,
          BlurScales.x * (1.f / 256.f) + (1.f + 1.f / 256.f) },
        { 1.f, -1.f, BlurScales.x * (1.f / 256.f) + 1.f / 256.f,
          BlurScales.x * (-1.f / 256.f) + (1.f + 1.f / 256.f) },
        { 1.f, -1.f, BlurScales.x * (-1.f / 256.f) + 1.f / 256.f,
          BlurScales.x * (1.f / 256.f) + (1.f + 1.f / 256.f) },
        { 1.f, -1.f, BlurScales.x * (-1.f / 256.f) + 1.f / 256.f,
          BlurScales.x * (-1.f / 256.f) + (1.f + 1.f / 256.f) },
        { 1.f, -1.f, BlurScales.y * 0.f + 1.f / 128.f,
          BlurScales.y * (1.f / 128.f) + (1.f + 1.f / 128.f) },
        { 1.f, -1.f, BlurScales.y * (1.f / 128.f) + 1.f / 128.f,
          BlurScales.y * 0.f + (1.f + 1.f / 128.f) },
        { 1.f, -1.f, BlurScales.y * (-1.f / 128.f) + 1.f / 128.f,
          BlurScales.y * 0.f + (1.f + 1.f / 128.f) },
        { 1.f, -1.f, BlurScales.y * 0.f + 1.f / 128.f,
          BlurScales.y * (-1.f / 128.f) + (1.f + 1.f / 128.f) }
    };
    FLOAT LargeOffsets[9][4] = {
        { 1.f, -1.f, BlurScales.z * (1.f / 64.f) + 1.f / 64.f,
          BlurScales.z * (1.f / 64.f) + (1.f + 1.f / 64.f) },
        { 1.f, -1.f, BlurScales.z * (1.f / 64.f) + 1.f / 64.f,
          BlurScales.z * (-1.f / 64.f) + (1.f + 1.f / 64.f) },
        { 1.f, -1.f, BlurScales.z * (-1.f / 64.f) + 1.f / 64.f,
          BlurScales.z * (1.f / 64.f) + (1.f + 1.f / 64.f) },
        { 1.f, -1.f, BlurScales.z * (-1.f / 64.f) + 1.f / 64.f,
          BlurScales.z * (-1.f / 64.f) + (1.f + 1.f / 64.f) },
        { 1.f, -1.f, BlurScales.w * 0.f + 1.f / 32.f,
          BlurScales.w * (1.f / 32.f) + (1.f + 1.f / 32.f) },
        { 1.f, -1.f, BlurScales.w * 0.f + 1.f / 32.f,
          BlurScales.w * (-1.f / 32.f) + (1.f + 1.f / 32.f) },
        { 1.f, -1.f, BlurScales.w * (-1.f / 32.f) + 1.f / 32.f,
          BlurScales.w * 0.f + (1.f + 1.f / 32.f) },
        { 1.f, -1.f, BlurScales.w * (1.f / 32.f) + 1.f / 32.f,
          BlurScales.w * 0.f + (1.f + 1.f / 32.f) },
        { 1.f, -1.f, 0.f, 1.f }
    };
    RenDev->SetPixelShaderConstants(0, &BlurWeights.x, 1);
    RenDev->SetTexture(1, RenDev->BlurTextures[0]);
    RenDev->SetTexture(2, RenDev->BlurTextures[1]);
    RenDev->SetVertexShaderConstants(0x66, SmallOffsets[0], 8);
    SetTargets(RenDev->BlurSurfaces2[0], 0);
    RenDev->SetVertexShader2(10, 5);
    RenDev->SetPixelShaderFamily(20);
    RenDev->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 4, 0, 2);
    RenDev->SetTexture(0, RenDev->BlurTextures2[0]);
    RenDev->SetTexture(1, RenDev->BlurTextures[2]);
    RenDev->SetTexture(2, RenDev->BlurTextures[3]);
    RenDev->SetVertexShaderConstants(0x66, LargeOffsets[0], 9);
    SetTargets(RenDev->BlurSurfaces[0], 0);
    RenDev->SetVertexShader2(10, 5);
    RenDev->SetPixelShaderFamily(21);
    RenDev->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 4, 0, 2);

    // The frame, its glow and the luminance together give the screen.
    SetTargets(RenDev->DefaultTarget, RenDev->DefaultDepth);
    RenDev->BackBuffer = RenDev->DefaultTarget;
    RenDev->DepthBuffer = RenDev->DefaultDepth;
    RenDev->SetSamplerState(0, D3DSI_MinFilter, D3DTEXF_POINT);
    RenDev->SetSamplerState(0, D3DSI_MagFilter, D3DTEXF_POINT);
    RenDev->SetTexture(0, RenDev->SceneTexture);
    RenDev->SetTexture(1, RenDev->BlurTextures[0]);
    RenDev->SetTexture(5, RenDev->LuminanceTextures[3]);
    SetVertexVector(RenDev, 0x66, *GetQuadTransform(&Transform, Desc.Width, Desc.Height, 0, 0));
    SetVertexVector(RenDev, 0x67, *GetQuadTransform(&Transform, 256, 256, 0, 0));
    if (RenDev->unk_4d4d)
        RenDev->SetPixelShaderFamily(25);
    else
        RenDev->SetPixelShaderFamily(24);
    RenDev->DrawIndexedPrimitive(D3DPT_TRIANGLELIST, 0, 4, 0, 2);
    RenDev->SetTexture(0, 0);
    RenDev->SetTexture(1, 0);
    RenDev->SetTexture(2, 0);
    RenDev->SetTexture(3, 0);
    RenDev->SetTexture(4, 0);
    RenDev->SetTexture(5, 0);
    RenDev->SetRenderState(D3DSI_ZEnable, 1);
    RenDev->SetRenderState(D3DSI_StencilEnable, 1);
    RenDev->SetSamplerState(0, D3DSI_AddressU, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(0, D3DSI_AddressV, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(1, D3DSI_AddressU, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(1, D3DSI_AddressV, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(2, D3DSI_AddressU, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(2, D3DSI_AddressV, D3DTADDRESS_WRAP);
    RenDev->SetSamplerState(0, D3DSI_MinFilter, D3DTEXF_LINEAR);
    RenDev->SetSamplerState(0, D3DSI_MagFilter, D3DTEXF_LINEAR);
    SetViewport(GUnk_11230370, GUnk_1123036c, Viewport->SizeX, Viewport->SizeY);
    RenDev->Device->StretchRect(RenDev->BlurSurfaces[3], 0, RenDev->unk_4c10, 0, D3DTEXF_NONE);
    SetTargets(RenDev->DefaultTarget, RenDev->HdrDepth);
}
