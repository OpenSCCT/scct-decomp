// FD3DDeferredState::Commit (RVA 0x6c1d0), D3DDrv render-state cache.
// The device vtable offsets match IDirect3DDevice8 (SetRenderState 0xc8,
// SetTransform 0x94, SetTexture 0xf4, SetTextureStageState 0xfc ...), so the
// names below follow the Direct3D 8 API and UE2's D3DDrv FD3DDeferredState.

#include "../build.h"
#include "../lib/directx/d3d8_device.h"
#include "../../unreal_types.h"

typedef unsigned int UINT;

extern "C" int __cdecl memcmp(const void *, const void *, unsigned int);
#pragma intrinsic(memcmp)

// Only the members this function reads; offsets from the retail code.
class UD3DRenderDevice
{
public:
    char unk_0[0x5c];
    INT UseStencil;                     // 0x5c
    char unk_60[0x41d0 - 0x60];
    INT NumTextureStages;               // 0x41d0
    INT NumTextures;                    // 0x41d4
    INT unk_41d8;
    INT MaxLights;                      // 0x41dc
    char unk_41e0[0x41f8 - 0x41e0];
    INT MaxStreams;                     // 0x41f8
    char unk_41fc[0x46a4 - 0x41fc];
    IDirect3DDevice8 *Direct3DDevice8;  // 0x46a4
};

struct FD3DStageState
{
    DWORD ColorOp, ColorArg1, ColorArg2, AlphaOp, AlphaArg1, AlphaArg2;
    DWORD TexCoordIndex, AddressU, AddressV, TextureTransformFlags;
    DWORD AddressW, ColorArg0, MipMapLODBias;
};

struct FD3DStreamState
{
    IDirect3DVertexBuffer8 *StreamData;
    UINT StreamStride;
};

struct FD3DInternalState
{
    DWORD FillMode, ZWriteEnable, AlphaTestEnable, SrcBlend, DestBlend;
    DWORD CullMode, ZFunc, AlphaRef, AlphaBlendEnable, FogEnable;
    DWORD FogColor, FogStart, FogEnd, ZBias;
    DWORD StencilFail, StencilZFail, StencilPass, StencilFunc, StencilRef;
    DWORD StencilMask, StencilWriteMask, TextureFactor, Lighting, Ambient, ColorVertex;
    FD3DStageState Stages[8];
    D3DMATRIX Matrices[11];
    DWORD MatricesChanged;
    DWORD VertexShader;
    DWORD PixelShader;
    FD3DStreamState Streams[16];
    IDirect3DIndexBuffer8 *IndexBuffer;
    UINT IndexBufferBase;
    IDirect3DBaseTexture8 *Textures[8];
    D3DLIGHT8 Lights[8];
    INT LightsEnabled[8];
};

inline INT Min(INT A, INT B) { return A < B ? A : B; }

class FD3DDeferredState
{
public:
    UD3DRenderDevice *RenDev;
    FD3DInternalState WantedState;
    FD3DInternalState HardwareState;
    INT PixelShaderConstantsDirty;
    float PixelShaderConstants[4];

    void Commit();
};

#define COMMIT_RENDER_STATE(Member, State) \
    if (WantedState.Member != HardwareState.Member) \
    { \
        RenDev->Direct3DDevice8->SetRenderState(State, WantedState.Member); \
        HardwareState.Member = WantedState.Member; \
    }

#define COMMIT_STAGE_STATE(Member, State) \
    if (WantedState.Stages[StageIndex].Member != HardwareState.Stages[StageIndex].Member) \
    { \
        RenDev->Direct3DDevice8->SetTextureStageState(StageIndex, State, WantedState.Stages[StageIndex].Member); \
        HardwareState.Stages[StageIndex].Member = WantedState.Stages[StageIndex].Member; \
    }

#define COMMIT_TRANSFORM(Bit, Index, State) \
    if ((WantedState.MatricesChanged & Bit) && memcmp(&WantedState.Matrices[Index], &HardwareState.Matrices[Index], sizeof(D3DMATRIX)) != 0) \
    { \
        RenDev->Direct3DDevice8->SetTransform(State, &WantedState.Matrices[Index]); \
        HardwareState.Matrices[Index] = WantedState.Matrices[Index]; \
    }

void FD3DDeferredState::Commit()
{
    COMMIT_RENDER_STATE(FillMode, D3DRS_FILLMODE);
    COMMIT_RENDER_STATE(ZWriteEnable, D3DRS_ZWRITEENABLE);
    COMMIT_RENDER_STATE(AlphaTestEnable, D3DRS_ALPHATESTENABLE);
    COMMIT_RENDER_STATE(SrcBlend, D3DRS_SRCBLEND);
    COMMIT_RENDER_STATE(DestBlend, D3DRS_DESTBLEND);
    COMMIT_RENDER_STATE(CullMode, D3DRS_CULLMODE);
    COMMIT_RENDER_STATE(ZFunc, D3DRS_ZFUNC);
    COMMIT_RENDER_STATE(AlphaRef, D3DRS_ALPHAREF);
    COMMIT_RENDER_STATE(AlphaBlendEnable, D3DRS_ALPHABLENDENABLE);
    COMMIT_RENDER_STATE(FogEnable, D3DRS_FOGENABLE);
    if (WantedState.FogEnable)
    {
        COMMIT_RENDER_STATE(FogColor, D3DRS_FOGCOLOR);
        COMMIT_RENDER_STATE(FogStart, D3DRS_FOGSTART);
        COMMIT_RENDER_STATE(FogEnd, D3DRS_FOGEND);
    }
    else
    {
        WantedState.FogColor = HardwareState.FogColor;
        WantedState.FogStart = HardwareState.FogStart;
        WantedState.FogEnd = HardwareState.FogEnd;
    }
    COMMIT_RENDER_STATE(ZBias, D3DRS_ZBIAS);
    if (RenDev->UseStencil)
    {
        COMMIT_RENDER_STATE(StencilFail, D3DRS_STENCILFAIL);
        COMMIT_RENDER_STATE(StencilZFail, D3DRS_STENCILZFAIL);
        COMMIT_RENDER_STATE(StencilPass, D3DRS_STENCILPASS);
        COMMIT_RENDER_STATE(StencilFunc, D3DRS_STENCILFUNC);
        COMMIT_RENDER_STATE(StencilRef, D3DRS_STENCILREF);
        COMMIT_RENDER_STATE(StencilMask, D3DRS_STENCILMASK);
        COMMIT_RENDER_STATE(StencilWriteMask, D3DRS_STENCILWRITEMASK);
    }
    COMMIT_RENDER_STATE(TextureFactor, D3DRS_TEXTUREFACTOR);
    COMMIT_RENDER_STATE(Lighting, D3DRS_LIGHTING);
    COMMIT_RENDER_STATE(Ambient, D3DRS_AMBIENT);
    COMMIT_RENDER_STATE(ColorVertex, D3DRS_COLORVERTEX);

    for (INT StageIndex = 0; StageIndex < RenDev->NumTextureStages; StageIndex++)
    {
        COMMIT_STAGE_STATE(ColorOp, D3DTSS_COLOROP);
        if (WantedState.Stages[StageIndex].ColorOp == 1) // D3DTOP_DISABLE
            break;
        COMMIT_STAGE_STATE(ColorArg1, D3DTSS_COLORARG1);
        COMMIT_STAGE_STATE(ColorArg2, D3DTSS_COLORARG2);
        COMMIT_STAGE_STATE(AlphaOp, D3DTSS_ALPHAOP);
        COMMIT_STAGE_STATE(AlphaArg1, D3DTSS_ALPHAARG1);
        COMMIT_STAGE_STATE(AlphaArg2, D3DTSS_ALPHAARG2);
        COMMIT_STAGE_STATE(TexCoordIndex, D3DTSS_TEXCOORDINDEX);
        COMMIT_STAGE_STATE(AddressU, D3DTSS_ADDRESSU);
        COMMIT_STAGE_STATE(AddressV, D3DTSS_ADDRESSV);
        COMMIT_STAGE_STATE(TextureTransformFlags, D3DTSS_TEXTURETRANSFORMFLAGS);
        COMMIT_STAGE_STATE(AddressW, D3DTSS_ADDRESSW);
        COMMIT_STAGE_STATE(ColorArg0, D3DTSS_COLORARG0);
        COMMIT_STAGE_STATE(MipMapLODBias, D3DTSS_MIPMAPLODBIAS);
    }

    COMMIT_TRANSFORM(0x001, 0, D3DTS_TEXTURE0);
    COMMIT_TRANSFORM(0x002, 1, D3DTS_TEXTURE1);
    COMMIT_TRANSFORM(0x004, 2, D3DTS_TEXTURE2);
    COMMIT_TRANSFORM(0x008, 3, D3DTS_TEXTURE3);
    COMMIT_TRANSFORM(0x010, 4, D3DTS_TEXTURE4);
    COMMIT_TRANSFORM(0x100, 8, D3DTS_VIEW);
    COMMIT_TRANSFORM(0x200, 9, D3DTS_PROJECTION);
    COMMIT_TRANSFORM(0x400, 10, D3DTS_WORLD);

    for (INT TextureIndex = 0; TextureIndex < RenDev->NumTextures; TextureIndex++)
    {
        if (WantedState.Textures[TextureIndex] != HardwareState.Textures[TextureIndex])
        {
            RenDev->Direct3DDevice8->SetTexture(TextureIndex, WantedState.Textures[TextureIndex]);
            HardwareState.Textures[TextureIndex] = WantedState.Textures[TextureIndex];
        }
    }

    for (INT LightIndex = 0; LightIndex < Min(RenDev->MaxLights, 8); LightIndex++)
    {
        if (WantedState.LightsEnabled[LightIndex])
            RenDev->Direct3DDevice8->SetLight(LightIndex, &WantedState.Lights[LightIndex]);
        if (WantedState.LightsEnabled[LightIndex] != HardwareState.LightsEnabled[LightIndex])
        {
            RenDev->Direct3DDevice8->LightEnable(LightIndex, WantedState.LightsEnabled[LightIndex]);
            HardwareState.LightsEnabled[LightIndex] = WantedState.LightsEnabled[LightIndex];
        }
    }

    if (WantedState.VertexShader != HardwareState.VertexShader)
    {
        RenDev->Direct3DDevice8->SetVertexShader(WantedState.VertexShader);
        HardwareState.VertexShader = WantedState.VertexShader;
    }

    for (INT StreamIndex = 0; StreamIndex < Min(RenDev->MaxStreams, 16); StreamIndex++)
    {
        if (WantedState.Streams[StreamIndex].StreamData != HardwareState.Streams[StreamIndex].StreamData
         || WantedState.Streams[StreamIndex].StreamStride != HardwareState.Streams[StreamIndex].StreamStride)
        {
            RenDev->Direct3DDevice8->SetStreamSource(StreamIndex, WantedState.Streams[StreamIndex].StreamData, WantedState.Streams[StreamIndex].StreamStride);
            HardwareState.Streams[StreamIndex].StreamData = WantedState.Streams[StreamIndex].StreamData;
            HardwareState.Streams[StreamIndex].StreamStride = WantedState.Streams[StreamIndex].StreamStride;
        }
    }

    if (WantedState.PixelShader != HardwareState.PixelShader)
    {
        RenDev->Direct3DDevice8->SetPixelShader(WantedState.PixelShader);
        HardwareState.PixelShader = WantedState.PixelShader;
    }

    if (PixelShaderConstantsDirty && WantedState.PixelShader)
    {
        RenDev->Direct3DDevice8->SetPixelShaderConstant(0, PixelShaderConstants, 1);
        PixelShaderConstantsDirty = 0;
    }

    if (WantedState.IndexBuffer != HardwareState.IndexBuffer
     || WantedState.IndexBufferBase != HardwareState.IndexBufferBase)
    {
        RenDev->Direct3DDevice8->SetIndices(WantedState.IndexBuffer, WantedState.IndexBufferBase);
        HardwareState.IndexBuffer = WantedState.IndexBuffer;
        HardwareState.IndexBufferBase = WantedState.IndexBufferBase;
    }

    WantedState.MatricesChanged = 0;
}

// Scaffolding for the link, not part of the unit.
void Driver_6c1d0(FD3DDeferredState *State)
{
    State->Commit();
}
