// device_set_res.h -- the Direct3D render device as its display mode change uses it
//
// The names of the settings up to 0x4138 are those the device registers with the script. The
// capabilities, the adapter identifier and the present parameters are Direct3D 8 structures at the
// offsets the code reads. The names of the render targets, the shaders and the remaining members
// are invented.
#ifndef VERSUS_D3D_DEVICE_SET_RES_H
#define VERSUS_D3D_DEVICE_SET_RES_H

#include "../build.h"
#include "../lib/directx/d3d8_device.h"
#include "../core/memory_allocator.h"
#include "../core/arrays.h"

// The breakpoint instruction, an intrinsic of this compiler.
extern "C" void __cdecl __debugbreak(void);
#pragma intrinsic(__debugbreak)

const DWORD D3DSHADE_GOURAUD = 2;
const DWORD D3DFOG_LINEAR = 3;
const DWORD D3DMCS_MATERIAL = 0;
const DWORD D3DMCS_COLOR1 = 1;
const DWORD D3DMCS_COLOR2 = 2;
const DWORD D3DCREATE_FPU_PRESERVE = 0x02;
const DWORD D3DCREATE_SOFTWARE_VERTEXPROCESSING = 0x20;
const DWORD D3DCREATE_HARDWARE_VERTEXPROCESSING = 0x40;
const DWORD D3DCREATE_MIXED_VERTEXPROCESSING = 0x80;
const DWORD D3DPRESENTFLAG_LOCKABLE_BACKBUFFER = 1;
const DWORD D3DPRESENT_INTERVAL_ONE = 1;
const DWORD D3DPRESENT_INTERVAL_IMMEDIATE = 0x80000000;
const DWORD D3DDEVCAPS_HWTRANSFORMANDLIGHT = 0x10000;
const DWORD D3DVTXPCAPS_MATERIALSOURCE7 = 2;

// The device interface that lib/directx/d3d8_interfaces.h begins, continued as far as it is used
const DWORD BLIT_Fullscreen = 0x01;
const DWORD BLIT_Direct3D = 0x10;

class UViewport {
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
    virtual UBOOL ResizeViewport(DWORD BlitFlags, INT NewX, INT NewY, UBOOL bSaveSize);
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual HWND GetWindow();

    BYTE unk_004[0xe0 - 0x4];
    UBOOL UseReferenceRasterizer;               // 0xe0
    BYTE unk_0e4[0x150 - 0xe4];
    INT unk_150;                                // 0x150
};

class UD3DRenderDevice;

// What the device was last told and what it is to be told next.
class FD3DDeferredState {
public:
    void Init(UD3DRenderDevice *InRenDev);

    BYTE unk_0000[0x11c8];
};

INT GetFormatBPP(D3DFORMAT Format);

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
    virtual void Slot14();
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
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Flush(UViewport *Viewport);
    virtual void Slot31();
    virtual void Slot32();
    virtual void UpdateGamma(UViewport *Viewport);

    void ReleaseResources();
    IDirect3DDevice8 *GetDevice() const { return Direct3DDevice8; }
    void ReleaseShaders();
    void SetDefaultShaderConstants();
    void CreatePixelShaderFromAsm(const char *Source, DWORD *Handle);
    void CreatePixelShaderFromCode(const DWORD *Function, DWORD *Handle);
    __forceinline void CreateVertexShaderFromCode(const DWORD *Declaration, const DWORD *Function,
        DWORD *Handle)
    {
        if (*Handle == 0xffffffff) {
            if (FAILED(Direct3DDevice8->CreateVertexShader(Declaration, Function, Handle, 0)))
                __debugbreak();
        }
    }

    BYTE unk_00004[0x34 - 0x4];
    FString Description;                        // 0x34
    INT DescFlags;                              // 0x40
    BYTE unk_00044[0x5c - 0x44];
    UBOOL UseStencil;                           // 0x5c
    UBOOL Use16bit;                             // 0x60
    BYTE unk_00064[0x40cc - 0x64];
    UBOOL UseTrilinear;                         // 0x40cc
    UBOOL UseMipmaps;                           // 0x40d0
    UBOOL UseVSync;                             // 0x40d4
    UBOOL UseHardwareTL;                        // 0x40d8
    UBOOL UseHardwareVS;                        // 0x40dc
    BYTE unk_040e0[0x40f4 - 0x40e0];
    UBOOL UseTripleBuffering;                   // 0x40f4
    BYTE unk_040f8[0x4104 - 0x40f8];
    UBOOL UseVertexFog;                         // 0x4104
    UBOOL UseRangeFog;                          // 0x4108
    BYTE unk_0410c[0x4128 - 0x410c];
    INT LevelOfAnisotropy;                      // 0x4128
    BYTE unk_0412c[0x4130 - 0x412c];
    FLOAT DefaultTexMipBias;                    // 0x4130
    BYTE unk_04134[0x4138 - 0x4134];
    INT DesiredRefreshRate;                     // 0x4138
    D3DCAPS8 DeviceCaps8;                       // 0x413c
    D3DADAPTER_IDENTIFIER8 DeviceIdentifier;    // 0x4210
    BYTE unk_0463c[0x4644 - 0x463c];
    TArray<D3DDISPLAYMODE> DisplayFormats;      // 0x4644
    D3DFORMAT RenderTargetFormat;               // 0x4650
    D3DFORMAT DepthFormat;                      // 0x4654
    BYTE unk_04658[0x4668 - 0x4658];
    INT AvailableTextureMemory;                 // 0x4668
    BYTE unk_0466c[0x4678 - 0x466c];
    INT AdapterNumber;                          // 0x4678
    INT unk_0467c;                              // 0x467c
    UBOOL IsFullscreen;                         // 0x4680
    BYTE unk_04684[0x4688 - 0x4684];
    INT PixelBytes;                             // 0x4688
    BYTE unk_0468c[0x4694 - 0x468c];
    INT RefreshRate;                            // 0x4694
    BYTE unk_04698[0x469c - 0x4698];
    INT DesktopColorBits;                       // 0x469c
    IDirect3D8 *Direct3D8;                      // 0x46a0
    IDirect3DDevice8 *Direct3DDevice8;  // 0x46a4
    D3DPRESENT_PARAMETERS PresentParms;         // 0x46a8
    BYTE unk_046dc[0x2fb58 - 0x46dc];
    FD3DDeferredState DeferredState;            // 0x2fb58
    DWORD BorderColors[8];                      // 0x30d20
    BYTE unk_30d40[0x30e1c - 0x30d40];
    IDirect3DSurface8 *BackBuffer;              // 0x30e1c
    IDirect3DSurface8 *DepthBuffer;             // 0x30e20
    IDirect3DTexture8 *ScreenTexture;           // 0x30e24
    IDirect3DSurface8 *ScreenSurface;           // 0x30e28
    IDirect3DSurface8 *ShadowDepthSurface;      // 0x30e2c
    IDirect3DTexture8 *ShadowMaps[4];           // 0x30e30
    IDirect3DTexture8 *ShadowDepthRamp;         // 0x30e40
    DWORD ShadowPixelShaders[6];                // 0x30e44
    IDirect3DTexture8 *HeatTexture;             // 0x30e5c
    IDirect3DSurface8 *HeatDepthSurface;        // 0x30e60
    IDirect3DTexture8 *HeatBlurTexture;         // 0x30e64
    IDirect3DTexture8 *GlowTextures[9];         // 0x30e68
    IDirect3DTexture8 *ScratchTexture;          // 0x30e8c
    IDirect3DSurface8 *ScratchSurface;          // 0x30e90
    IDirect3DSurface8 *QuerySurfaces[2];        // 0x30e94
    BYTE unk_30e9c[0x30ea4 - 0x30e9c];
    IDirect3DTexture8 *ShadowColorTexture;      // 0x30ea4
    UD3DRenderDevice *unk_30ea8;                // 0x30ea8
    BYTE unk_30eac[0x30f2c - 0x30eac];
    DWORD VertexShaderHandle;                   // 0x30f2c
    DWORD PixelShaders[36];                     // 0x30f30
};

#endif
