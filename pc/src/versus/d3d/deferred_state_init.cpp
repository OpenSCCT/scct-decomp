// deferred_state_init.cpp -- FD3DDeferredState::Init (RVA 0x6b7f0)
//
// Puts the Direct3D 8 device into a known state and records that state as both the hardware
// state and the wanted state of the render-state cache that FD3DDeferredState::Commit
// (RVA 0x6c1d0, d3d/deferred_state_commit.cpp) flushes. The device vtable offsets are those of
// IDirect3DDevice8 (SetTransform 0x94, SetRenderState 0xc8, SetTexture 0xf4,
// SetTextureStageState 0xfc, SetVertexShader 0x130, SetStreamSource 0x14c, SetIndices 0x154),
// and the state numbers are the Direct3D 8 D3DRS_, D3DTSS_ and D3DTS_ ordinals. The class and
// member names follow d3d/deferred_state_commit.cpp; "Init" is this lane's name for the function.
#include "../build.h"
#include "../math/core_math.h"
#include "../math/identity_matrix.h"
#include "../lib/directx/d3d8_device.h"

typedef unsigned int UINT;

#include "../core/app_memzero.h"

void appMemcpy(void *Dest, const void *Src, INT Count);

// Only the members this function reads; offsets from the retail code.
class UD3DRenderDevice
{
public:
    char unk_0[0x5c];
    INT UseStencil;                     // 0x5c
    char unk_60[0x4130 - 0x60];
    FLOAT unk_4130;                     // 0x4130, converted to an integer for D3DTSS_MIPMAPLODBIAS
    char unk_4134[0x41d0 - 0x4134];
    DWORD NumTextureStages;             // 0x41d0
    char unk_41d4[0x41f8 - 0x41d4];
    INT MaxStreams;                     // 0x41f8
    char unk_41fc[0x4658 - 0x41fc];
    DWORD unk_4658;                     // 0x4658, the texture address mode of every stage
    char unk_465c[0x46a4 - 0x465c];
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
    void *StreamData;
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
    void *IndexBuffer;
    UINT IndexBufferBase;
    IDirect3DBaseTexture8 *Textures[8];
    D3DLIGHT8 Lights[8];
    INT LightsEnabled[8];
};

inline INT Min(INT A, INT B) { return A < B ? A : B; }

struct FD3DDeferredState
{
    UD3DRenderDevice *RenDev;
    FD3DInternalState WantedState;
    FD3DInternalState HardwareState;
    INT PixelShaderConstantsDirty;
    FLOAT PixelShaderConstants[4];

    void Init(UD3DRenderDevice *InRenDev);
};

#define INIT_RENDER_STATE(Member, State, Value) \
    RenDev->Direct3DDevice8->SetRenderState(State, Value); \
    HardwareState.Member = Value;

#define INIT_STAGE_STATE(Member, State, Value) \
    RenDev->Direct3DDevice8->SetTextureStageState(StageIndex, State, Value); \
    HardwareState.Stages[StageIndex].Member = Value;

#define INIT_TRANSFORM(Index, State) \
    RenDev->Direct3DDevice8->SetTransform(State, (D3DMATRIX *)&GIdentityMatrix); \
    appMemcpy(&HardwareState.Matrices[Index], &GIdentityMatrix, sizeof(D3DMATRIX));

// FD3DDeferredState::Init
void FD3DDeferredState::Init(UD3DRenderDevice *InRenDev)
{
    RenDev = InRenDev;

    FLOAT Zero = 0.0f;

    INIT_RENDER_STATE(FillMode, D3DRS_FILLMODE, 3);
    INIT_RENDER_STATE(ZWriteEnable, D3DRS_ZWRITEENABLE, 1);
    INIT_RENDER_STATE(AlphaTestEnable, D3DRS_ALPHATESTENABLE, 0);
    INIT_RENDER_STATE(SrcBlend, D3DRS_SRCBLEND, 2);
    INIT_RENDER_STATE(DestBlend, D3DRS_DESTBLEND, 1);
    INIT_RENDER_STATE(CullMode, D3DRS_CULLMODE, 1);
    INIT_RENDER_STATE(ZFunc, D3DRS_ZFUNC, 4);
    INIT_RENDER_STATE(AlphaRef, D3DRS_ALPHAREF, 0);
    RenDev->Direct3DDevice8->SetRenderState(D3DRS_ALPHAFUNC, 5);     // D3DRS_ALPHAFUNC, D3DCMP_GREATER
    INIT_RENDER_STATE(AlphaBlendEnable, D3DRS_ALPHABLENDENABLE, 0);
    INIT_RENDER_STATE(FogEnable, D3DRS_FOGENABLE, 0);
    INIT_RENDER_STATE(FogColor, D3DRS_FOGCOLOR, 0);
    INIT_RENDER_STATE(FogStart, D3DRS_FOGSTART, *(DWORD *)&Zero);
    INIT_RENDER_STATE(FogEnd, D3DRS_FOGEND, *(DWORD *)&Zero);
    INIT_RENDER_STATE(ZBias, D3DRS_ZBIAS, 0);
    RenDev->Direct3DDevice8->SetRenderState(D3DRS_STENCILENABLE, RenDev->UseStencil);    // D3DRS_STENCILENABLE
    INIT_RENDER_STATE(StencilFail, D3DRS_STENCILFAIL, 1);
    INIT_RENDER_STATE(StencilZFail, D3DRS_STENCILZFAIL, 1);
    INIT_RENDER_STATE(StencilPass, D3DRS_STENCILPASS, 1);
    INIT_RENDER_STATE(StencilFunc, D3DRS_STENCILFUNC, 8);
    INIT_RENDER_STATE(StencilRef, D3DRS_STENCILREF, 0);
    INIT_RENDER_STATE(StencilMask, D3DRS_STENCILMASK, 0xff);
    INIT_RENDER_STATE(StencilWriteMask, D3DRS_STENCILWRITEMASK, 0xff);
    INIT_RENDER_STATE(TextureFactor, D3DRS_TEXTUREFACTOR, 0);
    INIT_RENDER_STATE(Lighting, D3DRS_LIGHTING, 0);
    INIT_RENDER_STATE(Ambient, D3DRS_AMBIENT, 0);
    INIT_RENDER_STATE(ColorVertex, D3DRS_COLORVERTEX, 1);

    INIT_TRANSFORM(8, D3DTS_VIEW);
    INIT_TRANSFORM(9, D3DTS_PROJECTION);
    INIT_TRANSFORM(0, D3DTS_TEXTURE0);
    INIT_TRANSFORM(1, D3DTS_TEXTURE1);
    INIT_TRANSFORM(2, D3DTS_TEXTURE2);
    INIT_TRANSFORM(3, D3DTS_TEXTURE3);
    INIT_TRANSFORM(4, D3DTS_TEXTURE4);
    INIT_TRANSFORM(5, D3DTS_TEXTURE5);
    INIT_TRANSFORM(6, D3DTS_TEXTURE6);
    INIT_TRANSFORM(7, D3DTS_TEXTURE7);
    INIT_TRANSFORM(10, D3DTS_WORLD);

    for (DWORD StageIndex = 0; StageIndex < RenDev->NumTextureStages; StageIndex++)
    {
        INIT_STAGE_STATE(ColorOp, D3DTSS_COLOROP, 1);
        INIT_STAGE_STATE(ColorArg1, D3DTSS_COLORARG1, 2);
        INIT_STAGE_STATE(ColorArg2, D3DTSS_COLORARG2, 1);
        INIT_STAGE_STATE(AlphaOp, D3DTSS_ALPHAOP, 1);
        INIT_STAGE_STATE(AlphaArg1, D3DTSS_ALPHAARG1, 0);
        INIT_STAGE_STATE(AlphaArg2, D3DTSS_ALPHAARG2, 1);
        INIT_STAGE_STATE(TexCoordIndex, D3DTSS_TEXCOORDINDEX, 0);
        INIT_STAGE_STATE(AddressU, D3DTSS_ADDRESSU, RenDev->unk_4658);
        INIT_STAGE_STATE(AddressV, D3DTSS_ADDRESSV, RenDev->unk_4658);
        INIT_STAGE_STATE(TextureTransformFlags, D3DTSS_TEXTURETRANSFORMFLAGS, 0);
        INIT_STAGE_STATE(AddressW, D3DTSS_ADDRESSW, RenDev->unk_4658);
        INIT_STAGE_STATE(MipMapLODBias, D3DTSS_MIPMAPLODBIAS, (DWORD)RenDev->unk_4130);
        INIT_STAGE_STATE(ColorArg0, D3DTSS_COLORARG0, 1);
        RenDev->Direct3DDevice8->SetTexture(StageIndex, 0);
        HardwareState.Textures[StageIndex] = 0;
    }

    HardwareState.VertexShader = 2;     // D3DFVF_XYZ
    HardwareState.PixelShader = 0;
    RenDev->Direct3DDevice8->SetVertexShader(HardwareState.VertexShader);

    for (INT StreamIndex = 0; StreamIndex < Min(RenDev->MaxStreams, 16); StreamIndex++)
    {
        RenDev->Direct3DDevice8->SetStreamSource(StreamIndex, 0, 0);
        HardwareState.Streams[StreamIndex].StreamData = 0;
        HardwareState.Streams[StreamIndex].StreamStride = 0;
    }

    RenDev->Direct3DDevice8->SetIndices(0, 0);
    HardwareState.IndexBuffer = 0;
    HardwareState.IndexBufferBase = 0;

    for (INT LightIndex = 0; LightIndex < 8; LightIndex++)
    {
        appMemzero(&HardwareState.Lights[LightIndex], sizeof(D3DLIGHT8));
        appMemzero(&HardwareState.LightsEnabled[LightIndex], sizeof(INT));
    }

    PixelShaderConstantsDirty = 0;

    appMemcpy(&WantedState, &HardwareState, sizeof(FD3DInternalState));
}

// Scaffolding for the link, not part of the unit.
void Driver_6b7f0(FD3DDeferredState *State, UD3DRenderDevice *RenDev)
{
    State->Init(RenDev);
}
