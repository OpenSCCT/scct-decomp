// d3d_device_construction.cpp -- how the Direct3D device object starts
#include "../core/app_text.h"
#include "../core/config_cache.h"
#include "d3d_render_device.h"

const TCHAR *appCmdLine();              // 0x3ccbd0

// UD3DRenderDevice::UD3DRenderDevice: empties all lists of shaders and states, and reads the options of the player.
UD3DRenderDevice::UD3DRenderDevice()
    : NumTargetSets(1), RenderInterface(this), TargetRing(0), MultiGpu(0), unk_4cc8(false), unk_4cc9(false),
      unk_4ccc(0), unk_4cd0(0), Gamma(-1.f), Brightness(-1.f), Contrast(-1.f), unk_4d38(true), unk_4d4f(true),
      unk_7644(false)
{
    States.ChangedRenderStates = &GD3DStateListEnd;
    States.ChangedSamplerStates = &GD3DStateListEnd;
    States.ChangedStageStates = &GD3DStateListEnd;
    memset(VertexShaders, 0, sizeof(VertexShaders));
    memset(VertexShaders2, 0, sizeof(VertexShaders2));
    memset(VertexShaders3, 0, sizeof(VertexShaders3));
    memset(PlainPixelShaders, 0, sizeof(PlainPixelShaders));
    memset(PlainPixelShaders2, 0, sizeof(PlainPixelShaders2));
    memset(PixelShaderFamilies, 0, sizeof(PixelShaderFamilies));
    memset(PixelShaderOptions, 0, sizeof(PixelShaderOptions));
    PixelShaders = 0;
    PixelShaderChanged = 0;
    memset(PlainPixelShaders3, 0, sizeof(PlainPixelShaders3));
    memset(VertexDeclarations, 0, sizeof(VertexDeclarations));
    memset(ExtraVertices, 0, sizeof(ExtraVertices));
    ExtraVertices2 = 0;
    UseHWShadowMapping = 0;
    UseVSync = 0;
    AdapterNumber = Adapter;
    UseTrilinear = 1;
    GConfig->GetBool(L"D3DDrv.D3DRenderDevice", L"UsePrecaching", UsePrecaching);
    GConfig->GetBool(L"D3DDrv.D3DRenderDevice", L"UseMipmapping", UseMipmapping);
    GConfig->GetBool(L"D3DDrv.D3DRenderDevice", L"UseTrilinear", UseTrilinear);
    GConfig->GetBool(L"D3DDrv.D3DRenderDevice", L"UseMultitexture", UseMultitexture);
    GConfig->GetBool(L"D3DDrv.D3DRenderDevice", L"UseVSync", UseVSync);
    GConfig->GetBool(L"D3DDrv.D3DRenderDevice", L"UseTripleBuffering", UseTripleBuffering);
    GConfig->GetBool(L"D3DDrv.D3DRenderDevice", L"UseHWShadowMapping", UseHWShadowMapping);
    GConfig->GetBool(L"D3DDrv.D3DRenderDevice", L"ReduceMouseLag", ReduceMouseLag);
    GConfig->GetBool(L"D3DDrv.D3DRenderDevice", L"OverrideOptimalRefreshRate", OverrideOptimalRefreshRate);
    GConfig->GetInt(L"D3DDrv.D3DRenderDevice", L"AdapterNumber", AdapterNumber);
    GConfig->GetString(L"D3DDrv.D3DRenderDevice", L"RECORDFILE", RecordFile);
    UseTripleBuffering = 0;
    unk_2c = false;
    VideoTexture = 0;
    unk_4cbc = 0x200;
    unk_4cc0 = 0x200;
    MinFilter = D3DTEXF_LINEAR;
    MagFilter = D3DTEXF_LINEAR;
    unk_4c40 = 0;
    unk_4c44 = 0;
    unk_4c5c = false;
    unk_4c5e = false;
    unk_4c5f = false;
    unk_4c60 = false;
    unk_4c5d = true;
    MaxAnisotropy = 1;
    Anisotropy = 1;
    unk_4d68 = false;
    MultiSampleType = D3DMULTISAMPLE_NONE;
    MultiSampleQuality = 0;
    IsVideoShown = false;
    unk_4cc4 = 1;
    UseDelagQueries = !GIsEditor;
    DelagQueryCount = 0;
    DelagQueries = 0;
    DelagQuery = 0;
    INT Count;
    if (Parse(appCmdLine(), L"DELAGBUFFERS=", Count)) {
        DelagQueryCount = Count;
        UseDelagQueries = UseDelagQueries && DelagQueryCount > 0;
    }
}
