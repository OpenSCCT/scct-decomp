// versus_d3d_deferred_state_init.cpp -- FD3DDeferredState::Init (RVA 0x6b7f0)
//
// Puts the Direct3D 8 device into a known state and records that state as both the hardware
// state and the wanted state of the render-state cache that FD3DDeferredState::Commit
// (RVA 0x6c1d0, versus_vd5_item_0034.cpp) flushes. The device vtable offsets are those of
// IDirect3DDevice8 (SetTransform 0x94, SetRenderState 0xc8, SetTexture 0xf4,
// SetTextureStageState 0xfc, SetVertexShader 0x130, SetStreamSource 0x14c, SetIndices 0x154),
// and the state numbers are the Direct3D 8 D3DRS_, D3DTSS_ and D3DTS_ ordinals. The class and
// member names follow versus_vd5_item_0034.cpp; "Init" is this lane's name for the function.
#include "versus_build.h"

typedef unsigned long DWORD;
typedef int INT;
typedef long HRESULT;
typedef unsigned int UINT;
typedef float FLOAT;

#include "versus_app_memzero.h"

void appMemcpy(void *Dest, const void *Src, INT Count);

struct D3DMATRIX { FLOAT m[4][4]; };
struct D3DLIGHT8 { DWORD Data[26]; };

struct FMatrix
{
    FLOAT M[4][4];
    static FMatrix Identity;
};

struct IDirect3DDevice8
{
    virtual HRESULT __stdcall Slot00() = 0; virtual HRESULT __stdcall Slot01() = 0;
    virtual HRESULT __stdcall Slot02() = 0; virtual HRESULT __stdcall Slot03() = 0;
    virtual HRESULT __stdcall Slot04() = 0; virtual HRESULT __stdcall Slot05() = 0;
    virtual HRESULT __stdcall Slot06() = 0; virtual HRESULT __stdcall Slot07() = 0;
    virtual HRESULT __stdcall Slot08() = 0; virtual HRESULT __stdcall Slot09() = 0;
    virtual HRESULT __stdcall Slot10() = 0; virtual HRESULT __stdcall Slot11() = 0;
    virtual HRESULT __stdcall Slot12() = 0; virtual HRESULT __stdcall Slot13() = 0;
    virtual HRESULT __stdcall Slot14() = 0; virtual HRESULT __stdcall Slot15() = 0;
    virtual HRESULT __stdcall Slot16() = 0; virtual HRESULT __stdcall Slot17() = 0;
    virtual HRESULT __stdcall Slot18() = 0; virtual HRESULT __stdcall Slot19() = 0;
    virtual HRESULT __stdcall Slot20() = 0; virtual HRESULT __stdcall Slot21() = 0;
    virtual HRESULT __stdcall Slot22() = 0; virtual HRESULT __stdcall Slot23() = 0;
    virtual HRESULT __stdcall Slot24() = 0; virtual HRESULT __stdcall Slot25() = 0;
    virtual HRESULT __stdcall Slot26() = 0; virtual HRESULT __stdcall Slot27() = 0;
    virtual HRESULT __stdcall Slot28() = 0; virtual HRESULT __stdcall Slot29() = 0;
    virtual HRESULT __stdcall Slot30() = 0; virtual HRESULT __stdcall Slot31() = 0;
    virtual HRESULT __stdcall Slot32() = 0; virtual HRESULT __stdcall Slot33() = 0;
    virtual HRESULT __stdcall Slot34() = 0; virtual HRESULT __stdcall Slot35() = 0;
    virtual HRESULT __stdcall Slot36() = 0;
    virtual HRESULT __stdcall SetTransform(DWORD State, const D3DMATRIX *Matrix) = 0;  // 0x94
    virtual HRESULT __stdcall Slot38() = 0; virtual HRESULT __stdcall Slot39() = 0;
    virtual HRESULT __stdcall Slot40() = 0; virtual HRESULT __stdcall Slot41() = 0;
    virtual HRESULT __stdcall Slot42() = 0; virtual HRESULT __stdcall Slot43() = 0;
    virtual HRESULT __stdcall Slot44() = 0; virtual HRESULT __stdcall Slot45() = 0;
    virtual HRESULT __stdcall Slot46() = 0; virtual HRESULT __stdcall Slot47() = 0;
    virtual HRESULT __stdcall Slot48() = 0; virtual HRESULT __stdcall Slot49() = 0;
    virtual HRESULT __stdcall SetRenderState(DWORD State, DWORD Value) = 0;            // 0xc8
    virtual HRESULT __stdcall Slot51() = 0; virtual HRESULT __stdcall Slot52() = 0;
    virtual HRESULT __stdcall Slot53() = 0; virtual HRESULT __stdcall Slot54() = 0;
    virtual HRESULT __stdcall Slot55() = 0; virtual HRESULT __stdcall Slot56() = 0;
    virtual HRESULT __stdcall Slot57() = 0; virtual HRESULT __stdcall Slot58() = 0;
    virtual HRESULT __stdcall Slot59() = 0; virtual HRESULT __stdcall Slot60() = 0;
    virtual HRESULT __stdcall SetTexture(DWORD Stage, void *Texture) = 0;              // 0xf4
    virtual HRESULT __stdcall Slot62() = 0;
    virtual HRESULT __stdcall SetTextureStageState(DWORD Stage, DWORD Type, DWORD Value) = 0; // 0xfc
    virtual HRESULT __stdcall Slot64() = 0; virtual HRESULT __stdcall Slot65() = 0;
    virtual HRESULT __stdcall Slot66() = 0; virtual HRESULT __stdcall Slot67() = 0;
    virtual HRESULT __stdcall Slot68() = 0; virtual HRESULT __stdcall Slot69() = 0;
    virtual HRESULT __stdcall Slot70() = 0; virtual HRESULT __stdcall Slot71() = 0;
    virtual HRESULT __stdcall Slot72() = 0; virtual HRESULT __stdcall Slot73() = 0;
    virtual HRESULT __stdcall Slot74() = 0; virtual HRESULT __stdcall Slot75() = 0;
    virtual HRESULT __stdcall SetVertexShader(DWORD Handle) = 0;                       // 0x130
    virtual HRESULT __stdcall Slot77() = 0; virtual HRESULT __stdcall Slot78() = 0;
    virtual HRESULT __stdcall Slot79() = 0; virtual HRESULT __stdcall Slot80() = 0;
    virtual HRESULT __stdcall Slot81() = 0; virtual HRESULT __stdcall Slot82() = 0;
    virtual HRESULT __stdcall SetStreamSource(UINT Stream, void *Data, UINT Stride) = 0; // 0x14c
    virtual HRESULT __stdcall Slot84() = 0;
    virtual HRESULT __stdcall SetIndices(void *Indices, UINT BaseVertexIndex) = 0;     // 0x154
};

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
    void *Textures[8];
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
    RenDev->Direct3DDevice8->SetTransform(State, (D3DMATRIX *)&FMatrix::Identity); \
    appMemcpy(&HardwareState.Matrices[Index], &FMatrix::Identity, sizeof(D3DMATRIX));

// FD3DDeferredState::Init
void FD3DDeferredState::Init(UD3DRenderDevice *InRenDev)
{
    RenDev = InRenDev;

    FLOAT Zero = 0.0f;

    INIT_RENDER_STATE(FillMode, 8, 3);
    INIT_RENDER_STATE(ZWriteEnable, 14, 1);
    INIT_RENDER_STATE(AlphaTestEnable, 15, 0);
    INIT_RENDER_STATE(SrcBlend, 19, 2);
    INIT_RENDER_STATE(DestBlend, 20, 1);
    INIT_RENDER_STATE(CullMode, 22, 1);
    INIT_RENDER_STATE(ZFunc, 23, 4);
    INIT_RENDER_STATE(AlphaRef, 24, 0);
    RenDev->Direct3DDevice8->SetRenderState(25, 5);     // D3DRS_ALPHAFUNC, D3DCMP_GREATER
    INIT_RENDER_STATE(AlphaBlendEnable, 27, 0);
    INIT_RENDER_STATE(FogEnable, 28, 0);
    INIT_RENDER_STATE(FogColor, 34, 0);
    INIT_RENDER_STATE(FogStart, 36, *(DWORD *)&Zero);
    INIT_RENDER_STATE(FogEnd, 37, *(DWORD *)&Zero);
    INIT_RENDER_STATE(ZBias, 47, 0);
    RenDev->Direct3DDevice8->SetRenderState(52, RenDev->UseStencil);    // D3DRS_STENCILENABLE
    INIT_RENDER_STATE(StencilFail, 53, 1);
    INIT_RENDER_STATE(StencilZFail, 54, 1);
    INIT_RENDER_STATE(StencilPass, 55, 1);
    INIT_RENDER_STATE(StencilFunc, 56, 8);
    INIT_RENDER_STATE(StencilRef, 57, 0);
    INIT_RENDER_STATE(StencilMask, 58, 0xff);
    INIT_RENDER_STATE(StencilWriteMask, 59, 0xff);
    INIT_RENDER_STATE(TextureFactor, 60, 0);
    INIT_RENDER_STATE(Lighting, 137, 0);
    INIT_RENDER_STATE(Ambient, 139, 0);
    INIT_RENDER_STATE(ColorVertex, 141, 1);

    INIT_TRANSFORM(8, 2);       // D3DTS_VIEW
    INIT_TRANSFORM(9, 3);       // D3DTS_PROJECTION
    INIT_TRANSFORM(0, 0x10);    // D3DTS_TEXTURE0
    INIT_TRANSFORM(1, 0x11);
    INIT_TRANSFORM(2, 0x12);
    INIT_TRANSFORM(3, 0x13);
    INIT_TRANSFORM(4, 0x14);
    INIT_TRANSFORM(5, 0x15);
    INIT_TRANSFORM(6, 0x16);
    INIT_TRANSFORM(7, 0x17);
    INIT_TRANSFORM(10, 0x100);  // D3DTS_WORLD

    for (DWORD StageIndex = 0; StageIndex < RenDev->NumTextureStages; StageIndex++)
    {
        INIT_STAGE_STATE(ColorOp, 1, 1);
        INIT_STAGE_STATE(ColorArg1, 2, 2);
        INIT_STAGE_STATE(ColorArg2, 3, 1);
        INIT_STAGE_STATE(AlphaOp, 4, 1);
        INIT_STAGE_STATE(AlphaArg1, 5, 0);
        INIT_STAGE_STATE(AlphaArg2, 6, 1);
        INIT_STAGE_STATE(TexCoordIndex, 11, 0);
        INIT_STAGE_STATE(AddressU, 13, RenDev->unk_4658);
        INIT_STAGE_STATE(AddressV, 14, RenDev->unk_4658);
        INIT_STAGE_STATE(TextureTransformFlags, 24, 0);
        INIT_STAGE_STATE(AddressW, 25, RenDev->unk_4658);
        INIT_STAGE_STATE(MipMapLODBias, 19, (DWORD)RenDev->unk_4130);
        INIT_STAGE_STATE(ColorArg0, 26, 1);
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
