// versus_d3d_device_set_res.cpp -- changing the display mode of the Direct3D render device
#include "versus_d3d_device_set_res.h"
#include "versus_app_memzero.h"
#include "d3dx_buffer.h"

extern "C" HRESULT __stdcall D3DXAssembleShader(const void *SrcData, UINT SrcDataLen, DWORD Flags,
    ID3DXBuffer **Constants, ID3DXBuffer **CompiledShader, ID3DXBuffer **CompilationErrors);
extern "C" unsigned int strlen(const char *);
#pragma intrinsic(strlen)

const DWORD VENDOR_ATI = 0x1002;
const INT MAXINT = 0x7fffffff;

template <class T> inline T Abs(const T A)
{
    return A >= 0 ? A : -A;
}

template <class T> inline T Min(const T A, const T B)
{
    return A <= B ? A : B;
}

template <class T> inline T Max(const T A, const T B)
{
    return A >= B ? A : B;
}

// The shadow map settings, chosen in UD3DRenderDevice::SetShadowDetail.
extern INT GShadowMapSize;
extern INT GShadowBlurSize;
extern INT GShadowDetail;
extern INT GShadowMapPitch;
extern INT GShadowMapFormat;

// Widths and heights of the glow targets: twice the base size, the base size, and the halves.
extern INT unk_10c78bc0, unk_10c78b5c, unk_10c78b6c, unk_10c78b54, unk_10c78b7c;
extern INT unk_10c78b70, unk_10c78ba8, unk_10c78b58, unk_10c78b60, unk_10c78b78;
extern INT unk_10c78b80, unk_10c78ba0;
extern INT unk_10c78b98;
extern INT unk_10c78b94;

// L"" (0x10c92548): an unpooled literal in zero-filled data, declared because it has no bytes to
// compare in the file.
extern const TCHAR EmptyText[];

// Compiled shaders.
extern const DWORD VertexShaderCode_10c4e018[];
extern const DWORD PixelShaderCode_10c4e0e4[];
extern const DWORD PixelShaderCode_10c4e11c[];
extern const DWORD PixelShaderCode_10c4e1d8[];
extern const DWORD PixelShaderCode_10c4e278[];
extern const DWORD PixelShaderCode_10c4e328[];
extern const DWORD PixelShaderCode_10c4e3d8[];
extern const DWORD PixelShaderCode_10c4e438[];
extern const DWORD PixelShaderCode_10c4e508[];
extern const DWORD PixelShaderCode_10c4e5b8[];
extern const DWORD PixelShaderCode_10c4e668[];
extern const DWORD PixelShaderCode_10c4e6c8[];
extern const DWORD PixelShaderCode_10c4e738[];
extern const DWORD PixelShaderCode_10c4e788[];
extern const DWORD PixelShaderCode_10c4e7e8[];
extern const DWORD PixelShaderCode_10c4e830[];
extern const DWORD PixelShaderCode_10c4e898[];
extern const DWORD PixelShaderCode_10c4e920[];
extern const DWORD PixelShaderCode_10c4e9b8[];
extern const DWORD PixelShaderCode_10c4ea5c[];
extern const DWORD PixelShaderCode_10c4ea78[];
extern const DWORD PixelShaderCode_10c4eb10[];
extern const DWORD PixelShaderCode_10c4ebb8[];
extern const DWORD PixelShaderCode_10c4ebd4[];
extern const DWORD PixelShaderCode_10c4ec00[];
extern const DWORD PixelShaderCode_10c4ecd8[];
extern const DWORD PixelShaderCode_10c4ed00[];
extern const DWORD PixelShaderCode_10c4ed78[];
extern const DWORD PixelShaderCode_10c4edd0[];
extern const DWORD PixelShaderCode_10c4ee28[];
extern const DWORD PixelShaderCode_10c4eea0[];
extern const DWORD PixelShaderCode_10c4ef08[];
extern const DWORD PixelShaderCode_10c4ef68[];
extern const DWORD PixelShaderCode_10c4efe0[];
extern const DWORD PixelShaderCode_10c4f020[];

// TArray<D3DDISPLAYMODE>::Empty: destroys the elements, then empties the array with room for Slack.
template <> inline void TArray<D3DDISPLAYMODE>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~D3DDISPLAYMODE();
    FArray::Empty(sizeof(D3DDISPLAYMODE), Slack);
}

// UD3DRenderDevice::SetRes: picks the display mode, creates the device when there is none, and
// makes the render targets, the shaders and the device's fixed state.
UBOOL UD3DRenderDevice::SetRes(UViewport *Viewport, INT NewX, INT NewY, UBOOL Fullscreen,
    INT ColorBytes, UBOOL SaveSize)
{
    if (unk_10c78b98 == 1 && NewX > 640) {
        if (NewX > 800) {
            unk_10c78b80 = 512;
            unk_10c78ba0 = 512;
        } else {
            unk_10c78b80 = 512;
            unk_10c78ba0 = 256;
        }
    } else {
        unk_10c78b80 = 256;
        unk_10c78ba0 = 256;
    }
    unk_10c78b5c = unk_10c78b80;
    unk_10c78bc0 = unk_10c78b80 * 2;
    unk_10c78b6c = unk_10c78b80 / 2;
    unk_10c78b54 = unk_10c78b80 / 4;
    unk_10c78b7c = unk_10c78b80 / 8;
    unk_10c78ba8 = unk_10c78ba0;
    unk_10c78b70 = unk_10c78ba0 * 2;
    unk_10c78b58 = unk_10c78ba0 / 2;
    unk_10c78b60 = unk_10c78ba0 / 4;
    unk_10c78b78 = unk_10c78ba0 / 8;

    Flush(Viewport);

    DescFlags = 0;
    Description = EmptyText;

    UBOOL Want16bit;
    switch (ColorBytes) {
    case 0:
        Want16bit = Use16bit;
        break;
    case 2:
        Want16bit = 1;
        break;
    case 4:
        Want16bit = 0;
        break;
    }
    INT ColorBits = Want16bit ? 16 : 32;
    if (!Fullscreen && ColorBits != DesktopColorBits) {
        ColorBits = DesktopColorBits;
        Want16bit = ColorBits == 16;
        SaveSize = 0;
    }

    unk_0467c = 0;
    DisplayFormats.Empty(Direct3D8->GetAdapterModeCount(AdapterNumber));
    for (DWORD ModeIndex = 0; ModeIndex < Direct3D8->GetAdapterModeCount(AdapterNumber);
         ModeIndex++) {
        D3DDISPLAYMODE AdapterMode;
        Direct3D8->EnumAdapterModes(AdapterNumber, ModeIndex, &AdapterMode);
        DisplayFormats.AddItem(AdapterMode);
    }

    INT Width = Max(NewX, 1);
    INT Height = Max(NewY, 1);
    D3DFORMAT DisplayFormat;
    D3DDISPLAYMODE DisplayMode;
    if (Fullscreen) {
        if (DisplayFormats.Num() == 0)
            return 0;
        INT BestError = MAXINT;
        INT BestMode = 0;
        for (INT i = 0; i < DisplayFormats.Num(); i++) {
            INT WidthError = Abs((INT)DisplayFormats(i).Width - NewX);
            INT HeightError = Abs((INT)DisplayFormats(i).Height - NewY);
            INT ModeBits = GetFormatBPP(DisplayFormats(i).Format);
            INT Error = WidthError + HeightError + Abs(ModeBits - ColorBits);
            if ((Error < BestError
                    || (Error == BestError && DisplayFormats(i).RefreshRate == DesiredRefreshRate))
                && ModeBits == ColorBits) {
                BestMode = i;
                BestError = Error;
            }
        }
        if (BestError == MAXINT)
            return 0;
        DisplayMode = DisplayFormats(BestMode);
        ColorBits = GetFormatBPP(DisplayFormats(BestMode).Format);
        NewX = DisplayFormats(BestMode).Width;
        NewY = DisplayFormats(BestMode).Height;
        Width = Max(NewX, 1);
        Height = Max(NewY, 1);
        IsFullscreen = 1;
        DisplayFormat = DisplayFormats(BestMode).Format;
        RefreshRate = DisplayFormats(BestMode).RefreshRate;
    } else {
        if (FAILED(Direct3D8->GetAdapterDisplayMode(AdapterNumber, &DisplayMode)))
            return 0;
        DisplayFormat = DisplayMode.Format;
        IsFullscreen = 0;
    }

    appMemzero(&PresentParms, sizeof(PresentParms));
    PresentParms.Windowed = !Fullscreen;
    PresentParms.hDeviceWindow = Viewport->GetWindow();
    PresentParms.SwapEffect = D3DSWAPEFFECT_DISCARD;
    PresentParms.BackBufferWidth = Width;
    PresentParms.BackBufferHeight = Height;
    PresentParms.EnableAutoDepthStencil = 1;
    PresentParms.Flags = D3DPRESENTFLAG_LOCKABLE_BACKBUFFER;
    PresentParms.BackBufferCount = Fullscreen && UseTripleBuffering ? 2 : 1;
    PresentParms.FullScreen_RefreshRateInHz = Fullscreen ? RefreshRate : 0;
    PresentParms.FullScreen_PresentationInterval = Fullscreen
        ? (UseVSync ? D3DPRESENT_INTERVAL_ONE : D3DPRESENT_INTERVAL_IMMEDIATE) : 0;
    unk_10c78b94 = 0;

    RenderTargetFormat = ColorBits == 32 ? D3DFMT_X8R8G8B8 : D3DFMT_R5G6B5;
    if (FAILED(Direct3D8->CheckDeviceFormat(AdapterNumber, D3DDEVTYPE_HAL, DisplayFormat,
            D3DUSAGE_RENDERTARGET, D3DRTYPE_SURFACE, RenderTargetFormat)))
        return 0;
    if (Fullscreen)
        DisplayFormat = RenderTargetFormat;
    PixelBytes = ColorBits / 8;
    PresentParms.BackBufferFormat = RenderTargetFormat;

    DepthFormat = UseStencil ? D3DFMT_D24S8 : Want16bit ? D3DFMT_D16 : D3DFMT_D24X8;
    INT Attempt = 0;
    while (FAILED(Direct3D8->CheckDeviceFormat(AdapterNumber, D3DDEVTYPE_HAL, DisplayFormat,
               D3DUSAGE_DEPTHSTENCIL, D3DRTYPE_SURFACE, DepthFormat))
           || FAILED(Direct3D8->CheckDepthStencilMatch(AdapterNumber, D3DDEVTYPE_HAL,
               DisplayFormat, RenderTargetFormat, DepthFormat))) {
        Attempt++;
        if (Attempt == 3)
            return 0;
        if (UseStencil)
            DepthFormat = Attempt == 1 ? D3DFMT_D24X4S4 : D3DFMT_D15S1;
        else
            DepthFormat = Attempt == 1 ? D3DFMT_D32 : D3DFMT_D24S8;
    }
    PresentParms.AutoDepthStencilFormat = DepthFormat;

    if (Direct3DDevice8) {
        ReleaseResources();
        ReleaseShaders();
        if (GetDevice()->Release()) {
            __asm int 3
            while (GetDevice()->Release())
                ;
        }
        Direct3DDevice8 = 0;
    }
    if (!Direct3DDevice8) {
        if (!(DeviceCaps8.DevCaps & D3DDEVCAPS_HWTRANSFORMANDLIGHT))
            UseHardwareTL = 0;
        if ((DeviceCaps8.VertexShaderVersion & 0xff00) < 0x100 || !UseHardwareTL)
            UseHardwareVS = 0;
        DWORD BehaviorFlags = D3DCREATE_FPU_PRESERVE;
        BehaviorFlags |= UseHardwareVS ? D3DCREATE_HARDWARE_VERTEXPROCESSING
            : UseHardwareTL ? D3DCREATE_MIXED_VERTEXPROCESSING
            : D3DCREATE_SOFTWARE_VERTEXPROCESSING;
        D3DDEVTYPE DeviceType;
        if (Viewport->UseReferenceRasterizer)
            DeviceType = D3DDEVTYPE_REF;
        else
            DeviceType = D3DDEVTYPE_HAL;
        if (Direct3D8->CreateDevice(AdapterNumber, DeviceType, Viewport->GetWindow(),
                BehaviorFlags, &PresentParms, &Direct3DDevice8) != 0)
            return 0;
        GetDevice()->Clear(0, 0, D3DCLEAR_TARGET, 0, 0.f, 0);
        GetDevice()->Present(0, 0, 0, 0);
    }
    AvailableTextureMemory = GetDevice()->GetAvailableTextureMem();
    GetDevice()->GetRenderTarget(&BackBuffer);
    GetDevice()->GetDepthStencilSurface(&DepthBuffer);

    if (FAILED(GetDevice()->CreateTexture(PresentParms.BackBufferWidth,
            PresentParms.BackBufferHeight, 1, D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8,
            D3DPOOL_DEFAULT, &ScreenTexture)))
        return 0;
    ScreenTexture->GetSurfaceLevel(0, &ScreenSurface);
    if (FAILED(GetDevice()->CreateTexture(PresentParms.BackBufferWidth,
            PresentParms.BackBufferHeight, 1, D3DUSAGE_RENDERTARGET, D3DFMT_R5G6B5,
            D3DPOOL_DEFAULT, &HeatTexture)))
        return 0;
    if (FAILED(GetDevice()->CreateDepthStencilSurface(PresentParms.BackBufferWidth,
            PresentParms.BackBufferHeight, D3DFMT_D16, D3DMULTISAMPLE_NONE, &HeatDepthSurface)))
        return 0;
    if (FAILED(GetDevice()->CreateTexture(unk_10c78b80, unk_10c78ba0, 1,
            D3DUSAGE_RENDERTARGET, D3DFMT_R5G6B5, D3DPOOL_DEFAULT, &HeatBlurTexture)))
        return 0;

    if (GShadowMapFormat == D3DFMT_A8R8G8B8) {
        for (INT i = 0; i < 4; i++)
            if (FAILED(GetDevice()->CreateTexture(GShadowMapSize, GShadowBlurSize, 1,
                    D3DUSAGE_RENDERTARGET, static_cast<D3DFORMAT>(GShadowMapFormat), D3DPOOL_DEFAULT, &ShadowMaps[i])))
                return 0;
        if (FAILED(GetDevice()->CreateTexture(2048, 1, 1, 0, D3DFMT_X8R8G8B8, D3DPOOL_MANAGED,
                &ShadowDepthRamp)))
            return 0;
        D3DLOCKED_RECT Locked;
        if (SUCCEEDED(ShadowDepthRamp->LockRect(0, &Locked, 0, 0))) {
            DWORD *Texel = (DWORD *)Locked.pBits;
            for (INT i = 0; i < 2048; i++)
                *Texel++ = (((i & 0xff) << 8) | ((i >> 3) & 0xe0)) << 8;
            ShadowDepthRamp->UnlockRect(0);
        }
        if (FAILED(GetDevice()->CreateDepthStencilSurface(GShadowMapSize, GShadowBlurSize,
                D3DFMT_D24X8, D3DMULTISAMPLE_NONE, &ShadowDepthSurface)))
            return 0;
        ShadowColorTexture = 0;
        char ProjectedShadowSource[] =
            "ps.1.4\n"
            "def c0, 0, 0, 0, 0\n"
            "def c1, 1, 1, 1, 1\n"
            "def c2, 0.5, 0.5, 0, 0\n"
            "texld r0, t0_dw.xyw\n"
            "texld r1, t1_dw.xyw\n"
            "texld r2, t2\n"
            "texcrd r3.xyz, t3\n"
            "mov_d8 r0.r, r0.r\n"
            "add r0, r0.r, r0.g\n"
            "sub r0, r3.r, r0\n"
            "cmp r0.a, -r0, c1, c0\n"
            "+mul r0.rgb, r1, r2\n"
            "mul r0.rgb, r0, v0\n";
        char SoftProjectedShadowSource[] =
            "ps.1.4\n"
            "def c0, 0, 0, 0, 0\n"
            "def c1, 1, 1, 1, 1\n"
            "def c2, 0.5, 0.5, 0, 0\n"
            "texld r0, t0_dw.xyw\n"
            "texld r1, t1_dw.xyw\n"
            "texld r2, t2\n"
            "texcrd r3.xyz, t3\n"
            "texld r4, t4_dw.xyw\n"
            "mov_d8 r4.r, r4.r\n"
            "add r4, r4.r, r4.g\n"
            "mov_d8 r0.r, r0.r\n"
            "add r4.g, r0.r, r0.g\n"
            "mul r0.rgb, r1, r2\n"
            "phase\n"
            "sub r4.rgb, r3.rrr, r4\n"
            "cmp r4.rgb, -r4, c1, c0\n"
            "dp3 r0.a, r4, c2\n"
            "mul r0.rgb, r0, v0\n";
        CreatePixelShaderFromAsm(!GShadowDetail ? ProjectedShadowSource : SoftProjectedShadowSource,
            &ShadowPixelShaders[0]);
        char ProjectedShadowCubeSource[] =
            "ps.1.4\n"
            "def c0, 0, 0, 0, 0\n"
            "def c1, 1, 1, 1, 1\n"
            "def c2, 0.5, 0.5, 0, 0\n"
            "texld r0, t0_dw.xyw\n"
            "texld r1, t1_dw.xyw\n"
            "texld r2, t2\n"
            "texcrd r3.xyz, t3\n"
            "texld r5, t5\n"
            "mov_d8 r0.r, r0.r\n"
            "add r0, r0.r, r0.g\n"
            "sub r0, r3.r, r0\n"
            "cmp r0.a, -r0, c1, c0\n"
            "+mul r0.rgb, r1, r2\n"
            "mul r0.rgb, r0, v0\n"
            "mul_x2 r0.rgb, r0, r5\n";
        char SoftProjectedShadowCubeSource[] =
            "ps.1.4\n"
            "def c0, 0, 0, 0, 0\n"
            "def c1, 1, 1, 1, 1\n"
            "def c2, 0.5, 0.5, 0, 0\n"
            "texld r0, t0_dw.xyw\n"
            "texld r1, t1_dw.xyw\n"
            "texld r2, t2\n"
            "texcrd r3.xyz, t3\n"
            "texld r4, t4_dw.xyw\n"
            "texld r5, t5\n"
            "mov_d8 r4.r, r4.r\n"
            "add r4, r4.r, r4.g\n"
            "mov_d8 r0.r, r0.r\n"
            "add r4.g, r0.r, r0.g\n"
            "mul r0.rgb, r1, r2\n"
            "phase\n"
            "sub r4.rgb, r3.rrr, r4\n"
            "cmp r4.rgb, -r4, c1, c0\n"
            "dp3 r0.a, r4, c2\n"
            "mul r0.rgb, r0, v0\n"
            "mul_x2 r0.rgb, r0, r5\n";
        CreatePixelShaderFromAsm(
            !GShadowDetail ? ProjectedShadowCubeSource : SoftProjectedShadowCubeSource,
            &ShadowPixelShaders[1]);
        char ShadowSource[] =
            "ps.1.4\n"
            "def c0, 0, 0, 0, 0\n"
            "def c1, 1, 1, 1, 1\n"
            "def c2, 0.5, 0.5, 0, 0\n"
            "texld r0, t0\n"
            "texld r1, t1\n"
            "texld r2, t2\n"
            "texcrd r3.xyz, t3\n"
            "mov_d8 r0.r, r0.r\n"
            "add r0, r0.r, r0.g\n"
            "sub r0, r3.r, r0\n"
            "cmp r0.a, -r0, c1, c0\n"
            "+mul r0.rgb, r1, r2\n"
            "mul r0.rgb, r0, v0\n";
        char SoftShadowSource[] =
            "ps.1.4\n"
            "def c0, 0, 0, 0, 0\n"
            "def c1, 1, 1, 1, 1\n"
            "def c2, 0.5, 0.5, 0, 0\n"
            "texld r0, t0\n"
            "texld r1, t1\n"
            "texld r2, t2\n"
            "texcrd r3.xyz, t3\n"
            "texld r4, t4\n"
            "mov_d8 r4.r, r4.r\n"
            "add r4, r4.r, r4.g\n"
            "mov_d8 r0.r, r0.r\n"
            "add r4.g, r0.r, r0.g\n"
            "mul r0.rgb, r1, r2\n"
            "phase\n"
            "sub r4.rgb, r3.rrr, r4\n"
            "cmp r4.rgb, -r4, c1, c0\n"
            "dp3 r0.a, r4, c2\n"
            "mul r0.rgb, r0, v0\n";
        CreatePixelShaderFromAsm(!GShadowDetail ? ShadowSource : SoftShadowSource,
            &ShadowPixelShaders[2]);
        char ShadowCubeSource[] =
            "ps.1.4\n"
            "def c0, 0, 0, 0, 0\n"
            "def c1, 1, 1, 1, 1\n"
            "def c2, 0.5, 0.5, 0, 0\n"
            "texld r0, t0\n"
            "texld r1, t1\n"
            "texld r2, t2\n"
            "texcrd r3.xyz, t3\n"
            "texld r5, t5\n"
            "mov_d8 r0.r, r0.r\n"
            "add r0, r0.r, r0.g\n"
            "sub r0, r3.r, r0\n"
            "cmp r0.a, -r0, c1, c0\n"
            "+mul r0.rgb, r1, r2\n"
            "mul r0.rgb, r0, v0\n"
            "mul_x2 r0.rgb, r0, r5\n";
        char SoftShadowCubeSource[] =
            "ps.1.4\n"
            "def c0, 0, 0, 0, 0\n"
            "def c1, 1, 1, 1, 1\n"
            "def c2, 0.5, 0.5, 0, 0\n"
            "texld r0, t0\n"
            "texld r1, t1\n"
            "texld r2, t2\n"
            "texcrd r3.xyz, t3\n"
            "texld r4, t4\n"
            "texld r5, t5\n"
            "mov_d8 r4.r, r4.r\n"
            "add r4, r4.r, r4.g\n"
            "mov_d8 r0.r, r0.r\n"
            "add r4.g, r0.r, r0.g\n"
            "mul r0.rgb, r1, r2\n"
            "phase\n"
            "sub r4.rgb, r3.rrr, r4\n"
            "cmp r4.rgb, -r4, c1, c0\n"
            "dp3 r0.a, r4, c2\n"
            "mul r0.rgb, r0, v0\n"
            "mul_x2 r0.rgb, r0, r5\n";
        CreatePixelShaderFromAsm(!GShadowDetail ? ShadowCubeSource : SoftShadowCubeSource,
            &ShadowPixelShaders[3]);
        char MaskSource[] =
            "ps.1.4\n"
            "def c0, 0, 0, 0, 0\n"
            "def c1, 1, 1, 1, 1\n"
            "texld r0, t0\n"
            "texld r1, t1\n"
            "texld r2, t2\n"
            "texcrd r3.xyz, t3\n"
            "mov_d8 r0.r, r0.r\n"
            "add r0, r0.r, r0.g\n"
            "mul_x2 r1.rgba, r1, v0\n"
            "mul r1.rgba, r1, r2\n"
            "sub r0, r3.r, r0\n"
            "mov r0.rgb, r1\n"
            "+cmp r0.a, -r0, r1, c0\n";
        char ProjectedMaskSource[] =
            "ps.1.4\n"
            "def c0, 0, 0, 0, 0\n"
            "def c1, 1, 1, 1, 1\n"
            "texld r0, t0_dw.xyw\n"
            "texld r1, t1_dw.xyw\n"
            "texld r2, t2_dw.xyw\n"
            "texcrd r3.xy, t3_dw.xyw\n"
            "mov_d8 r0.r, r0.r\n"
            "add r0, r0.r, r0.g\n"
            "mul_x2 r1.rgba, r1, v0\n"
            "mul r1.rgba, r1, r2\n"
            "sub r0, r3.r, r0\n"
            "mov r0.rgb, r1\n"
            "+cmp r0.a, -r0, r1, c0\n";
        CreatePixelShaderFromAsm(MaskSource, &ShadowPixelShaders[5]);
        CreatePixelShaderFromAsm(ProjectedMaskSource, &ShadowPixelShaders[4]);
    } else {
        for (INT i = 0; i < 4; i++)
            if (FAILED(GetDevice()->CreateTexture(GShadowMapSize, GShadowBlurSize, 1,
                    D3DUSAGE_DEPTHSTENCIL, static_cast<D3DFORMAT>(GShadowMapFormat), D3DPOOL_DEFAULT, &ShadowMaps[i])))
                return 0;
        ShadowDepthRamp = 0;
        D3DFORMAT ColorFormat = GShadowMapPitch == GShadowMapSize * 2
            ? D3DFMT_R5G6B5 : D3DFMT_X8R8G8B8;
        if (FAILED(GetDevice()->CreateTexture(GShadowMapSize, GShadowBlurSize, 1,
                D3DUSAGE_RENDERTARGET, ColorFormat, D3DPOOL_DEFAULT, &ShadowColorTexture)))
            return 0;
        ShadowColorTexture->GetSurfaceLevel(0, &ShadowDepthSurface);
    }

    if (FAILED(GetDevice()->CreateTexture(unk_10c78bc0, unk_10c78b70, 1,
            D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &GlowTextures[0])))
        return 0;
    if (FAILED(GetDevice()->CreateTexture(unk_10c78bc0, unk_10c78ba8, 1,
            D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &GlowTextures[1])))
        return 0;
    if (FAILED(GetDevice()->CreateTexture(unk_10c78b5c, unk_10c78ba8, 1,
            D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &GlowTextures[2])))
        return 0;
    if (FAILED(GetDevice()->CreateTexture(unk_10c78b5c, unk_10c78b58, 1,
            D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &GlowTextures[3])))
        return 0;
    if (FAILED(GetDevice()->CreateTexture(unk_10c78b6c, unk_10c78b58, 1,
            D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &GlowTextures[4])))
        return 0;
    if (FAILED(GetDevice()->CreateTexture(unk_10c78b6c, unk_10c78b60, 1,
            D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &GlowTextures[5])))
        return 0;
    if (FAILED(GetDevice()->CreateTexture(unk_10c78b54, unk_10c78b60, 1,
            D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &GlowTextures[6])))
        return 0;
    if (FAILED(GetDevice()->CreateTexture(unk_10c78b54, unk_10c78b78, 1,
            D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &GlowTextures[7])))
        return 0;
    if (FAILED(GetDevice()->CreateTexture(unk_10c78b7c, unk_10c78b78, 1,
            D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &GlowTextures[8])))
        return 0;

    if (DeviceIdentifier.VendorId == VENDOR_ATI
        && (DeviceIdentifier.DeviceId == 0x514c || DeviceIdentifier.DeviceId == 0x4242
            || DeviceIdentifier.DeviceId == 0x4243 || DeviceIdentifier.DeviceId == 0x516c
            || DeviceIdentifier.DeviceId == 0x4966 || DeviceIdentifier.DeviceId == 0x4967
            || DeviceIdentifier.DeviceId == 0x496e || DeviceIdentifier.DeviceId == 0x496f
            || DeviceIdentifier.DeviceId == 0x5961 || DeviceIdentifier.DeviceId == 0x5941
            || DeviceIdentifier.DeviceId == 0x5940 || DeviceIdentifier.DeviceId == 0x5960
            || DeviceIdentifier.DeviceId == 0x5964 || DeviceIdentifier.DeviceId == 0x54dd
            || DeviceIdentifier.DeviceId == 0x5c61 || DeviceIdentifier.DeviceId == 0x5c63)) {
        if (FAILED(GetDevice()->CreateTexture(unk_10c78bc0, unk_10c78bc0, 1,
                D3DUSAGE_RENDERTARGET, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &ScratchTexture)))
            return 0;
        if (FAILED(ScratchTexture->GetSurfaceLevel(0, &ScratchSurface)))
            return 0;
    }
    for (INT SurfaceIndex = 0; SurfaceIndex < 2; SurfaceIndex++)
        GetDevice()->CreateRenderTarget(8, 8, D3DFMT_X8R8G8B8, D3DMULTISAMPLE_NONE, 1,
            &QuerySurfaces[SurfaceIndex]);

    SetDefaultShaderConstants();
    unk_30ea8 = this;
    CreatePixelShaderFromCode(PixelShaderCode_10c4e0e4, &PixelShaders[14]);
    CreatePixelShaderFromCode(PixelShaderCode_10c4e11c, &PixelShaders[0]);
    CreatePixelShaderFromCode(PixelShaderCode_10c4e1d8, &PixelShaders[1]);
    CreatePixelShaderFromCode(PixelShaderCode_10c4e278, &PixelShaders[2]);
    CreatePixelShaderFromCode(PixelShaderCode_10c4e328, &PixelShaders[3]);
    CreatePixelShaderFromCode(PixelShaderCode_10c4e3d8, &PixelShaders[4]);
    CreatePixelShaderFromCode(PixelShaderCode_10c4e438, &PixelShaders[5]);
    CreatePixelShaderFromCode(PixelShaderCode_10c4e438, &PixelShaders[6]);
    CreatePixelShaderFromCode(PixelShaderCode_10c4e508, &PixelShaders[7]);
    CreatePixelShaderFromCode(PixelShaderCode_10c4e5b8, &PixelShaders[8]);
    CreatePixelShaderFromCode(PixelShaderCode_10c4e668, &PixelShaders[12]);
    CreatePixelShaderFromCode(PixelShaderCode_10c4e6c8, &PixelShaders[13]);
    CreatePixelShaderFromCode(PixelShaderCode_10c4e738, &PixelShaders[9]);
    CreatePixelShaderFromCode(PixelShaderCode_10c4e788, &PixelShaders[10]);
    CreatePixelShaderFromCode(PixelShaderCode_10c4e7e8, &PixelShaders[11]);
    CreatePixelShaderFromCode(PixelShaderCode_10c4e830, &PixelShaders[15]);
    CreatePixelShaderFromCode(PixelShaderCode_10c4e898, &PixelShaders[16]);
    CreatePixelShaderFromCode(PixelShaderCode_10c4e920, &PixelShaders[17]);
    CreatePixelShaderFromCode(PixelShaderCode_10c4e9b8, &PixelShaders[18]);
    CreatePixelShaderFromCode(PixelShaderCode_10c4ea5c, &PixelShaders[19]);
    CreatePixelShaderFromCode(PixelShaderCode_10c4ea78, &PixelShaders[20]);
    CreatePixelShaderFromCode(PixelShaderCode_10c4eb10, &PixelShaders[21]);
    CreatePixelShaderFromCode(PixelShaderCode_10c4ebb8, &PixelShaders[22]);
    CreatePixelShaderFromCode(PixelShaderCode_10c4ebd4, &PixelShaders[23]);
    CreatePixelShaderFromCode(PixelShaderCode_10c4ec00, &PixelShaders[24]);
    CreatePixelShaderFromCode(PixelShaderCode_10c4ecd8, &PixelShaders[25]);
    CreatePixelShaderFromCode(PixelShaderCode_10c4ed00, &PixelShaders[26]);
    CreatePixelShaderFromCode(PixelShaderCode_10c4ed78, &PixelShaders[27]);
    CreatePixelShaderFromCode(PixelShaderCode_10c4edd0, &PixelShaders[28]);
    CreatePixelShaderFromCode(PixelShaderCode_10c4ee28, &PixelShaders[29]);
    CreatePixelShaderFromCode(PixelShaderCode_10c4eea0, &PixelShaders[30]);
    CreatePixelShaderFromCode(PixelShaderCode_10c4ef08, &PixelShaders[31]);
    CreatePixelShaderFromCode(PixelShaderCode_10c4ef68, &PixelShaders[32]);
    CreatePixelShaderFromCode(PixelShaderCode_10c4efe0, &PixelShaders[33]);
    CreatePixelShaderFromCode(PixelShaderCode_10c4f020, &PixelShaders[34]);
    {
        char Source[] =
            "ps.1.1\n"
            "texcoord t0\n"
            "mov r0.rgb, c0\n"
            "+mov r0.a, t0.b";
        ID3DXBuffer *Compiled;
        D3DXAssembleShader(Source, strlen(Source), 0, 0, &Compiled, 0);
        PixelShaders[35] = 0xffffffff;
        GetDevice()->CreatePixelShader((const DWORD *)Compiled->GetBufferPointer(),
            &PixelShaders[35]);
    }
    DWORD Declaration[] = {0x20000000, 0x40020000, 0x40020001, 0xffffffff};
    CreateVertexShaderFromCode(Declaration, VertexShaderCode_10c4e018, &VertexShaderHandle);

    GetDevice()->SetRenderState(D3DRS_ZENABLE, 1);
    GetDevice()->SetRenderState(D3DRS_SHADEMODE, D3DSHADE_GOURAUD);
    GetDevice()->SetRenderState(D3DRS_SPECULARENABLE, 0);
    GetDevice()->SetRenderState(D3DRS_DITHERENABLE, 1);
    GetDevice()->SetRenderState(D3DRS_NORMALIZENORMALS, 1);
    GetDevice()->SetRenderState(D3DRS_RANGEFOGENABLE, UseRangeFog != 0);
    if (UseVertexFog)
        GetDevice()->SetRenderState(D3DRS_FOGVERTEXMODE, D3DFOG_LINEAR);
    else
        GetDevice()->SetRenderState(D3DRS_FOGTABLEMODE, D3DFOG_LINEAR);
    GetDevice()->SetRenderState(D3DRS_CLIPPING, 1);

    {
        D3DMATERIAL8 Material;
        appMemzero(&Material, sizeof(Material));
        Material.Ambient.r = 1.f;
        Material.Ambient.g = 1.f;
        Material.Ambient.b = 1.f;
        Material.Ambient.a = 1.f;
        Material.Diffuse.r = 1.f;
        Material.Diffuse.g = 1.f;
        Material.Diffuse.b = 1.f;
        Material.Diffuse.a = 1.f;
        Material.Specular.r = 1.f;
        Material.Specular.g = 1.f;
        Material.Specular.b = 1.f;
        Material.Specular.a = 1.f;
        Material.Power = 0.f;
        GetDevice()->SetMaterial(&Material);
    }
    GetDevice()->SetRenderState(D3DRS_EMISSIVEMATERIALSOURCE, D3DMCS_COLOR1);
    GetDevice()->SetRenderState(D3DRS_SPECULARMATERIALSOURCE, D3DMCS_MATERIAL);
    if (!(DeviceCaps8.VertexProcessingCaps & D3DVTXPCAPS_MATERIALSOURCE7)) {
        GetDevice()->SetRenderState(D3DRS_DIFFUSEMATERIALSOURCE, D3DMCS_MATERIAL);
        GetDevice()->SetRenderState(D3DRS_AMBIENTMATERIALSOURCE, D3DMCS_MATERIAL);
    } else {
        GetDevice()->SetRenderState(D3DRS_DIFFUSEMATERIALSOURCE, D3DMCS_COLOR2);
        GetDevice()->SetRenderState(D3DRS_AMBIENTMATERIALSOURCE, D3DMCS_COLOR2);
    }

    for (DWORD Stage = 0; Stage < Min<DWORD>(DeviceCaps8.MaxSimultaneousTextures, 8); Stage++) {
        GetDevice()->SetTextureStageState(Stage, D3DTSS_BORDERCOLOR, 0);
        BorderColors[Stage] = 0;
    }

    LevelOfAnisotropy = Max<DWORD>(1, Min<DWORD>(DeviceCaps8.MaxAnisotropy, LevelOfAnisotropy));
    FLOAT MipBias = DefaultTexMipBias;
    for (INT StageIndex = 0; StageIndex < (INT)DeviceCaps8.MaxTextureBlendStages; StageIndex++) {
        GetDevice()->SetTextureStageState(StageIndex, D3DTSS_MIPMAPLODBIAS,
            *(DWORD *)&MipBias);
        GetDevice()->SetTextureStageState(StageIndex, D3DTSS_MAGFILTER,
            LevelOfAnisotropy > 1 ? D3DTEXF_ANISOTROPIC : D3DTEXF_LINEAR);
        GetDevice()->SetTextureStageState(StageIndex, D3DTSS_MINFILTER,
            LevelOfAnisotropy > 1 ? D3DTEXF_ANISOTROPIC : D3DTEXF_LINEAR);
        GetDevice()->SetTextureStageState(StageIndex, D3DTSS_MIPFILTER,
            UseMipmaps ? (UseTrilinear ? D3DTEXF_LINEAR : D3DTEXF_POINT) : D3DTEXF_NONE);
        GetDevice()->SetTextureStageState(StageIndex, D3DTSS_MAXANISOTROPY,
            LevelOfAnisotropy);
    }

    Viewport->ResizeViewport((Fullscreen ? BLIT_Fullscreen : 0) | BLIT_Direct3D, NewX, NewY,
        SaveSize);
    DeferredState.Init(this);
    UpdateGamma(Viewport);
    Viewport->unk_150 = 0;
    return 1;
}
