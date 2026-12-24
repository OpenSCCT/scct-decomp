// d3d_state_cache.cpp -- the states that wait for the next draw call
#include "d3d_render_device.h"

// FD3DStateTypes::FD3DStateTypes: the numbers and first values of all cached states. The name is invented.
FD3DStateTypes::FD3DStateTypes()
{
    INT i;
    RenderStates[D3DSI_FillMode] = D3DRS_FILLMODE;
    HasRenderState[D3DSI_FillMode] = true;
    RenderDefaults[D3DSI_FillMode] = D3DFILL_SOLID;
    RenderStates[D3DSI_CullMode] = D3DRS_CULLMODE;
    HasRenderState[D3DSI_CullMode] = false;
    RenderDefaults[D3DSI_CullMode] = D3DCULL_CW;
    RenderStates[D3DSI_ColorWriteEnable] = D3DRS_COLORWRITEENABLE;
    HasRenderState[D3DSI_ColorWriteEnable] = true;
    RenderDefaults[D3DSI_ColorWriteEnable] = 0xf;
    RenderStates[D3DSI_ZEnable] = D3DRS_ZENABLE;
    HasRenderState[D3DSI_ZEnable] = true;
    RenderDefaults[D3DSI_ZEnable] = 1;
    RenderStates[D3DSI_ZWriteEnable] = D3DRS_ZWRITEENABLE;
    HasRenderState[D3DSI_ZWriteEnable] = true;
    RenderDefaults[D3DSI_ZWriteEnable] = 1;
    RenderStates[D3DSI_ZFunc] = D3DRS_ZFUNC;
    HasRenderState[D3DSI_ZFunc] = true;
    RenderDefaults[D3DSI_ZFunc] = D3DCMP_LESSEQUAL;
    RenderStates[D3DSI_BlendOp] = D3DRS_BLENDOP;
    HasRenderState[D3DSI_BlendOp] = true;
    RenderDefaults[D3DSI_BlendOp] = D3DBLENDOP_ADD;
    RenderStates[D3DSI_SrcBlend] = D3DRS_SRCBLEND;
    HasRenderState[D3DSI_SrcBlend] = false;
    RenderDefaults[D3DSI_SrcBlend] = D3DBLEND_ONE;
    RenderStates[D3DSI_DestBlend] = D3DRS_DESTBLEND;
    HasRenderState[D3DSI_DestBlend] = false;
    RenderDefaults[D3DSI_DestBlend] = D3DBLEND_ZERO;
    RenderStates[D3DSI_AlphaTestEnable] = D3DRS_ALPHATESTENABLE;
    HasRenderState[D3DSI_AlphaTestEnable] = true;
    RenderDefaults[D3DSI_AlphaTestEnable] = 0;
    RenderStates[D3DSI_AlphaBlendEnable] = D3DRS_ALPHABLENDENABLE;
    HasRenderState[D3DSI_AlphaBlendEnable] = true;
    RenderDefaults[D3DSI_AlphaBlendEnable] = 0;
    RenderStates[D3DSI_AlphaFunc] = D3DRS_ALPHAFUNC;
    HasRenderState[D3DSI_AlphaFunc] = false;
    RenderDefaults[D3DSI_AlphaFunc] = D3DCMP_ALWAYS;
    RenderStates[D3DSI_AlphaRef] = D3DRS_ALPHAREF;
    HasRenderState[D3DSI_AlphaRef] = false;
    RenderDefaults[D3DSI_AlphaRef] = 0;
    RenderStates[D3DSI_SlopeScaleDepthBias] = D3DRS_SLOPESCALEDEPTHBIAS;
    HasRenderState[D3DSI_SlopeScaleDepthBias] = true;
    RenderDefaults[D3DSI_SlopeScaleDepthBias] = FloatBits(0.f);
    RenderStates[D3DSI_DepthBias] = D3DRS_DEPTHBIAS;
    HasRenderState[D3DSI_DepthBias] = true;
    RenderDefaults[D3DSI_DepthBias] = FloatBits(0.f);
    RenderStates[D3DSI_SeparateAlphaBlendEnable] = D3DRS_SEPARATEALPHABLENDENABLE;
    HasRenderState[D3DSI_SeparateAlphaBlendEnable] = true;
    RenderDefaults[D3DSI_SeparateAlphaBlendEnable] = 0;
    RenderStates[D3DSI_SrcBlendAlpha] = D3DRS_SRCBLENDALPHA;
    HasRenderState[D3DSI_SrcBlendAlpha] = false;
    RenderDefaults[D3DSI_SrcBlendAlpha] = D3DBLEND_ONE;
    RenderStates[D3DSI_DestBlendAlpha] = D3DRS_DESTBLENDALPHA;
    HasRenderState[D3DSI_DestBlendAlpha] = false;
    RenderDefaults[D3DSI_DestBlendAlpha] = D3DBLEND_ZERO;
    RenderStates[D3DSI_TextureFactor] = D3DRS_TEXTUREFACTOR;
    HasRenderState[D3DSI_TextureFactor] = false;
    RenderDefaults[D3DSI_TextureFactor] = 0xffffffff;
    RenderStates[D3DSI_PointSize] = D3DRS_POINTSIZE;
    HasRenderState[D3DSI_PointSize] = false;
    RenderDefaults[D3DSI_PointSize] = FloatBits(1.f);
    RenderStates[D3DSI_StencilEnable] = D3DRS_STENCILENABLE;
    HasRenderState[D3DSI_StencilEnable] = true;
    RenderDefaults[D3DSI_StencilEnable] = 1;
    RenderStates[D3DSI_StencilFail] = D3DRS_STENCILFAIL;
    HasRenderState[D3DSI_StencilFail] = false;
    RenderDefaults[D3DSI_StencilFail] = D3DSTENCILOP_KEEP;
    RenderStates[D3DSI_StencilZFail] = D3DRS_STENCILZFAIL;
    HasRenderState[D3DSI_StencilZFail] = false;
    RenderDefaults[D3DSI_StencilZFail] = D3DSTENCILOP_KEEP;
    RenderStates[D3DSI_StencilPass] = D3DRS_STENCILPASS;
    HasRenderState[D3DSI_StencilPass] = false;
    RenderDefaults[D3DSI_StencilPass] = D3DSTENCILOP_KEEP;
    RenderStates[D3DSI_StencilFunc] = D3DRS_STENCILFUNC;
    HasRenderState[D3DSI_StencilFunc] = false;
    RenderDefaults[D3DSI_StencilFunc] = D3DCMP_ALWAYS;
    RenderStates[D3DSI_StencilRef] = D3DRS_STENCILREF;
    HasRenderState[D3DSI_StencilRef] = false;
    RenderDefaults[D3DSI_StencilRef] = 1;
    RenderStates[D3DSI_StencilMask] = D3DRS_STENCILMASK;
    HasRenderState[D3DSI_StencilMask] = false;
    RenderDefaults[D3DSI_StencilMask] = 1;
    RenderStates[D3DSI_StencilWriteMask] = D3DRS_STENCILWRITEMASK;
    HasRenderState[D3DSI_StencilWriteMask] = false;
    RenderDefaults[D3DSI_StencilWriteMask] = 1;
    SamplerStates[0] = D3DSAMP_ADDRESSU;
    HasSamplerState[0] = true;
    for (i = 0; i < 16; i++)
        SamplerDefaults[i][0] = D3DTADDRESS_WRAP;
    for (i = 3; i < 16; i++)
        SamplerDefaults[i][0] = D3DTADDRESS_CLAMP;
    SamplerStates[1] = D3DSAMP_ADDRESSV;
    HasSamplerState[1] = true;
    for (i = 0; i < 16; i++)
        SamplerDefaults[i][1] = D3DTADDRESS_WRAP;
    for (i = 3; i < 16; i++)
        SamplerDefaults[i][1] = D3DTADDRESS_CLAMP;
    SamplerStates[2] = D3DSAMP_ADDRESSW;
    HasSamplerState[2] = true;
    for (i = 0; i < 16; i++)
        SamplerDefaults[i][2] = D3DTADDRESS_WRAP;
    for (i = 3; i < 16; i++)
        SamplerDefaults[i][2] = D3DTADDRESS_CLAMP;
    SamplerStates[3] = D3DSAMP_BORDERCOLOR;
    HasSamplerState[3] = true;
    for (i = 0; i < 16; i++)
        SamplerDefaults[i][3] = 0;
    SamplerStates[4] = D3DSAMP_MAGFILTER;
    HasSamplerState[4] = true;
    for (i = 0; i < 16; i++)
        SamplerDefaults[i][4] = D3DTEXF_LINEAR;
    SamplerStates[5] = D3DSAMP_MINFILTER;
    HasSamplerState[5] = true;
    for (i = 0; i < 16; i++)
        SamplerDefaults[i][5] = D3DTEXF_LINEAR;
    StageStates[0] = D3DTSS_BUMPENVMAT00;
    HasStageState[0] = false;
    for (i = 0; i < 4; i++)
        StageDefaults[i][0] = FloatBits(1.f);
    StageStates[1] = D3DTSS_BUMPENVMAT01;
    HasStageState[1] = false;
    for (i = 0; i < 4; i++)
        StageDefaults[i][1] = FloatBits(0.f);
    StageStates[2] = D3DTSS_BUMPENVMAT10;
    HasStageState[2] = false;
    for (i = 0; i < 4; i++)
        StageDefaults[i][2] = FloatBits(0.f);
    StageStates[3] = D3DTSS_BUMPENVMAT11;
    HasStageState[3] = false;
    for (i = 0; i < 4; i++)
        StageDefaults[i][3] = FloatBits(1.f);
    StageStates[4] = D3DTSS_BUMPENVLSCALE;
    HasStageState[4] = true;
    for (i = 0; i < 4; i++)
        StageDefaults[i][4] = FloatBits(1.f);
    StageStates[5] = D3DTSS_BUMPENVLOFFSET;
    HasStageState[5] = true;
    for (i = 0; i < 4; i++)
        StageDefaults[i][5] = FloatBits(0.f);
    StageStates[6] = D3DTSS_TEXTURETRANSFORMFLAGS;
    HasStageState[6] = true;
    for (i = 0; i < 4; i++)
        StageDefaults[i][6] = 0;
}

// UD3DRenderDevice::ResetStates: brings every state that differs from its first value back to it. The states for
// the stencil's masks stay. The name is invented.
void UD3DRenderDevice::ResetStates()
{
    UINT i, j;
    for (i = 0; i < 23; i++) {
        if (GD3DStateTypes.RenderDefaults[i] != GetRenderState(i))
            SetRenderState(i, GD3DStateTypes.RenderDefaults[i]);
    }
    UINT NumSamplers = MaxShaderLevel >= 4 ? 16 : 4;
    for (i = 0; i < NumSamplers; i++) {
        for (j = 0; j < 6; j++) {
            if (GD3DStateTypes.SamplerDefaults[i][j] != GetSamplerState(i, j))
                SetSamplerState(i, j, GD3DStateTypes.SamplerDefaults[i][j]);
        }
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 7; j++) {
            if (GD3DStateTypes.StageDefaults[i][j] != GetStageState(i, j))
                SetStageState(i, j, GD3DStateTypes.StageDefaults[i][j]);
        }
    }
}

// UD3DRenderDevice::CommitStates: hands every changed state to the device. The name is invented.
void UD3DRenderDevice::CommitStates()
{
    UINT i;
    FD3DState *State = States.ChangedRenderStates;
    FD3DState *Next;
    while ((Next = State->Next) != 0) {
        INT Index = State - States.RenderStates;
        if (States.DeviceRenderStates[Index] != State->Value) {
            Device->SetRenderState(GD3DStateTypes.RenderStates[Index], State->Value);
            States.DeviceRenderStates[Index] = State->Value;
        }
        State->Next = 0;
        State = Next;
    }
    States.ChangedRenderStates = &GD3DStateListEnd;

    State = States.ChangedSamplerStates;
    while ((Next = State->Next) != 0) {
        INT Stage = (State - States.SamplerStates[0]) / 8;
        INT Index = State - States.SamplerStates[Stage];
        if (States.DeviceSamplerStates[Stage][Index] != State->Value) {
            Device->SetSamplerState(Stage, GD3DStateTypes.SamplerStates[Index], State->Value);
            States.DeviceSamplerStates[Stage][Index] = State->Value;
        }
        State->Next = 0;
        State = Next;
    }
    States.ChangedSamplerStates = &GD3DStateListEnd;

    State = States.ChangedStageStates;
    while ((Next = State->Next) != 0) {
        INT Stage = (State - States.StageStates[0]) / 8;
        INT Index = State - States.StageStates[Stage];
        if (States.DeviceStageStates[Stage][Index] != State->Value) {
            Device->SetTextureStageState(Stage, GD3DStateTypes.StageStates[Index], State->Value);
            States.DeviceStageStates[Stage][Index] = State->Value;
        }
        State->Next = 0;
        State = Next;
    }
    States.ChangedStageStates = &GD3DStateListEnd;

    for (i = 0; i < States.StreamCount; i++) {
        if (States.Streams[i] != States.DeviceStreams[i]) {
            States.DeviceStreams[i] = States.Streams[i];
            Device->SetStreamSource(i, States.Streams[i].Buffer, 0, States.Streams[i].Stride);
        }
    }
    for (i = States.StreamCount; i < States.DeviceStreamCount; i++) {
        States.Streams[i].Buffer = 0;
        States.Streams[i].Stride = 0;
        States.DeviceStreams[i] = States.Streams[i];
        Device->SetStreamSource(i, 0, 0, 0);
    }
    States.DeviceStreamCount = States.StreamCount;
    if (States.IndexBuffer && States.IndexBuffer != States.DeviceIndexBuffer) {
        States.DeviceIndexBuffer = States.IndexBuffer;
        States.DeviceBaseVertexIndex = States.BaseVertexIndex;
        Device->SetIndices(States.IndexBuffer);
    }
    if (States.VertexShader != States.DeviceVertexShader) {
        States.DeviceVertexShader = States.VertexShader;
        Device->SetVertexShader(States.VertexShader);
    }
    if (States.VertexDeclaration != States.DeviceVertexDeclaration) {
        States.DeviceVertexDeclaration = States.VertexDeclaration;
        Device->SetVertexDeclaration(States.VertexDeclaration);
    }
}
