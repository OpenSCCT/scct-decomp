// versus_d3d_device_detail.h -- the parts of the Direct3D render device that start it, set its
// display mode, report the video card, drop cached resources and set the gamma ramp
//
// Member names the device registers with its configuration are original. The surfaces, textures
// and shaders after the statistics carry invented names or the offset.
#ifndef VERSUS_D3D_DEVICE_DETAIL_H
#define VERSUS_D3D_DEVICE_DETAIL_H

#include "versus_build.h"
#include "versus_d3d8_device.h"
#include "versus_malloc.h"
#include "versus_arrays.h"

struct _D3DGAMMARAMP {
    WORD red[256];
    WORD green[256];
    WORD blue[256];
};

const DWORD D3DSGR_CALIBRATE = 1;
const DWORD D3DCAPS2_FULLSCREENGAMMA = 0x20000;

// The colour controls of the client that owns the viewport.
class UClient {
public:
    BYTE unk_00[0x70];
    FLOAT Brightness;
    FLOAT Contrast;
    FLOAT Gamma;
};

// An array that can drop its items and keep its memory.
template<class T> class TReusedArray : public TArray<T> {
public:
    void Reset()
    {
        for (INT i = 0; i < ArrayNum; i++)
            (&(*this)(i))->~T();
        ArrayNum = 0;
    }
};

struct FViewportResources {
    BYTE unk_00[0x8];
    INT unk_08;
    INT unk_0c;
    BYTE unk_10[0x94 - 0x10];
    TReusedArray<DWORD> unk_94;
};

struct FViewportOwner {
    BYTE unk_00[0x7c];
    FViewportResources *unk_7c;
};

class UViewport {
public:
    UClient *GetOuterUClient() const
    {
        return Outer;
    }

    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual UBOOL ResizeViewport(DWORD BlitFlags, INT NewX, INT NewY, UBOOL SaveSize);
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual HWND GetWindow();

    BYTE unk_04[0x14];
    UClient *Outer;
    BYTE unk_1c[0x68 - 0x1c];
    FViewportOwner *unk_68;
    BYTE unk_6c[0xe0 - 0x6c];
    UBOOL UseReferenceDevice;
    BYTE unk_e4[0x150 - 0xe4];
    UBOOL unk_150;
};

class FD3DResource {
public:
    virtual ~FD3DResource();
};

// A vertex shader of the device. The names are those of the recorded destructor.
struct UnnamedRecord_6a790 {
    ~UnnamedRecord_6a790();
};

// A pixel shader of the device; its destructor only takes it off the device's list.
class UnnamedNode_6ab90 {
public:
    ~UnnamedNode_6ab90()
    {
        Unlink();
    }

    void Unlink();
};

class FD3DDynamicStream;
class UD3DRenderDevice;

// The statistics the device registers.
class FD3DStats {
public:
    void Init();

    INT unk_00[54];
};

// The device's record of the render states it has set and those it wants.
class FD3DDeferredState {
public:
    void Init(UD3DRenderDevice *InRenDev);

    BYTE unk_00[0x11c8];
};

class UD3DRenderDevice {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual UBOOL Init();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual UBOOL SetRes(UViewport *Viewport, INT NewX, INT NewY, UBOOL Fullscreen,
                         INT ColorBytes, UBOOL SaveSize);
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void SetShadowDetail(UViewport *Viewport, INT Detail);
    virtual void Slot25();
    virtual INT GetDefaultDetail(UViewport *Viewport);
    virtual INT GetDefaultTextureDetail(UViewport *Viewport);
    virtual void Slot28();
    virtual void Exit(UViewport *Viewport);
    virtual void Flush(UViewport *Viewport);
    virtual void FlushResource(unsigned __int64 CacheId);
    virtual void Slot32();
    virtual void UpdateGamma(UViewport *Viewport);

    DWORD __stdcall GetVideoMemory();
    FD3DResource *GetCachedResource(unsigned __int64 CacheId);
    void ReleaseResources();
    void ReleaseShaders();
    void SetDefaultShaderConstants();
    void CreatePixelShaderFromAsm(const char *Source, DWORD *Handle);
    void CreatePixelShaderFromCode(DWORD *Handle, const DWORD *Function);

    BYTE unk_04[0x34 - 0x4];
    FString Description;
    INT DescFlags;
    UBOOL HighDetailActors;
    UBOOL SuperHighDetailActors;
    UBOOL DetailTextures;
    UBOOL PrecacheOnFlip;
    UBOOL SupportsCubemaps;
    UBOOL unk_58;
    UBOOL UseStencil;
    UBOOL Use16bit;
    UBOOL Use16bitTextures;
    UBOOL unk_68;
    UBOOL unk_6c;
    BYTE unk_70[0xb0 - 0x70];
    FD3DResource *ResourceList;
    FD3DResource *ResourceHash[4096];
    UnnamedRecord_6a790 *VertexShaders;
    UnnamedNode_6ab90 *PixelShaders;
    FD3DDynamicStream *DynamicStreams[3];
    UBOOL UsePrecaching;
    UBOOL UseTrilinear;
    UBOOL unk_40d0;
    UBOOL UseVSync;
    UBOOL UseHardwareTL;
    UBOOL UseHardwareVS;
    UBOOL UseCubemaps;
    UBOOL SupportsMipCubeMap;
    UBOOL SupportsDXT1;
    UBOOL SupportsDXT3;
    UBOOL SupportsDXT5;
    UBOOL UseTripleBuffering;
    UBOOL ReduceMouseLag;
    UBOOL unk_40fc;
    UBOOL unk_4100;
    UBOOL UseTableFog;
    UBOOL UseRangeFog;
    UBOOL CheckForOverflow;
    UBOOL UseNPatches;
    UBOOL DecompressTextures;
    BYTE unk_4118[0x4];
    INT AdapterNumber;
    INT FirstColoredMip;
    INT MaxPixelShaderVersion;
    INT LevelOfAnisotropy;
    BYTE unk_412c[0x4];
    FLOAT DefaultMipBias;
    BYTE unk_4134[0x4];
    UINT DesiredRefreshRate;
    D3DCAPS8 Caps;
    D3DADAPTER_IDENTIFIER8 Identifier;
    BYTE unk_463c[0x4644 - 0x463c];
    TArray<D3DDISPLAYMODE> DisplayModes;
    D3DFORMAT RenderTargetFormat;
    D3DFORMAT DepthFormat;
    DWORD unk_4658;
    BYTE unk_465c[0x4664 - 0x465c];
    INT PixelShaderVersion;
    UINT AvailableTextureMemory;
    TArray<D3DADAPTER_IDENTIFIER8> Adapters;
    INT Adapter;
    INT unk_467c;
    UBOOL IsFullscreen;
    BYTE unk_4684[0x4688 - 0x4684];
    INT ColorBytes;
    BYTE unk_468c[0x4694 - 0x468c];
    UINT RefreshRate;
    BYTE unk_4698[0x469c - 0x4698];
    INT DesktopColorBits;
    IDirect3D8 *Direct3D8;
    IDirect3DDevice8 *Direct3DDevice8;
    D3DPRESENT_PARAMETERS PresentParms;
    BYTE unk_46dc[0x4718 - 0x46dc];
    DWORD unk_4718;
    DWORD unk_471c;
    BYTE unk_4720[0x47b0 - 0x4720];
    DWORD *unk_47b0;
    BYTE unk_47b4[0x2fb4c - 0x47b4];
    TArray<BYTE> OverflowBuffer;
    FD3DDeferredState DeferredState;
    DWORD unk_30d20[8];
    FD3DStats Stats;
    BYTE unk_30e18[0x30e1c - 0x30e18];
    IDirect3DSurface8 *BackBuffer;
    IDirect3DSurface8 *DepthBuffer;
    IDirect3DTexture8 *ScreenTexture;
    IDirect3DSurface8 *ScreenSurface;
    IDirect3DSurface8 *ShadowDepthSurface;
    IDirect3DTexture8 *ShadowTextures[4];
    IDirect3DTexture8 *DepthRampTexture;
    DWORD ShadowPixelShaders[6];
    IDirect3DTexture8 *unk_30e5c;
    IDirect3DSurface8 *unk_30e60;
    IDirect3DTexture8 *BlurSourceTexture;
    IDirect3DTexture8 *BlurTextures[9];
    IDirect3DTexture8 *unk_30e8c;
    IDirect3DSurface8 *unk_30e90;
    IDirect3DSurface8 *unk_30e94[2];
    BYTE unk_30e9c[0x30ea4 - 0x30e9c];
    IDirect3DTexture8 *ShadowColorTexture;
    UD3DRenderDevice *unk_30ea8;
    DWORD unk_30eac[32];
    DWORD unk_30f2c;
    DWORD PixelShaderHandles[36];
};

#endif
