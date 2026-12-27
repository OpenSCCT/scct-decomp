// d3d_render_device.h -- UD3DRenderDevice, the Direct3D 9 render device
//
// The settings carry the names of their configuration keys. The other member names are invented where no
// comment says more; unk_ stands for a member whose meaning nobody has found.
#ifndef CAMPAIGN_D3D_D3D_RENDER_DEVICE_H
#define CAMPAIGN_D3D_D3D_RENDER_DEVICE_H

#include "../core/mem_cache.h"
#include "../engine/editor_globals.h"
#include "../lib/directx/d3d9_device.h"
#include "pixel_shader_family.h"
#include "../engine/viewport.h"
#include "../materials/shader_materials.h"
#include "../render/render_device.h"
#include "d3d_render_interface.h"

class FD3DDynamicIndexBuffer;
class FD3DDynamicVertexStream;
class FD3DIndexBuffer;
class FD3DResource;
class FD3DVertexStream;
class UECanvas;

class FD3DMultiGpu;
class UClient;

// Several copies of each render target that take turns, one for each pass, on machines where the passes would
// otherwise wait for each other. All names are invented. 0x1c bytes.
class FD3DTargetRing {
public:
    UINT Count;                             // 0x0
    UINT Current;                           // 0x4
    IDirect3DDevice9 *Device;               // 0x8
    BYTE unk_c[0x4];
    void *First;                            // 0x10: a list of 12 bytes an entry
    void *Last;
    void *End;

    FD3DTargetRing(UINT InCount, IDirect3DDevice9 *InDevice) : Count(InCount), Current(0), Device(InDevice)
    {
        First = 0;
        Last = 0;
        End = 0;
    }
    ~FD3DTargetRing();                                                              // 0x388860

    void Add(IDirect3DTexture9 **Texture, IDirect3DSurface9 **Surface);             // 0x38ac70
    void Forget(IDirect3DTexture9 **Texture);                                       // 0x388930
    void Advance();                                                                 // 0x385c30
};

// One bit for each option that is set. The name is invented.
DWORD PackOptions(const UBOOL *Options, INT Count);                                 // 0x3a39f0

struct FD3DMultiSampleMode {
    D3DMULTISAMPLE_TYPE Type;
    DWORD Quality;

    FD3DMultiSampleMode(D3DMULTISAMPLE_TYPE InType, DWORD InQuality) : Type(InType), Quality(InQuality) {}
};

// The render states that wait for the next draw call. The order is that of the table of their Direct3D numbers
// at 0x1122ff88; the names are those of Direct3D.
enum ED3DRenderState {
    D3DSI_FillMode, D3DSI_CullMode, D3DSI_ColorWriteEnable, D3DSI_ZEnable, D3DSI_ZWriteEnable, D3DSI_ZFunc,
    D3DSI_BlendOp, D3DSI_SrcBlend, D3DSI_DestBlend, D3DSI_AlphaTestEnable, D3DSI_AlphaBlendEnable, D3DSI_AlphaFunc,
    D3DSI_AlphaRef, D3DSI_SlopeScaleDepthBias, D3DSI_DepthBias, D3DSI_SeparateAlphaBlendEnable, D3DSI_SrcBlendAlpha,
    D3DSI_DestBlendAlpha, D3DSI_TextureFactor, D3DSI_PointSize, D3DSI_StencilEnable, D3DSI_StencilFail,
    D3DSI_StencilZFail, D3DSI_StencilPass, D3DSI_StencilFunc, D3DSI_StencilRef, D3DSI_StencilMask,
    D3DSI_StencilWriteMask,
    D3DSI_Count
};

// The same for the sampler states (table at 0x1122fff8).
enum ED3DSamplerState {
    D3DSI_AddressU, D3DSI_AddressV, D3DSI_AddressW, D3DSI_BorderColor, D3DSI_MagFilter, D3DSI_MinFilter
};

// The same for the states of a texture stage.
enum ED3DStageState {
    D3DSI_TextureTransformFlags = 6
};

// A state that reaches the device when something is drawn. Changed states form a list. Invented names.
struct FD3DState {
    DWORD Value;
    FD3DState *Next;            // 0 while the state is not in the list

    FD3DState() : Value(0), Next(0) {}

    void Set(DWORD NewValue, FD3DState *&Changed)
    {
        Value = NewValue;
        if (!Next) {
            Next = Changed;
            Changed = this;
        }
    }
};

struct FD3DStreamSource {
    IDirect3DVertexBuffer9 *Buffer;
    UINT Stride;

    FD3DStreamSource() : Buffer(0), Stride(0) {}
    FD3DStreamSource(IDirect3DVertexBuffer9 *InBuffer, UINT InStride) : Buffer(InBuffer), Stride(InStride) {}

    bool operator!=(const FD3DStreamSource &Other) const { return Buffer != Other.Buffer || Stride != Other.Stride; }
};

extern const FMatrix24 GIdentityTransform;              // 0x111c8488: changes nothing; the name is invented

// The bits of a number, as the states of the device take them.
inline DWORD FloatBits(FLOAT Value)
{
    return *(DWORD *)&Value;
}

// The numbers and first values of the states: 0x3c0 bytes, filled at the start (0x382030). Invented names.
struct FD3DStateTypes {
    D3DRENDERSTATETYPE RenderStates[D3DSI_Count];       // 0x0
    D3DSAMPLERSTATETYPE SamplerStates[6];               // 0x70
    D3DTEXTURESTAGESTATETYPE StageStates[7];            // 0x88
    DWORD RenderDefaults[D3DSI_Count];                  // 0xa4
    DWORD SamplerDefaults[16][8];                       // 0x114
    DWORD StageDefaults[4][8];                          // 0x314
    bool HasRenderState[D3DSI_Count];                   // 0x394
    bool HasSamplerState[6];                            // 0x3b0
    bool HasStageState[7];                              // 0x3b6

    FD3DStateTypes();                                   // 0x382030
};

extern D3DPRESENT_PARAMETERS GD3DPresentParameters;     // 0x1122ff48
extern FD3DStateTypes GD3DStateTypes;                   // 0x1122ff88
extern FD3DState GD3DStateListEnd;                      // 0x11230348: the last one of each list

// All states that wait for the next draw call. The name is invented.
struct FD3DStateCache {
    FD3DState *ChangedRenderStates;         // 0x0
    FD3DState *ChangedSamplerStates;        // 0x4
    FD3DState *ChangedStageStates;          // 0x8
    FD3DState RenderStates[D3DSI_Count];    // 0xc
    FD3DState SamplerStates[16][8];         // 0xec
    FD3DState StageStates[4][8];            // 0x4ec
    DWORD DeviceRenderStates[D3DSI_Count];  // 0x5ec: what the device has
    DWORD DeviceSamplerStates[16][8];       // 0x65c
    DWORD DeviceStageStates[4][8];          // 0x85c
    FD3DStreamSource Streams[4];            // 0x8dc
    FD3DStreamSource DeviceStreams[4];      // 0x8fc
    IDirect3DIndexBuffer9 *IndexBuffer;     // 0x91c
    IDirect3DIndexBuffer9 *DeviceIndexBuffer;       // 0x920
    IDirect3DBaseTexture9 *Textures[16];    // 0x924
    UINT StreamCount;                       // 0x964
    UINT DeviceStreamCount;                 // 0x968
    INT BaseVertexIndex;                    // 0x96c
    INT DeviceBaseVertexIndex;              // 0x970
    IDirect3DVertexShader9 *VertexShader;   // 0x974
    IDirect3DVertexShader9 *DeviceVertexShader;     // 0x978
    IDirect3DVertexDeclaration9 *VertexDeclaration; // 0x97c
    IDirect3DVertexDeclaration9 *DeviceVertexDeclaration;   // 0x980
    IDirect3DPixelShader9 *DevicePixelShader;       // 0x984

    __forceinline FD3DStateCache() {}
};

class UD3DRenderDevice : public URenderDevice {
public:
    UD3DRenderDevice();                                     // 0x388a20

    virtual UBOOL Init();
    virtual UBOOL SetRes(UViewport *Viewport, INT NewX, INT NewY, UBOOL Fullscreen, INT ColorBytes);
    virtual void Exit();
    virtual void CloseViewport(UViewport *Viewport);
    virtual void VirtualSlot29();
    virtual void Flush(UViewport *Viewport);
    virtual void SetGamma(UViewport *Viewport, INT unused_1, INT unused_2);
    virtual void RestoreGamma();
    virtual void UpdateGamma(UViewport *Viewport);
    virtual void SaveSettings();
    virtual bool VirtualSlot35();
    virtual bool VirtualSlot36();
    virtual UBOOL SupportsShaderModel3();
    virtual bool VirtualSlot38();
    virtual bool VirtualSlot39();
    virtual UBOOL VirtualSlot40();
    virtual UBOOL VirtualSlot41();
    virtual void SetHWShadowMapping(bool Enable);
    virtual void SetVSync(bool Enable);
    virtual UBOOL GetHWShadowMapping();
    virtual UBOOL GetVSync();
    virtual void VirtualSlot46(bool Value);
    virtual void ToggleShaderLevel();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual bool VirtualSlot56();
    virtual void VirtualSlot57();
    virtual FRenderInterface *Lock(UViewport *Viewport, BYTE *HitData, INT *HitSize);
    virtual void Unlock(FRenderInterface *RI);
    virtual void Present(UViewport *Viewport, UBOOL Wait);
    virtual void FlushAllResources();
    virtual void ReadPixels(UViewport *Viewport, FColor *Pixels);       // slot 62, the name is invented
    virtual FString VirtualSlot63(INT, INT, INT &Size);
    virtual INT VirtualSlot64();
    virtual bool ShowScreen(const TCHAR *Filename, INT, INT, INT);       // slot 65, the name is invented
    virtual void OpenVideo(UCanvas *Canvas, const ANSICHAR *FileName, INT Option1, INT Option2, INT Option3, INT Option4);
    virtual void CloseVideo(UCanvas *Canvas);
    virtual void GotoVideoFrame(UCanvas *Canvas, INT Frame);
    virtual void DrawVideo(UCanvas *Canvas, INT);                       // slot 69, the name is invented
    virtual void StartVideo(UCanvas *Canvas, INT PosX, INT PosY, UBOOL Centered);
    virtual void StopVideo(UCanvas *Canvas, INT unused_1);
    virtual void VirtualSlot72(INT);
    virtual void DrawQuad(FLOAT X0, FLOAT Y0, FLOAT X1, FLOAT Y1, FLOAT U0, FLOAT V0, FLOAT U1, FLOAT V1, FLOAT R,
                          FLOAT G, FLOAT B);                            // slot 73, the name is invented
    virtual void GetDisplayModes(TArray<FString> &Names);
    virtual void SetShaderLevel(INT Level);
    virtual void GetMultiSampleNames(TArray<FString> &Names);
    virtual void SetMultiSampleMode(INT Index);
    virtual void VirtualSlot78(bool Value);
    virtual void SetAnisotropy(DWORD Level);
    virtual DWORD GetMaxAnisotropy();
    virtual void VirtualSlot81(INT, INT);
    virtual void VirtualSlot82(bool Value);
    virtual INT VirtualSlot83();
    virtual INT VirtualSlot84();
    virtual INT GetVideoMemory();                                       // slot 85, the name is invented
    virtual UBOOL VirtualSlot86();
    virtual void VirtualSlot87(bool Value);
    virtual void VirtualSlot88(bool Value);
    virtual void VirtualSlot89(bool Value);
    virtual void VirtualSlot90(bool Value);
    virtual bool VirtualSlot91();
    virtual UBOOL SupportsTextureFormat(ETextureFormat Format);
    virtual bool IsVideoVisible();

    FD3DResource *GetCachedResource(QWORD CacheId);         // 0x37f770
    void FlushCachedResource(QWORD CacheId);                // 0x37f7b0
    void SetQuadStreams();                                      // 0x381870, the name is invented
    void CommitStates();                                    // 0x382910
    void ResetStates();
    void Unk_386c20();
    void Unk_382ed0();
    void SetDefaultStates();                                // 0x384150
    void CreateRenderTargets(INT Width, INT Height);        // 0x38ade0
    void CreateShadowMap();                                 // 0x3818b0
    void CreateBuffers();                                   // 0x382be0
    void CreateVertexShaders();                             // 0x383060
    void SetShaderConstants();                              // 0x383e90
    void CreatePixelShaderFamilies();                       // 0x37ffd0
    void CreateDevice(D3DPRESENT_PARAMETERS *Parameters, HWND Window);              // 0x37fcd0
    void ResetDevice(D3DPRESENT_PARAMETERS *Parameters);    // 0x38a870
    void ReleaseDevice();                                   // 0x38a8b0
    void ReleaseResources();                                // 0x38a2e0
    void ReleaseBuffers();                                  // 0x37fe80
    void ReleaseShaders();                                  // 0x383270
    void ReleaseRenderTargets();                            // 0x389850
    void ReadMultiSampleModes();                            // 0x3883e0
    void ReadDisplayModes();                                // 0x3a3ae0
    void DrawScreenTexture(FLOAT X0, FLOAT Y0, FLOAT X1, FLOAT Y1, FLOAT U0, FLOAT V0, FLOAT U1, FLOAT V1,
                           IDirect3DTexture9 *Texture, FLOAT R, FLOAT G, FLOAT B);          // 0x3868c0
    void DrawGrid(INT Index);                                                               // 0x383db0
    void FinishViewports(UClient *Client);                                                  // 0x381e30
    void DrawStats(UClient *Client);                                                        // 0x385d10
    void FinishMenuViewports(UClient *Client);                                              // 0x385e10
    UBOOL SetGameRes(UViewport *Viewport, INT NewX, INT NewY, UBOOL Fullscreen, INT ColorBytes);    // 0x3a3b70
    void NextPass();                                        // 0x386580
    FD3DVertexStream *CacheVertexStream(FVertexStream *Stream);     // 0x381750
    FD3DIndexBuffer *CacheIndexBuffer(FIndexBuffer *Buffer);        // 0x3817e0

    // The device's copy of a buffer. The editor asks each time.
    FD3DVertexStream *GetVertexStream(FVertexStream *Stream)
    {
        if (!GIsEditor && Stream->unk_10 == RenderInterface.ResourceRevision)
            return (FD3DVertexStream *)Stream->unk_c;
        return CacheVertexStream(Stream);
    }
    FD3DIndexBuffer *GetIndexBuffer(FIndexBuffer *Buffer)
    {
        if (!GIsEditor && Buffer->unk_10 == RenderInterface.ResourceRevision)
            return (FD3DIndexBuffer *)Buffer->unk_c;
        return CacheIndexBuffer(Buffer);
    }

    __forceinline void SetRenderState(INT State, DWORD Value) { States.RenderStates[State].Set(Value, States.ChangedRenderStates); }
    __forceinline void SetSamplerState(INT Stage, INT State, DWORD Value)
    {
        States.SamplerStates[Stage][State].Set(Value, States.ChangedSamplerStates);
    }
    // The filters that the user chose, and the usual ones. The names are invented.
    __forceinline void SetChosenFilters(INT Stage)
    {
        SetSamplerState(Stage, D3DSI_MinFilter, MinFilter);
        SetSamplerState(Stage, D3DSI_MagFilter, MagFilter);
    }
    __forceinline void ResetFilters(INT Stage)
    {
        SetSamplerState(Stage, D3DSI_MinFilter, D3DTEXF_LINEAR);
        SetSamplerState(Stage, D3DSI_MagFilter, D3DTEXF_LINEAR);
    }
    __forceinline void SetStageState(INT Stage, INT State, DWORD Value)
    {
        States.StageStates[Stage][State].Set(Value, States.ChangedStageStates);
    }
    // What the next draw call will have.
    DWORD GetRenderState(INT State) const
    {
        return States.RenderStates[State].Next ? States.RenderStates[State].Value : States.DeviceRenderStates[State];
    }
    DWORD GetSamplerState(INT Stage, INT State) const
    {
        return States.SamplerStates[Stage][State].Next ? States.SamplerStates[Stage][State].Value
                                                       : States.DeviceSamplerStates[Stage][State];
    }
    DWORD GetStageState(INT Stage, INT State) const
    {
        return States.StageStates[Stage][State].Next ? States.StageStates[Stage][State].Value
                                                     : States.DeviceStageStates[Stage][State];
    }
    void SetStreams(const FD3DStreamSource *Sources, UINT Count, IDirect3DIndexBuffer9 *Indices, INT BaseIndex)
    {
        for (UINT i = 0; i < Count; i++)
            States.Streams[i] = Sources[i];
        States.StreamCount = Count;
        States.IndexBuffer = Indices;
        States.BaseVertexIndex = BaseIndex;
    }

    // The names of this and the next one are invented.
    __forceinline void SetVertexShader(INT Index, INT Declaration)
    {
        States.VertexShader = VertexShaders[Index][Declaration];
        States.VertexDeclaration = VertexDeclarations[Declaration];
    }
    __forceinline void SetVertexShader2(INT Index, INT Declaration)
    {
        States.VertexShader = VertexShaders2[Index][Declaration];
        States.VertexDeclaration = VertexDeclarations[Declaration];
    }
    __forceinline void SetVertexShader3(INT Index, INT Declaration)
    {
        States.VertexShader = VertexShaders3[Index][Declaration];
        States.VertexDeclaration = VertexDeclarations[Declaration];
    }
    __forceinline void SetPixelShader(IDirect3DPixelShader9 *Shader)
    {
        if (Shader != States.DevicePixelShader) {
            States.DevicePixelShader = Shader;
            PixelShaders = 0;
            Device->SetPixelShader(Shader);
        }
    }

    __forceinline void SetPlainPixelShader(INT Index)
    {
        IDirect3DPixelShader9 *Shader = PlainPixelShaders[Index];
        if (Shader != States.DevicePixelShader) {
            States.DevicePixelShader = Shader;
            PixelShaders = 0;
            Device->SetPixelShader(Shader);
        }
    }

    __forceinline void SetPlainPixelShader3(INT Index)
    {
        IDirect3DPixelShader9 *Shader = PlainPixelShaders3[Index];
        if (Shader != States.DevicePixelShader) {
            States.DevicePixelShader = Shader;
            PixelShaders = 0;
            Device->SetPixelShader(Shader);
        }
    }

    // Switches a part of the pixel shader on or off. Models 2 and 3 have a shader for each choice. The name is invented.
    __forceinline void SetPixelShaderOption(INT Index, const UBOOL &Value)
    {
        if (ShaderLevel != 2 && ShaderLevel != 3) {
            Device->SetPixelShaderConstantB(Index, &Value, 1);
        } else {
            PixelShaderOptions[Index] = Value;
            PixelShaderChanged = 1;
        }
    }

    // Chooses a pixel shader of model 2, or the shaders with the options where the device has some. The name is invented.
    __forceinline void SetPixelShaderFamily(INT Index)
    {
        IDirect3DPixelShader9 *Shader = PlainPixelShaders2[Index];
        if (Shader != States.DevicePixelShader) {
            States.DevicePixelShader = Shader;
            if (PixelShaderFamilies[Index]) {
                PixelShaders = PixelShaderFamilies[Index];
            } else {
                PixelShaders = 0;
                Device->SetPixelShader(Shader);
            }
            PixelShaderChanged = 1;
        }
    }

    // Moves the coordinates of a texture. The names of this and the next one are invented.
    void SetTextureTransform(INT Index, UTexTransform *Transform)
    {
        if (Transform) {
            Transform->Update(RenderInterface.Viewport->LevelTime);
            SetTextureTransform(Index, Transform->m_transform);
        }
    }
    void SetTextureTransform(INT Index, const FMatrix24 &Transform)
    {
        Device->SetVertexShaderConstantF(12 + Index * 2, Transform.M[0], 2);
        TextureTransforms[Index] = Transform.M[0];
    }
    void ResetTextureTransform(INT Index) { SetTextureTransform(Index, GIdentityTransform); }

    __forceinline void SetVertexShaderConstants(UINT First, const FLOAT *Values, UINT Count)
    {
        Device->SetVertexShaderConstantF(First, Values, Count);
    }
    // The same for one constant.
    __forceinline void SetVertexShaderConstant(UINT Register, FLOAT X, FLOAT Y, FLOAT Z, FLOAT W)
    {
        FLOAT Values[4] = { X, Y, Z, W };
        Device->SetVertexShaderConstantF(Register, Values, 1);
    }
    __forceinline void SetPixelShaderConstant(UINT Register, FLOAT X, FLOAT Y, FLOAT Z, FLOAT W)
    {
        FLOAT Values[4] = { X, Y, Z, W };
        Device->SetPixelShaderConstantF(Register, Values, 1);
    }
    __forceinline void SetPixelShaderConstants(UINT First, const FLOAT *Values, UINT Count)
    {
        Device->SetPixelShaderConstantF(First, Values, Count);
    }

    void SetViewport(const D3DVIEWPORT9 &View) { Device->SetViewport(&View); }
    __forceinline void Clear(DWORD Flags, DWORD Color, FLOAT Depth, DWORD Stencil)
    {
        Device->Clear(0, 0, Flags, Color, Depth, Stencil);
    }

    __forceinline void ClearRect(const D3DRECT &Rect, DWORD Flags, DWORD Color, FLOAT Depth, DWORD Stencil)
    {
        Device->Clear(1, &Rect, Flags, Color, Depth, Stencil);
    }
    void SetTargets(IDirect3DSurface9 *Target, IDirect3DSurface9 *Depth)
    {
        Device->SetRenderTarget(0, Target);
        Device->SetDepthStencilSurface(Depth);
    }

    // Hands the states and the pixel shader that the options choose to the device.
    __forceinline void PrepareDraw()
    {
        CommitStates();
        if (PixelShaders && PixelShaderChanged) {
            Device->SetPixelShader(PixelShaders->GetShader(Device, PackOptions(PixelShaderOptions, 16)));
            PixelShaderChanged = 0;
        }
    }

    __forceinline void DrawPrimitive(D3DPRIMITIVETYPE Type, UINT FirstVertex, UINT Count)
    {
        PrepareDraw();
        Device->DrawPrimitive(Type, FirstVertex, Count);
    }
    __forceinline void DrawIndexedPrimitive(D3DPRIMITIVETYPE Type, UINT MinIndex, UINT NumVertices, UINT FirstIndex, UINT Count)
    {
        PrepareDraw();
        Device->DrawIndexedPrimitive(Type, States.BaseVertexIndex, MinIndex, NumVertices, FirstIndex, Count);
    }

    // The front faces turn round while the view is mirrored.
    void SetCullMode(DWORD Mode, DWORD MirroredMode)
    {
        SetRenderState(D3DSI_CullMode, RenderInterface.bMirrored ? MirroredMode : Mode);
    }

    // Gives a texture to the device if it does not have it yet.
    __forceinline void SetTexture(DWORD Stage, IDirect3DBaseTexture9 *Texture)
    {
        if (States.Textures[Stage] != Texture) {
            States.Textures[Stage] = Texture;
            Device->SetTexture(Stage, Texture);
        }
    }

    // Makes a pixel shader of its code. The name is invented.
    IDirect3DPixelShader9 *CreatePixelShader(const DWORD *Code)
    {
        IDirect3DPixelShader9 *Shader = 0;
        Device->CreatePixelShader(Code, &Shader);
        return Shader;
    }

    // The names of the next two are invented; the buffers of FD3DVertexStream and FD3DIndexBuffer prove them.
    __forceinline HRESULT CreateVertexBuffer(UINT Size, DWORD Usage, D3DPOOL Pool, IDirect3DVertexBuffer9 **Buffer)
    {
        return Device->CreateVertexBuffer(Size, Usage, 0, Pool, Buffer, 0);
    }
    __forceinline HRESULT CreateIndexBuffer(UINT Size, DWORD Usage, D3DPOOL Pool, IDirect3DIndexBuffer9 **Buffer)
    {
        return Device->CreateIndexBuffer(Size, Usage, D3DFMT_INDEX16, Pool, Buffer, 0);
    }
    // The same for the textures of FD3DTexture.
    __forceinline HRESULT CreateTexture(UINT Width, UINT Height, UINT Levels, DWORD Usage, D3DFORMAT Format,
                                        D3DPOOL Pool, IDirect3DTexture9 **Texture)
    {
        return Device->CreateTexture(Width, Height, Levels, Usage, Format, Pool, Texture, 0);
    }
    __forceinline HRESULT CreateCubeTexture(UINT EdgeLength, UINT Levels, D3DFORMAT Format, IDirect3DCubeTexture9 **Texture)
    {
        return Device->CreateCubeTexture(EdgeLength, Levels, 0, Format, D3DPOOL_MANAGED, Texture, 0);
    }
    __forceinline HRESULT CreateVolumeTexture(UINT Width, UINT Height, UINT Depth, D3DFORMAT Format,
                                              IDirect3DVolumeTexture9 **Texture)
    {
        return Device->CreateVolumeTexture(Width, Height, Depth, 1, 0, Format, D3DPOOL_MANAGED, Texture, 0);
    }
    __forceinline HRESULT CreateDepthBuffer(UINT Width, UINT Height, IDirect3DSurface9 **Surface)
    {
        return Device->CreateDepthStencilSurface(Width, Height, DepthFormat, D3DMULTISAMPLE_NONE, 0, 1, Surface, 0);
    }
    void ForgetRenderTarget(IDirect3DTexture9 **Texture);           // 0x389740
    void RememberRenderTarget(IDirect3DTexture9 **Texture, IDirect3DSurface9 **Surface);    // 0x38ad50

    FD3DResource *ResourceHash[4096];       // 0xac
    FD3DDynamicVertexStream *DynamicVertexStream;// 0x40ac
    FD3DDynamicIndexBuffer *DynamicIndexBuffer;// 0x40b0
    UBOOL UsePrecaching;                    // 0x40b4
    UBOOL UseMipmapping;                    // 0x40b8
    UBOOL UseTrilinear;                     // 0x40bc
    UBOOL UseVSync;                         // 0x40c0
    UBOOL UseMultitexture;                  // 0x40c4
    UBOOL SupportsCubemaps;                 // 0x40c8
    UBOOL SupportsMipCubemaps;              // 0x40cc
    UBOOL SupportsDXT1;                     // 0x40d0
    UBOOL SupportsDXT3;                     // 0x40d4
    UBOOL SupportsDXT5;                     // 0x40d8
    UBOOL UseTripleBuffering;               // 0x40dc
    UBOOL UseHWShadowMapping;               // 0x40e0
    UBOOL ReduceMouseLag;                   // 0x40e4
    UBOOL OverrideOptimalRefreshRate;       // 0x40e8
    INT NumTargetSets;                      // 0x40ec: 1 at first; invented
    DWORD MaxAnisotropy;                    // 0x40f0: read by slot 80
    D3DCAPS9 Caps;                          // 0x40f4
    D3DADAPTER_IDENTIFIER9 AdapterIdentifier;       // 0x4224
    BYTE unk_4670[0x8];
    TArray<D3DDISPLAYMODE> DisplayModes;    // 0x4678
    D3DFORMAT BackBufferFormat;             // 0x4684
    D3DFORMAT DepthFormat;                  // 0x4688
    INT unk_468c;                           // 0x468c: 1 for nVidia, 3 for all others
    D3DFORMAT AdapterFormat;                // 0x4690
    UBOOL unk_4694;                         // 0x4694
    BYTE unk_4698[0x8];
    TArray<D3DADAPTER_IDENTIFIER9> Adapters;        // 0x46a0
    UINT Adapter;                           // 0x46ac
    INT AdapterNumber;                      // 0x46b0: from the configuration
    INT FirstColoredMip;                    // 0x46b4
    UBOOL IsFullscreen;                     // 0x46b8: unproved
    UViewport *LockedViewport;              // 0x46bc
    INT SizeX;                              // 0x46c0
    INT SizeY;                              // 0x46c4
    UINT RefreshRate;                       // 0x46c8
    INT FrameCounter;                       // 0x46cc
    FD3DRenderInterface RenderInterface;    // 0x46d0
    IDirect3DSurface9 *DefaultTarget;       // 0x4b84
    IDirect3DSurface9 *DefaultDepth;        // 0x4b88
    IDirect3DSurface9 *BackBuffer;          // 0x4b8c
    IDirect3DSurface9 *DepthBuffer;         // 0x4b90
    IDirect3DSurface9 *unk_4b94;            // 0x4b94: always 0
    IDirect3DSurface9 *SceneCopySurface;    // 0x4b98
    INT TargetWidth, TargetHeight;          // 0x4b9c
    IDirect3DTexture9 *SceneCopy;           // 0x4ba4: as large as the screen
    IDirect3DTexture9 *BlurTextures[5];     // 0x4ba8: 256 by 256, each next one half as large
    IDirect3DSurface9 *BlurSurfaces[5];     // 0x4bbc
    IDirect3DTexture9 *BlurTextures2[4];    // 0x4bd0: a second set
    IDirect3DSurface9 *BlurSurfaces2[4];    // 0x4be0
    IDirect3DTexture9 *HdrScene;            // 0x4bf0: 16 bits a channel
    IDirect3DSurface9 *HdrSceneSurface;     // 0x4bf4
    IDirect3DSurface9 *HdrDepth;            // 0x4bf8
    IDirect3DTexture9 *unk_4bfc;            // 0x4bfc: 256 by 600
    IDirect3DSurface9 *unk_4c00;            // 0x4c00
    IDirect3DTexture9 *unk_4c04;            // 0x4c04: 256 by 256, 16 bits a channel
    IDirect3DSurface9 *unk_4c08;            // 0x4c08
    IDirect3DTexture9 *unk_4c0c;            // 0x4c0c: 32 by 32
    IDirect3DSurface9 *unk_4c10;            // 0x4c10
    IDirect3DTexture9 *LuminanceTextures[5];    // 0x4c14: 8, 4, 2, 1 and 1 pixels
    IDirect3DSurface9 *LuminanceSurfaces[5];    // 0x4c28
    IDirect3DTexture9 *VideoTexture;        // 0x4c3c
    IDirect3DTexture9 *unk_4c40;            // 0x4c40: 640 by 480
    IDirect3DSurface9 *unk_4c44;            // 0x4c44
    bool unk_4c48;                          // 0x4c48
    bool unk_4c49;                          // 0x4c49
    bool unk_4c4a;                          // 0x4c4a
    IDirect3DTexture9 *SceneTexture;        // 0x4c4c: what shader model 2 draws the scene to
    IDirect3DSurface9 *SceneSurface;        // 0x4c50
    IDirect3DTexture9 *SceneTexture2;       // 0x4c54: its second target
    IDirect3DSurface9 *SceneSurface2;       // 0x4c58
    bool unk_4c5c;                          // 0x4c5c
    bool unk_4c5d;                          // 0x4c5d
    bool unk_4c5e;                          // 0x4c5e
    bool unk_4c5f;                          // 0x4c5f
    bool unk_4c60;                          // 0x4c60
    bool unk_4c61;                          // 0x4c61
    bool HasShadowMaps;                     // 0x4c62: the device compares depths by itself
    bool HasFetch4;                         // 0x4c63: unproved; the format is a vendor's own
    bool unk_4c64;                          // 0x4c64
    FLOAT ShadowDepthScale;                 // 0x4c68: the largest depth of the format
    DWORD ShadowMapFormat;                  // 0x4c6c
    IDirect3DTexture9 *ShadowMap;           // 0x4c70
    IDirect3DSurface9 *ShadowMapDepth;      // 0x4c74
    IDirect3DTexture9 *ShadowMapColorTexture;   // 0x4c78
    IDirect3DSurface9 *ShadowMapColor;      // 0x4c7c
    IDirect3DSurface9 *EffectDepth;         // 0x4c80: 256 by 256
    bool UseDelagQueries;                   // 0x4c84: DELAGBUFFERS=
    UINT DelagQueryCount;                   // 0x4c88
    IDirect3DQuery9 * *DelagQueries;        // 0x4c8c
    UINT DelagQuery;                        // 0x4c90
    FD3DTargetRing *TargetRing;             // 0x4c94
    FD3DMultiGpu *MultiGpu;                 // 0x4c98
    D3DMULTISAMPLE_TYPE MultiSampleType;    // 0x4c9c
    DWORD MultiSampleQuality;               // 0x4ca0
    TArray<FD3DMultiSampleMode> MultiSampleModes;// 0x4ca4
    TArray<FString> MultiSampleNames;       // 0x4cb0
    INT unk_4cbc;                           // 0x4cbc
    INT unk_4cc0;                           // 0x4cc0
    UBOOL unk_4cc4;                         // 0x4cc4
    bool unk_4cc8;                          // 0x4cc8
    bool unk_4cc9;                          // 0x4cc9
    INT unk_4ccc;                           // 0x4ccc
    INT unk_4cd0;                           // 0x4cd0
    FString RecordFile;                     // 0x4cd4
    IDirect3DVertexBuffer9 *ExtraVertices[4];       // 0x4ce0
    IDirect3DVertexBuffer9 *ExtraVertices2; // 0x4cf0
    BYTE unk_4cf4[0x8];
    D3DPRESENT_PARAMETERS PresentParameters;        // 0x4cfc: the game's, the editor has GD3DPresentParameters
    INT unk_4d34;                           // 0x4d34
    bool unk_4d38;                          // 0x4d38
    bool IsVideoShown;                      // 0x4d39
    IDirect3DDevice9 *Device;               // 0x4d3c
    IDirect3D9 *Direct3D;                   // 0x4d40
    INT MaxShaderLevel;                     // 0x4d44: 1 pixel shader 1.x, 2 pixel shader 2, 4 pixel shader 3; unproved
    INT ShaderLevel;                        // 0x4d48
    bool unk_4d4c;                          // 0x4d4c
    bool unk_4d4d;                          // 0x4d4d
    bool unk_4d4e;                          // 0x4d4e
    bool unk_4d4f;                          // 0x4d4f
    FLOAT Gamma;                            // 0x4d50
    FLOAT Brightness;                       // 0x4d54
    FLOAT Contrast;                         // 0x4d58
    DWORD Anisotropy;                       // 0x4d5c
    DWORD MinFilter;                        // 0x4d60
    DWORD MagFilter;                        // 0x4d64
    bool unk_4d68;                          // 0x4d68
    bool unk_4d69;                          // 0x4d69
    bool unk_4d6a;                          // 0x4d6a
    FD3DStateCache States;                  // 0x4d6c
    IDirect3DVertexShader9 *VertexShaders[97][13];  // 0x56f4: by number, then by the format of the vertices
    IDirect3DVertexShader9 *VertexShaders2[18][13]; // 0x6aa8: for shader model 2
    IDirect3DVertexShader9 *VertexShaders3[21][13]; // 0x6e50: for shader model 3
    IDirect3DPixelShader9 *PlainPixelShaders[78];   // 0x7294
    FD3DPixelShaderFamily *PixelShaderFamilies[49]; // 0x73cc
    bool unk_7490;                          // 0x7490
    bool unk_7491;                          // 0x7491
    UBOOL PixelShaderOptions[16];           // 0x7494
    FD3DPixelShaderFamily *PixelShaders;    // 0x74d4: the shaders that the options choose from
    UBOOL PixelShaderChanged;               // 0x74d8
    IDirect3DPixelShader9 *PlainPixelShaders2[49];  // 0x74dc: for shader model 2
    IDirect3DPixelShader9 *PlainPixelShaders3[26];  // 0x75a0: for shader model 3
    IDirect3DVertexDeclaration9 *VertexDeclarations[13];    // 0x7608
    IDirect3DVertexBuffer9 *QuadVertices;   // 0x763c
    IDirect3DIndexBuffer9 *QuadIndices;     // 0x7640
    bool unk_7644;                          // 0x7644
    IDirect3DVertexBuffer9 *GridVertices[3];        // 0x7648
    IDirect3DIndexBuffer9 *GridIndices;     // 0x7654
    const FLOAT *TextureTransforms[4];      // 0x7658: what the vertex shader constants 12 to 19 hold
};

#endif // CAMPAIGN_D3D_D3D_RENDER_DEVICE_H
