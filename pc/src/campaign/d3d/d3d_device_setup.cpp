// d3d_device_setup.cpp -- how the Direct3D device makes, fills and lets go of its targets, shaders and buffers
#include "../core/app_memory.h"
#include "../core/config_cache.h"
#include "../lib/win32/user32.h"
#include "d3d_render_device.h"

// The names of all functions of this file are invented unless the comment says otherwise.

// Lets go of an object of Direct3D.
template<class T> inline void ReleaseObject(T *&Object)
{
    if (Object) {
        Object->Release();
        Object = 0;
    }
}

// Opens the whole of a buffer.
template<class T> inline void *LockBuffer(T *Buffer, UINT Size)
{
    void *Data = 0;
    Buffer->Lock(0, Size, &Data, 0);
    return Data;
}

// The code of the shaders and the layouts of the vertices, by number.
const DWORD *GetVertexShaderCode(INT Index);
const DWORD *GetVertexShader2Code(INT Index);
const DWORD *GetVertexShader3Code(INT Index);
const D3DVERTEXELEMENT9 *GetVertexElements(INT Index);

extern const FLOAT GIdentityTextureTransform[2][4];     // 0x111c2e14

// UD3DRenderDevice::ReleaseBuffers: lets go of the buffers that CreateBuffers makes.
void UD3DRenderDevice::ReleaseBuffers()
{
    INT i;
    for (i = 0; i < 4; i++)
        ReleaseObject(ExtraVertices[i]);
    ReleaseObject(ExtraVertices2);
    for (i = 0; i < 3; i++)
        ReleaseObject(GridVertices[i]);
    ReleaseObject(GridIndices);
    ReleaseObject(QuadVertices);
    ReleaseObject(QuadIndices);
}

// UD3DRenderDevice::CreateShadowMap: makes the target for shadows. The device compares depths by itself or
// the colours hold them.
void UD3DRenderDevice::CreateShadowMap()
{
    if (HasShadowMaps) {
        Device->CreateTexture(unk_4cbc, unk_4cc0, 1, D3DUSAGE_DEPTHSTENCIL, (D3DFORMAT)ShadowMapFormat, D3DPOOL_DEFAULT,
                              &ShadowMap, 0);
        Device->CreateTexture(unk_4cbc, unk_4cc0, 1, D3DUSAGE_RENDERTARGET, D3DFMT_R5G6B5, D3DPOOL_DEFAULT,
                              &ShadowMapColorTexture, 0);
        ShadowMap->GetSurfaceLevel(0, &ShadowMapDepth);
        ShadowMapColorTexture->GetSurfaceLevel(0, &ShadowMapColor);
    } else {
        Device->CreateTexture(unk_4cbc, unk_4cc0, 1, D3DUSAGE_RENDERTARGET, D3DFMT_R5G6B5, D3DPOOL_DEFAULT,
                              &ShadowMapColorTexture, 0);
        Device->CreateDepthStencilSurface(unk_4cbc, unk_4cc0, D3DFMT_D16, D3DMULTISAMPLE_NONE, 0, 1, &ShadowMapDepth, 0);
        ShadowMapColorTexture->GetSurfaceLevel(0, &ShadowMapColor);
    }
}

// UD3DRenderDevice::CreateVertexShaders: makes the vertex shaders and the layouts of the vertices. All 13 entries
// of a number share a shader but for nine.
void UD3DRenderDevice::CreateVertexShaders()
{
    UINT i, j;
    for (i = 1; i < 97; i++) {
        IDirect3DVertexShader9 *Shader = 0;
        Device->CreateVertexShader(GetVertexShaderCode(i), &Shader);
        for (j = 0; j < 13; j++)
            VertexShaders[i][j] = Shader;
    }
    if (MaxShaderLevel >= 2) {
        for (i = 1; i < 18; i++) {
            IDirect3DVertexShader9 *Shader = 0;
            Device->CreateVertexShader(GetVertexShader2Code(i), &Shader);
            for (j = 0; j < 13; j++)
                VertexShaders2[i][j] = Shader;
        }
    }
    if (MaxShaderLevel >= 4) {
        for (i = 1; i < 21; i++) {
            IDirect3DVertexShader9 *Shader = 0;
            Device->CreateVertexShader(GetVertexShader3Code(i), &Shader);
            for (j = 0; j < 13; j++)
                VertexShaders3[i][j] = Shader;
        }
    }
    VertexShaders[35][2] = VertexShaders[21][2];
    VertexShaders[39][2] = VertexShaders[22][2];
    VertexShaders[85][2] = VertexShaders[87][2];
    VertexShaders[78][2] = VertexShaders[29][2];
    VertexShaders[81][2] = VertexShaders[30][2];
    VertexShaders[93][2] = VertexShaders[31][2];
    VertexShaders[35][7] = VertexShaders[36][7];
    VertexShaders[35][8] = VertexShaders[36][8];
    VertexShaders[85][0] = VertexShaders[86][0];
    for (i = 0; i < 13; i++)
        Device->CreateVertexDeclaration(GetVertexElements(i), &VertexDeclarations[i]);
}

// UD3DRenderDevice::ReleaseShaders: lets go of all shaders and layouts. A shader that several entries share goes once.
void UD3DRenderDevice::ReleaseShaders()
{
    UINT i, j;
    for (i = 1; i < 78; i++)
        ReleaseObject(PlainPixelShaders[i]);
    for (i = 1; i < 49; i++) {
        ReleaseObject(PlainPixelShaders2[i]);
        if (PixelShaderFamilies[i]) {
            delete PixelShaderFamilies[i];
            PixelShaderFamilies[i] = 0;
        }
    }
    PixelShaders = 0;
    PixelShaderChanged = 0;
    for (i = 1; i < 26; i++)
        ReleaseObject(PlainPixelShaders3[i]);
    for (i = 0; i < 97 * 13; i++) {
        IDirect3DVertexShader9 *Shader = VertexShaders[0][i];
        if (Shader) {
            Shader->Release();
            for (j = i; j < 97 * 13; j++) {
                if (VertexShaders[0][j] == Shader)
                    VertexShaders[0][j] = 0;
            }
        }
    }
    for (i = 0; i < 18 * 13; i++) {
        IDirect3DVertexShader9 *Shader = VertexShaders2[0][i];
        if (Shader) {
            Shader->Release();
            for (j = i; j < 18 * 13; j++) {
                if (VertexShaders2[0][j] == Shader)
                    VertexShaders2[0][j] = 0;
            }
        }
    }
    for (i = 0; i < 21 * 13; i++) {
        IDirect3DVertexShader9 *Shader = VertexShaders3[0][i];
        if (Shader) {
            Shader->Release();
            for (j = i; j < 21 * 13; j++) {
                if (VertexShaders3[0][j] == Shader)
                    VertexShaders3[0][j] = 0;
            }
        }
    }
    for (i = 0; i < 13; i++)
        VertexDeclarations[i]->Release();
}

// UD3DRenderDevice::SetShaderConstants: sets the constants that never change.
void UD3DRenderDevice::SetShaderConstants()
{
    SetVertexShaderConstant(0, 0.f, 0.5f, 1.f, 2.f);
    SetVertexShaderConstant(1, 0.01f, 1.f / 2048.f, 2.f, -1.f);
    SetVertexShaderConstant(2, 256.f, 1.f, 0.f, 768.f);
    SetVertexShaderConstant(3, 1.f, -0.25f, 0.f, 0.f);
    SetVertexShaderConstant(4, 2.f, -0.5f, 0.f, 2.f);
    SetVertexShaderConstant(5, 1.f, 0.f, 0.f, 0.f);
    RenderInterface.unk_4a4 = 1.f;
    RenderInterface.unk_4a8 = 1.f;
    RenderInterface.unk_4ac = 0.f;
    if (MaxShaderLevel >= 4)
        SetPixelShaderConstant(0xdf, 0.f, 0.5f, 1.f, 2.f);
    for (UINT i = 0; i < 4; i++) {
        Device->SetVertexShaderConstantF(12 + i * 2, &GIdentityTextureTransform[0][0], 2);
        TextureTransforms[i] = &GIdentityTextureTransform[0][0];
    }
}

// UD3DRenderDevice::SetDefaultStates: gives every state of the device its first value and the state cache with it.
void UD3DRenderDevice::SetDefaultStates()
{
    UINT i, j;
    CommitStates();
    Device->SetRenderState(D3DRS_ZENABLE, 1);
    Device->SetRenderState(D3DRS_FILLMODE, D3DFILL_SOLID);
    Device->SetRenderState(D3DRS_SHADEMODE, D3DSHADE_GOURAUD);
    Device->SetRenderState(D3DRS_ZWRITEENABLE, 1);
    Device->SetRenderState(D3DRS_ALPHATESTENABLE, 0);
    Device->SetRenderState(D3DRS_LASTPIXEL, 1);
    Device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE);
    Device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_ZERO);
    Device->SetRenderState(D3DRS_CULLMODE, D3DCULL_CCW);
    Device->SetRenderState(D3DRS_ZFUNC, D3DCMP_LESSEQUAL);
    Device->SetRenderState(D3DRS_ALPHAREF, 0);
    Device->SetRenderState(D3DRS_ALPHAFUNC, D3DCMP_ALWAYS);
    Device->SetRenderState(D3DRS_DITHERENABLE, 0);
    Device->SetRenderState(D3DRS_ALPHABLENDENABLE, 0);
    Device->SetRenderState(D3DRS_FOGENABLE, 0);
    Device->SetRenderState(D3DRS_SPECULARENABLE, 1);
    Device->SetRenderState(D3DRS_FOGCOLOR, 0);
    Device->SetRenderState(D3DRS_FOGTABLEMODE, 0);
    Device->SetRenderState(D3DRS_FOGSTART, FloatBits(0.f));
    Device->SetRenderState(D3DRS_FOGEND, FloatBits(1.f));
    Device->SetRenderState(D3DRS_FOGDENSITY, FloatBits(1.f));
    Device->SetRenderState(D3DRS_RANGEFOGENABLE, 0);
    Device->SetRenderState(D3DRS_STENCILENABLE, 0);
    Device->SetRenderState(D3DRS_STENCILFAIL, D3DSTENCILOP_KEEP);
    Device->SetRenderState(D3DRS_STENCILZFAIL, D3DSTENCILOP_KEEP);
    Device->SetRenderState(D3DRS_STENCILPASS, D3DSTENCILOP_KEEP);
    Device->SetRenderState(D3DRS_STENCILFUNC, D3DCMP_ALWAYS);
    Device->SetRenderState(D3DRS_STENCILREF, 0);
    Device->SetRenderState(D3DRS_STENCILMASK, 0xffffffff);
    Device->SetRenderState(D3DRS_STENCILWRITEMASK, 0xffffffff);
    Device->SetRenderState(D3DRS_TEXTUREFACTOR, 0xffffffff);
    Device->SetRenderState(D3DRS_WRAP0, 0);
    Device->SetRenderState(D3DRS_WRAP1, 0);
    Device->SetRenderState(D3DRS_WRAP2, 0);
    Device->SetRenderState(D3DRS_WRAP3, 0);
    Device->SetRenderState(D3DRS_WRAP4, 0);
    Device->SetRenderState(D3DRS_WRAP5, 0);
    Device->SetRenderState(D3DRS_WRAP6, 0);
    Device->SetRenderState(D3DRS_WRAP7, 0);
    Device->SetRenderState(D3DRS_CLIPPING, 1);
    Device->SetRenderState(D3DRS_LIGHTING, 1);
    Device->SetRenderState(D3DRS_AMBIENT, 0);
    Device->SetRenderState(D3DRS_FOGVERTEXMODE, 0);
    Device->SetRenderState(D3DRS_COLORVERTEX, 1);
    Device->SetRenderState(D3DRS_LOCALVIEWER, 1);
    Device->SetRenderState(D3DRS_NORMALIZENORMALS, 0);
    Device->SetRenderState(D3DRS_DIFFUSEMATERIALSOURCE, 0);
    Device->SetRenderState(D3DRS_SPECULARMATERIALSOURCE, 2);
    Device->SetRenderState(D3DRS_AMBIENTMATERIALSOURCE, 2);
    Device->SetRenderState(D3DRS_EMISSIVEMATERIALSOURCE, 1);
    Device->SetRenderState(D3DRS_VERTEXBLEND, 0);
    Device->SetRenderState(D3DRS_CLIPPLANEENABLE, 0);
    Device->SetRenderState(D3DRS_POINTSIZE, FloatBits(1.f));
    Device->SetRenderState(D3DRS_POINTSIZE_MIN, FloatBits(1.f));
    Device->SetRenderState(D3DRS_POINTSPRITEENABLE, 0);
    Device->SetRenderState(D3DRS_POINTSCALEENABLE, 0);
    Device->SetRenderState(D3DRS_POINTSCALE_A, FloatBits(1.f));
    Device->SetRenderState(D3DRS_POINTSCALE_B, 0);
    Device->SetRenderState(D3DRS_POINTSCALE_C, 0);
    Device->SetRenderState(D3DRS_MULTISAMPLEANTIALIAS, 1);
    Device->SetRenderState(D3DRS_MULTISAMPLEMASK, 0xffffffff);
    Device->SetRenderState(D3DRS_PATCHEDGESTYLE, 0);
    Device->SetRenderState(D3DRS_DEBUGMONITORTOKEN, 1);
    Device->SetRenderState(D3DRS_POINTSIZE_MAX, FloatBits(64.f));
    Device->SetRenderState(D3DRS_INDEXEDVERTEXBLENDENABLE, 0);
    Device->SetRenderState(D3DRS_COLORWRITEENABLE, 15);
    Device->SetRenderState(D3DRS_TWEENFACTOR, 0);
    Device->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD);
    Device->SetRenderState(D3DRS_POSITIONDEGREE, 3);
    Device->SetRenderState(D3DRS_NORMALDEGREE, 1);
    Device->SetRenderState(D3DRS_SCISSORTESTENABLE, 0);
    Device->SetRenderState(D3DRS_SLOPESCALEDEPTHBIAS, 0);
    Device->SetRenderState(D3DRS_ANTIALIASEDLINEENABLE, 0);
    Device->SetRenderState(D3DRS_MINTESSELLATIONLEVEL, FloatBits(1.f));
    Device->SetRenderState(D3DRS_MAXTESSELLATIONLEVEL, FloatBits(1.f));
    Device->SetRenderState(D3DRS_ADAPTIVETESS_X, FloatBits(0.f));
    Device->SetRenderState(D3DRS_ADAPTIVETESS_Y, FloatBits(0.f));
    Device->SetRenderState(D3DRS_ADAPTIVETESS_Z, FloatBits(1.f));
    Device->SetRenderState(D3DRS_ADAPTIVETESS_W, FloatBits(0.f));
    Device->SetRenderState(D3DRS_ENABLEADAPTIVETESSELLATION, 0);
    Device->SetRenderState(D3DRS_TWOSIDEDSTENCILMODE, 0);
    Device->SetRenderState(D3DRS_CCW_STENCILFAIL, D3DSTENCILOP_KEEP);
    Device->SetRenderState(D3DRS_CCW_STENCILZFAIL, D3DSTENCILOP_KEEP);
    Device->SetRenderState(D3DRS_CCW_STENCILPASS, D3DSTENCILOP_KEEP);
    Device->SetRenderState(D3DRS_CCW_STENCILFUNC, D3DCMP_ALWAYS);
    Device->SetRenderState(D3DRS_COLORWRITEENABLE1, 15);
    Device->SetRenderState(D3DRS_COLORWRITEENABLE2, 15);
    Device->SetRenderState(D3DRS_COLORWRITEENABLE3, 15);
    Device->SetRenderState(D3DRS_BLENDFACTOR, 0xffffffff);
    Device->SetRenderState(D3DRS_SRGBWRITEENABLE, 0);
    Device->SetRenderState(D3DRS_DEPTHBIAS, 0);
    Device->SetRenderState(D3DRS_WRAP8, 0);
    Device->SetRenderState(D3DRS_WRAP9, 0);
    Device->SetRenderState(D3DRS_WRAP10, 0);
    Device->SetRenderState(D3DRS_WRAP11, 0);
    Device->SetRenderState(D3DRS_WRAP12, 0);
    Device->SetRenderState(D3DRS_WRAP13, 0);
    Device->SetRenderState(D3DRS_WRAP14, 0);
    Device->SetRenderState(D3DRS_WRAP15, 0);
    Device->SetRenderState(D3DRS_SEPARATEALPHABLENDENABLE, 0);
    Device->SetRenderState(D3DRS_SRCBLENDALPHA, D3DBLEND_ONE);
    Device->SetRenderState(D3DRS_DESTBLENDALPHA, D3DBLEND_ZERO);
    Device->SetRenderState(D3DRS_BLENDOPALPHA, D3DBLENDOP_ADD);
    for (i = 0; i < 4; i++) {
        Device->SetTextureStageState(i, D3DTSS_COLOROP, i == 0 ? D3DTOP_MODULATE : D3DTOP_DISABLE);
        Device->SetTextureStageState(i, D3DTSS_COLORARG1, D3DTA_TEXTURE);
        Device->SetTextureStageState(i, D3DTSS_COLORARG2, D3DTA_CURRENT);
        Device->SetTextureStageState(i, D3DTSS_ALPHAOP, i == 0 ? D3DTOP_SELECTARG1 : D3DTOP_DISABLE);
        Device->SetTextureStageState(i, D3DTSS_ALPHAARG1, D3DTA_TEXTURE);
        Device->SetTextureStageState(i, D3DTSS_ALPHAARG2, D3DTA_CURRENT);
        Device->SetTextureStageState(i, D3DTSS_BUMPENVMAT00, FloatBits(0.f));
        Device->SetTextureStageState(i, D3DTSS_BUMPENVMAT01, FloatBits(0.f));
        Device->SetTextureStageState(i, D3DTSS_BUMPENVMAT10, FloatBits(0.f));
        Device->SetTextureStageState(i, D3DTSS_BUMPENVMAT11, FloatBits(0.f));
        Device->SetTextureStageState(i, D3DTSS_TEXCOORDINDEX, i);
        Device->SetTextureStageState(i, D3DTSS_BUMPENVLSCALE, FloatBits(0.f));
        Device->SetTextureStageState(i, D3DTSS_BUMPENVLOFFSET, FloatBits(0.f));
        Device->SetTextureStageState(i, D3DTSS_TEXTURETRANSFORMFLAGS, 0);
        Device->SetTextureStageState(i, D3DTSS_COLORARG0, 0);
        Device->SetTextureStageState(i, D3DTSS_ALPHAARG0, 0);
        Device->SetTextureStageState(i, D3DTSS_RESULTARG, D3DTA_CURRENT);
        Device->SetTextureStageState(i, D3DTSS_CONSTANT, 0);
    }
    UINT NumSamplers = MaxShaderLevel >= 2 ? 16 : 4;
    for (i = 0; i < NumSamplers; i++) {
        Device->SetSamplerState(i, D3DSAMP_ADDRESSU, D3DTADDRESS_WRAP);
        Device->SetSamplerState(i, D3DSAMP_ADDRESSV, D3DTADDRESS_WRAP);
        Device->SetSamplerState(i, D3DSAMP_ADDRESSW, D3DTADDRESS_WRAP);
        Device->SetSamplerState(i, D3DSAMP_BORDERCOLOR, 0);
        Device->SetSamplerState(i, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR);
        Device->SetSamplerState(i, D3DSAMP_MINFILTER, D3DTEXF_LINEAR);
        Device->SetSamplerState(i, D3DSAMP_MIPFILTER, D3DTEXF_POINT);
        Device->SetSamplerState(i, D3DSAMP_MIPMAPLODBIAS, FloatBits(-0.5f));
        Device->SetSamplerState(i, D3DSAMP_MAXMIPLEVEL, 0);
        Device->SetSamplerState(i, D3DSAMP_MAXANISOTROPY, 1);
        Device->SetSamplerState(i, D3DSAMP_SRGBTEXTURE, 0);
        Device->SetSamplerState(i, D3DSAMP_ELEMENTINDEX, 0);
        Device->SetSamplerState(i, D3DSAMP_DMAPOFFSET, 0);
    }
    memcpy(States.DeviceRenderStates, GD3DStateTypes.RenderDefaults, sizeof(States.DeviceRenderStates));
    memcpy(States.DeviceSamplerStates, GD3DStateTypes.SamplerDefaults, sizeof(States.DeviceSamplerStates));
    memcpy(States.DeviceStageStates, GD3DStateTypes.StageDefaults, sizeof(States.DeviceStageStates));
    for (i = 0; i < 28; i++)
        Device->SetRenderState(GD3DStateTypes.RenderStates[i], States.DeviceRenderStates[i]);
    for (i = 0; i < NumSamplers; i++) {
        for (j = 0; j < 6; j++)
            Device->SetSamplerState(i, GD3DStateTypes.SamplerStates[j], States.DeviceSamplerStates[i][j]);
    }
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 7; j++)
            Device->SetTextureStageState(i, GD3DStateTypes.StageStates[j], States.DeviceStageStates[i][j]);
    }
    States.StreamCount = States.DeviceStreamCount = 0;
    for (i = 0; i < 4; i++) {
        States.Streams[i].Buffer = 0;
        States.Streams[i].Stride = 0;
        States.DeviceStreams[i] = States.Streams[i];
        Device->SetStreamSource(i, 0, 0, 0);
    }
    States.IndexBuffer = States.DeviceIndexBuffer = 0;
    States.BaseVertexIndex = States.DeviceBaseVertexIndex = 0;
    Device->SetIndices(0);
    for (i = 0; i < NumSamplers; i++) {
        Device->SetTexture(i, 0);
        States.Textures[i] = 0;
    }
    Device->SetVertexShader(0);
    Device->SetVertexDeclaration(0);
    Device->SetPixelShader(0);
    States.VertexShader = States.DeviceVertexShader = 0;
    States.VertexDeclaration = States.DeviceVertexDeclaration = 0;
    States.DevicePixelShader = 0;
    SetAnisotropy(Anisotropy);
    VirtualSlot78(unk_4d68);
}

// UD3DRenderDevice::ReleaseRenderTargets: lets go of all targets.
void UD3DRenderDevice::ReleaseRenderTargets()
{
    delete TargetRing;
    TargetRing = 0;
    if (SceneCopy) {
        SceneCopy->Release();
        SceneCopy = 0;
    }
    ReleaseObject(ShadowMapDepth);
    ReleaseObject(ShadowMap);
    ReleaseObject(ShadowMapColor);
    ReleaseObject(ShadowMapColorTexture);
    ReleaseObject(BlurTextures[0]);
    ReleaseObject(BlurTextures[1]);
    ReleaseObject(BlurTextures[2]);
    ReleaseObject(BlurTextures[3]);
    ReleaseObject(BlurTextures[4]);
    ReleaseObject(BlurTextures2[0]);
    ReleaseObject(BlurTextures2[1]);
    ReleaseObject(BlurTextures2[2]);
    ReleaseObject(BlurTextures2[3]);
    ReleaseObject(BlurSurfaces2[0]);
    ReleaseObject(BlurSurfaces2[1]);
    ReleaseObject(BlurSurfaces2[2]);
    ReleaseObject(BlurSurfaces2[3]);
    ReleaseObject(HdrSceneSurface);
    ReleaseObject(HdrScene);
    ReleaseObject(HdrDepth);
    ReleaseObject(unk_4c00);
    ReleaseObject(unk_4bfc);
    ReleaseObject(unk_4c08);
    ReleaseObject(unk_4c04);
    ReleaseObject(LuminanceSurfaces[0]);
    ReleaseObject(LuminanceTextures[0]);
    ReleaseObject(LuminanceSurfaces[1]);
    ReleaseObject(LuminanceTextures[1]);
    ReleaseObject(LuminanceSurfaces[2]);
    ReleaseObject(LuminanceTextures[2]);
    ReleaseObject(LuminanceSurfaces[3]);
    ReleaseObject(LuminanceTextures[3]);
    ReleaseObject(LuminanceSurfaces[4]);
    ReleaseObject(LuminanceTextures[4]);
    ReleaseObject(VideoTexture);
    ReleaseObject(unk_4c44);
    ReleaseObject(unk_4c40);
    ReleaseObject(unk_4c10);
    ReleaseObject(unk_4c0c);
    ReleaseObject(SceneSurface);
    ReleaseObject(SceneTexture);
    ReleaseObject(SceneSurface2);
    ReleaseObject(SceneTexture2);
    ReleaseObject(BackBuffer);
    ReleaseObject(DepthBuffer);
    ReleaseObject(SceneCopySurface);
    ReleaseObject(unk_4b94);
    ReleaseObject(BlurSurfaces[0]);
    ReleaseObject(BlurSurfaces[1]);
    ReleaseObject(BlurSurfaces[2]);
    ReleaseObject(BlurSurfaces[3]);
    ReleaseObject(BlurSurfaces[4]);
    ReleaseObject(EffectDepth);
    if (DelagQueries) {
        for (UINT i = 0; i < DelagQueryCount; i++)
            if (DelagQueries[i]) {
                DelagQueries[i]->Release();
                DelagQueries[i] = 0;
            }
        GMalloc->Free(DelagQueries);
        DelagQueries = 0;
    }
}

// UD3DRenderDevice::ReleaseResources: takes everything from the device and lets go of it.
void UD3DRenderDevice::ReleaseResources()
{
    UINT i;
    CommitStates();
    Device->SetVertexShader(0);
    Device->SetPixelShader(0);
    Device->SetVertexDeclaration(0);
    for (i = 0; i < 4; i++) {
        Device->SetStreamSource(i, 0, 0, 0);
        States.Streams[i].Buffer = 0;
        States.Streams[i].Stride = 0;
        States.DeviceStreams[i].Buffer = 0;
        States.DeviceStreams[i].Stride = 0;
    }
    States.StreamCount = States.DeviceStreamCount = 0;
    Device->SetIndices(0);
    States.IndexBuffer = States.DeviceIndexBuffer = 0;
    States.BaseVertexIndex = States.DeviceBaseVertexIndex = 0;
    for (i = 0; i < 16; i++) {
        States.Textures[i] = 0;
        Device->SetTexture(i, 0);
    }
    ReleaseBuffers();
    ReleaseShaders();
    ReleaseRenderTargets();
}

// UD3DRenderDevice::ResetDevice: gives the device new parameters. A device that refuses is gone.
void UD3DRenderDevice::ResetDevice(D3DPRESENT_PARAMETERS *Parameters)
{
    ReleaseResources();
    if (Device->Reset(Parameters) != 0)
        ReleaseObject(Device);
}

// UD3DRenderDevice::ReleaseDevice: lets go of the device and everything it holds.
void UD3DRenderDevice::ReleaseDevice()
{
    ReleaseResources();
    ReleaseObject(Device);
}

// UD3DRenderDevice::CreateDevice: makes the device and finds a format for shadow maps that it compares by itself.
void UD3DRenderDevice::CreateDevice(D3DPRESENT_PARAMETERS *Parameters, HWND Window)
{
    UINT DeviceAdapter = Adapter;
    SetWindowPos(Window, 0, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE);
    if (Direct3D->CreateDevice(DeviceAdapter, D3DDEVTYPE_HAL, Window, D3DCREATE_HARDWARE_VERTEXPROCESSING |
                               D3DCREATE_PUREDEVICE, Parameters, &Device) < 0)
        Direct3D->CreateDevice(DeviceAdapter, D3DDEVTYPE_HAL, Window, D3DCREATE_SOFTWARE_VERTEXPROCESSING, Parameters,
                               &Device);
    ShadowMapFormat = 0;
    ShadowDepthScale = 0.f;
    unk_4c64 = false;
    if (MaxShaderLevel >= 2 &&
        Direct3D->CheckDeviceFormat(DeviceAdapter, D3DDEVTYPE_HAL, D3DFMT_X8R8G8B8, D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_TEXTURE,
                                    (D3DFORMAT)D3DFMT_DF16) == 0) {
        ShadowMapFormat = D3DFMT_DF16;
        ShadowDepthScale = 65535.f;
    } else if (Direct3D->CheckDeviceFormat(DeviceAdapter, D3DDEVTYPE_HAL, D3DFMT_X8R8G8B8, D3DUSAGE_DEPTHSTENCIL,
                                           D3DRTYPE_TEXTURE, D3DFMT_D16) == 0) {
        ShadowMapFormat = D3DFMT_D16;
        ShadowDepthScale = 65535.f;
    } else if (Direct3D->CheckDeviceFormat(DeviceAdapter, D3DDEVTYPE_HAL, D3DFMT_X8R8G8B8, D3DUSAGE_DEPTHSTENCIL,
                                           D3DRTYPE_TEXTURE, D3DFMT_D24S8) == 0) {
        ShadowMapFormat = D3DFMT_D24S8;
        ShadowDepthScale = 16777215.f;
        unk_4c64 = true;
    } else if (Direct3D->CheckDeviceFormat(DeviceAdapter, D3DDEVTYPE_HAL, D3DFMT_X8R8G8B8, D3DUSAGE_DEPTHSTENCIL,
                                           D3DRTYPE_TEXTURE, D3DFMT_D32) == 0) {
        ShadowMapFormat = D3DFMT_D32;
        ShadowDepthScale = 4294967295.f;
    }
    HasShadowMaps = UseHWShadowMapping ? ShadowMapFormat != 0 : false;
    HasFetch4 = HasShadowMaps && ShadowMapFormat == D3DFMT_DF16;
    if (UseHWShadowMapping && !HasShadowMaps) {
        UseHWShadowMapping = 0;
        GConfig->SetBool(L"D3DDrv.D3DRenderDevice", L"UseHWShadowMapping", 0, 0);
    }
}

// The parts of each kind of pixel shader.
extern const FD3DShaderFragment GBspBasicFragments[25];       // 0x111c73e0
extern const FD3DShaderFragment GBspBasicHdrFragments[25];    // 0x111c7570
extern const FD3DShaderFragment GChrBasicFragments[27];       // 0x111c7700
extern const FD3DShaderFragment GChrBasicHdrFragments[27];    // 0x111c78b0
extern const FD3DShaderFragment GStmBasicFragments[26];       // 0x111c7a60
extern const FD3DShaderFragment GStmBasicHdrFragments[26];    // 0x111c7c00
extern const FD3DShaderFragment GEnvironmentFragments[7];    // 0x111c7da0
extern const FD3DShaderFragment GEnvironmentHdrFragments[7]; // 0x111c7e10
extern const FD3DShaderFragment GEnvironmentNormalFragments[10]; // 0x111c7e80
extern const FD3DShaderFragment GEnvironmentNormalHdrFragments[10]; // 0x111c7f20

// UD3DRenderDevice::CreatePixelShaderFamilies: prepares the pixel shaders that are put together from parts.
void UD3DRenderDevice::CreatePixelShaderFamilies()
{
    if (!PixelShaderFamilies[3]) {
        PixelShaderFamilies[3] = new (L"new") FD3DPixelShaderFamily("BSP_BasicMaterial", 14, unk_7490);
        PixelShaderFamilies[3]->SetFragments(GBspBasicFragments, 25);
    }
    if (!PixelShaderFamilies[4]) {
        PixelShaderFamilies[4] = new (L"new") FD3DPixelShaderFamily("BSP_BasicMaterialHDR", 14, unk_7490);
        PixelShaderFamilies[4]->SetFragments(GBspBasicHdrFragments, 25);
    }
    if (!PixelShaderFamilies[5]) {
        PixelShaderFamilies[5] = new (L"new") FD3DPixelShaderFamily("CHR_BasicMaterial", 12, unk_7490);
        PixelShaderFamilies[5]->SetFragments(GChrBasicFragments, 27);
    }
    if (!PixelShaderFamilies[6]) {
        PixelShaderFamilies[6] = new (L"new") FD3DPixelShaderFamily("CHR_BasicMaterialHDR", 12, unk_7490);
        PixelShaderFamilies[6]->SetFragments(GChrBasicHdrFragments, 27);
    }
    if (!PixelShaderFamilies[7]) {
        PixelShaderFamilies[7] = new (L"new") FD3DPixelShaderFamily("STM_BasicMaterial", 15, unk_7490);
        PixelShaderFamilies[7]->SetFragments(GStmBasicFragments, 26);
    }
    if (!PixelShaderFamilies[8]) {
        PixelShaderFamilies[8] = new (L"new") FD3DPixelShaderFamily("STM_BasicMaterialHDR", 15, unk_7490);
        PixelShaderFamilies[8]->SetFragments(GStmBasicHdrFragments, 26);
    }
    if (!PixelShaderFamilies[13]) {
        PixelShaderFamilies[13] = new (L"new") FD3DPixelShaderFamily("Environment", 3, unk_7490);
        PixelShaderFamilies[13]->SetFragments(GEnvironmentFragments, 7);
    }
    if (!PixelShaderFamilies[14]) {
        PixelShaderFamilies[14] = new (L"new") FD3DPixelShaderFamily("EnvironmentHDR", 3, unk_7490);
        PixelShaderFamilies[14]->SetFragments(GEnvironmentHdrFragments, 7);
    }
    if (!PixelShaderFamilies[15]) {
        PixelShaderFamilies[15] = new (L"new") FD3DPixelShaderFamily("EnvironmentNormal", 4, unk_7490);
        PixelShaderFamilies[15]->SetFragments(GEnvironmentNormalFragments, 10);
    }
    if (!PixelShaderFamilies[16]) {
        PixelShaderFamilies[16] = new (L"new") FD3DPixelShaderFamily("EnvironmentNormalHDR", 4, unk_7490);
        PixelShaderFamilies[16]->SetFragments(GEnvironmentNormalHdrFragments, 10);
    }
}

// UD3DRenderDevice::CreateRenderTargets: makes all targets for a screen of this size.
void UD3DRenderDevice::CreateRenderTargets(INT Width, INT Height)
{
    if (NumTargetSets > 1)
        TargetRing = new (L"new") FD3DTargetRing(NumTargetSets, Device);
    ShadowMap = 0;
    ShadowMapDepth = 0;
    ShadowMapColorTexture = 0;
    ShadowMapColor = 0;
    HdrScene = 0;
    HdrSceneSurface = 0;
    HdrDepth = 0;
    unk_4bfc = 0;
    unk_4c00 = 0;
    unk_4c04 = 0;
    unk_4c08 = 0;
    LuminanceTextures[0] = 0;
    LuminanceSurfaces[0] = 0;
    LuminanceTextures[1] = 0;
    LuminanceSurfaces[1] = 0;
    LuminanceTextures[2] = 0;
    LuminanceSurfaces[2] = 0;
    LuminanceTextures[3] = 0;
    LuminanceSurfaces[3] = 0;
    LuminanceTextures[4] = 0;
    LuminanceSurfaces[4] = 0;

    bool UsesModel3 = ShaderLevel >= 4;
    bool EditorModel3 = GIsEditor && MaxShaderLevel >= 4;
    bool UsesHdr = (UsesModel3 && unk_4d4c || EditorModel3) && VirtualSlot38();
    bool Uses4c04 = (UsesModel3 && unk_4cc4 || EditorModel3) && VirtualSlot39();
    bool UsesModel2 = ShaderLevel >= 2 && ShaderLevel < 4;
    bool UsesScene = (UsesModel2 && unk_4d4c || EditorModel3) && VirtualSlot36();
    bool Uses4c04Too = (UsesModel2 && unk_4cc4 || EditorModel3) && VirtualSlot39();

    if (UsesHdr) {
        Device->CreateTexture(Width, Height, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A16B16G16R16F, D3DPOOL_DEFAULT, &HdrScene, 0);
        HdrScene->GetSurfaceLevel(0, &HdrSceneSurface);
    }
    SceneTexture = 0;
    SceneSurface = 0;
    SceneTexture2 = 0;
    SceneSurface2 = 0;
    if (UsesScene) {
        Device->CreateTexture(Width, Height, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &SceneTexture, 0);
        SceneTexture->GetSurfaceLevel(0, &SceneSurface);
        Device->CreateTexture(Width, Height, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &SceneTexture2, 0);
        SceneTexture2->GetSurfaceLevel(0, &SceneSurface2);
    }
    if (UsesHdr || UsesScene) {
        Device->CreateDepthStencilSurface(Width, Height, D3DFMT_D24S8, D3DMULTISAMPLE_NONE, 0, 0, &HdrDepth, 0);
        if (unk_4c4a && unk_4c60) {
            Device->CreateTexture(8, 8, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A16B16G16R16F, D3DPOOL_DEFAULT, &LuminanceTextures[0], 0);
            Device->CreateTexture(4, 4, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A16B16G16R16F, D3DPOOL_DEFAULT, &LuminanceTextures[1], 0);
            Device->CreateTexture(2, 2, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A16B16G16R16F, D3DPOOL_DEFAULT, &LuminanceTextures[2], 0);
            Device->CreateTexture(1, 1, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A16B16G16R16F, D3DPOOL_DEFAULT, &LuminanceTextures[3], 0);
            Device->CreateTexture(1, 1, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A16B16G16R16F, D3DPOOL_DEFAULT, &LuminanceTextures[4], 0);
        } else if (unk_4c48) {
            Device->CreateTexture(8, 8, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A16B16G16R16, D3DPOOL_DEFAULT, &LuminanceTextures[0], 0);
            Device->CreateTexture(4, 4, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A16B16G16R16, D3DPOOL_DEFAULT, &LuminanceTextures[1], 0);
            Device->CreateTexture(2, 2, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A16B16G16R16, D3DPOOL_DEFAULT, &LuminanceTextures[2], 0);
            Device->CreateTexture(1, 1, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A16B16G16R16, D3DPOOL_DEFAULT, &LuminanceTextures[4], 0);
            Device->CreateTexture(1, 1, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &LuminanceTextures[3], 0);
        }
        LuminanceTextures[0]->GetSurfaceLevel(0, &LuminanceSurfaces[0]);
        LuminanceTextures[1]->GetSurfaceLevel(0, &LuminanceSurfaces[1]);
        LuminanceTextures[2]->GetSurfaceLevel(0, &LuminanceSurfaces[2]);
        LuminanceTextures[3]->GetSurfaceLevel(0, &LuminanceSurfaces[3]);
        LuminanceTextures[4]->GetSurfaceLevel(0, &LuminanceSurfaces[4]);
        if (TargetRing)
            TargetRing->Add(&LuminanceTextures[3], &LuminanceSurfaces[3]);
    }
    Device->CreateTexture(Width, Height, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &SceneCopy, 0);
    CreateShadowMap();
    if (Uses4c04 || Uses4c04Too) {
        if (unk_4c4a)
            Device->CreateTexture(256, 256, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A16B16G16R16F, D3DPOOL_DEFAULT, &unk_4c04, 0);
        else if (unk_4c48)
            Device->CreateTexture(256, 256, 1, D3DUSAGE_RENDERTARGET, D3DFMT_G16R16, D3DPOOL_DEFAULT, &unk_4c04, 0);
        unk_4c04->GetSurfaceLevel(0, &unk_4c08);
    }
    if (UsesHdr || UsesScene) {
        Device->CreateTexture(256, 600, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &unk_4bfc, 0);
        unk_4bfc->GetSurfaceLevel(0, &unk_4c00);
    }
    Device->CreateTexture(256, 256, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &BlurTextures[0], 0);
    Device->CreateTexture(128, 128, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &BlurTextures[1], 0);
    Device->CreateTexture(64, 64, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &BlurTextures[2], 0);
    Device->CreateTexture(32, 32, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &BlurTextures[3], 0);
    Device->CreateTexture(16, 16, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &BlurTextures[4], 0);
    Device->CreateTexture(256, 256, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &BlurTextures2[0], 0);
    Device->CreateTexture(128, 128, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &BlurTextures2[1], 0);
    Device->CreateTexture(64, 64, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &BlurTextures2[2], 0);
    Device->CreateTexture(32, 32, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &BlurTextures2[3], 0);
    BlurTextures2[0]->GetSurfaceLevel(0, &BlurSurfaces2[0]);
    BlurTextures2[1]->GetSurfaceLevel(0, &BlurSurfaces2[1]);
    BlurTextures2[2]->GetSurfaceLevel(0, &BlurSurfaces2[2]);
    BlurTextures2[3]->GetSurfaceLevel(0, &BlurSurfaces2[3]);
    Device->CreateDepthStencilSurface(256, 256, D3DFMT_D24S8, D3DMULTISAMPLE_NONE, 0, 1, &EffectDepth, 0);
    Device->CreateTexture(640, 480, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &unk_4c40, 0);
    unk_4c40->GetSurfaceLevel(0, &unk_4c44);
    Device->CreateTexture(32, 32, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &unk_4c0c, 0);
    unk_4c0c->GetSurfaceLevel(0, &unk_4c10);
    if (TargetRing)
        TargetRing->Add(&unk_4c0c, &unk_4c10);
    TargetWidth = Width;
    TargetHeight = Height;
    Device->GetRenderTarget(0, &DefaultTarget);
    BackBuffer = DefaultTarget;
    Device->GetDepthStencilSurface(&DefaultDepth);
    DepthBuffer = DefaultDepth;
    unk_4b94 = 0;
    SceneCopy->GetSurfaceLevel(0, &SceneCopySurface);
    if (TargetRing)
        TargetRing->Add(&SceneCopy, &SceneCopySurface);
    BlurTextures[0]->GetSurfaceLevel(0, &BlurSurfaces[0]);
    BlurTextures[1]->GetSurfaceLevel(0, &BlurSurfaces[1]);
    BlurTextures[2]->GetSurfaceLevel(0, &BlurSurfaces[2]);
    BlurTextures[3]->GetSurfaceLevel(0, &BlurSurfaces[3]);
    BlurTextures[4]->GetSurfaceLevel(0, &BlurSurfaces[4]);
    if (UsesHdr || UsesScene) {
        for (INT Set = 0; Set < NumTargetSets; Set++) {
            Device->SetRenderTarget(0, LuminanceSurfaces[3]);
            Device->SetDepthStencilSurface(0);
            Device->Clear(0, 0, D3DCLEAR_TARGET, 0xffffffff, 0.f, 0);
            Device->SetRenderTarget(0, unk_4c10);
            Device->SetDepthStencilSurface(0);
            Device->Clear(0, 0, D3DCLEAR_TARGET, 0, 0.f, 0);
            if (TargetRing)
                TargetRing->Advance();
        }
        SetTargets(BackBuffer, DepthBuffer);
    }
    if (Device->CreateQuery(D3DQUERYTYPE_EVENT, 0) >= 0) {
        DelagQueries = (IDirect3DQuery9 **)::operator new(DelagQueryCount * sizeof(IDirect3DQuery9 *), L"new");
        for (UINT i = 0; i < DelagQueryCount; i++) {
            Device->CreateQuery(D3DQUERYTYPE_EVENT, &DelagQueries[i]);
            DelagQueries[i]->Issue(D3DISSUE_END);
        }
        DelagQuery = 0;
    } else {
        UseDelagQueries = false;
    }
}
