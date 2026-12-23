// versus_d3d_interface.h -- the Direct3D render interface of the render device, the render states
// it stacks and the state it hands to the device. The class names come from the allocation tags and
// the sibling builds, the offsets from the binary. The names of the interface's own functions are
// invented unless a comment says otherwise.
#ifndef VERSUS_D3D_INTERFACE_H
#define VERSUS_D3D_INTERFACE_H

#include "unreal_types.h"
#include "versus_malloc.h"
#include "versus_d3d8_interfaces.h"

typedef unsigned __int64 QWORD;

struct FPlane {
    FLOAT X, Y, Z, W;

    FPlane() {}
    FPlane(const FPlane &P) : X(P.X), Y(P.Y), Z(P.Z), W(P.W) {}
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : X(InX), Y(InY), Z(InZ), W(InW) {}
};

struct FMatrix {
    FLOAT M[4][4];
};

// How the device takes a colour.
struct FColor {
    union {
        struct {
            BYTE B, G, R, A;
        };
        DWORD DWColor;
    };

    FColor() {}
    FColor(DWORD InColor) { DWColor = InColor; }
    FColor(BYTE InR, BYTE InG, BYTE InB, BYTE InA) : B(InB), G(InG), R(InR), A(InA) {}
    operator DWORD() const { return DWColor; }
};

void appMemcpy(void *Dest, const void *Src, INT Count);

inline void *operator new(unsigned int Size, const TCHAR *Tag)
{
    return GMalloc->Malloc(Size, Tag);
}

inline void operator delete(void *Ptr, const TCHAR *Tag)
{
    GMalloc->Free(Ptr);
}

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Add(INT Count, INT ElementSize);
    void Remove(INT Index, INT Count, INT ElementSize);
};

struct IDirect3DSurface8 : public IUnknown {
    virtual HRESULT __stdcall GetDevice(IDirect3DDevice8 **ppDevice) = 0;
    virtual HRESULT __stdcall SetPrivateData(REFGUID Guid, const void *Data, DWORD Size,
        DWORD Flags) = 0;
    virtual HRESULT __stdcall GetPrivateData(REFGUID Guid, void *Data, DWORD *Size) = 0;
    virtual HRESULT __stdcall FreePrivateData(REFGUID Guid) = 0;
    virtual HRESULT __stdcall GetContainer(REFGUID Guid, void **Container) = 0;
    virtual HRESULT __stdcall GetDesc(void *Desc) = 0;
    virtual HRESULT __stdcall LockRect(struct D3DLOCKED_RECT *LockedRect, const RECT *Rect,
        DWORD Flags) = 0;
    virtual HRESULT __stdcall UnlockRect() = 0;
};

struct D3DLOCKED_RECT {
    INT Pitch;
    void *pBits;
};

struct IDirect3DBaseTexture8 : public IDirect3DResource8 {
    virtual DWORD __stdcall SetLOD(DWORD LODNew) = 0;
    virtual DWORD __stdcall GetLOD() = 0;
    virtual DWORD __stdcall GetLevelCount() = 0;
};

struct D3DSURFACE_DESC {
    D3DFORMAT Format;
    DWORD Type, Usage, Pool, Size, MultiSampleType;
    DWORD Width, Height;
};

struct IDirect3DTexture8 : public IDirect3DBaseTexture8 {
    virtual HRESULT __stdcall GetLevelDesc(UINT Level, D3DSURFACE_DESC *Desc) = 0;
    virtual HRESULT __stdcall GetSurfaceLevel(UINT Level, IDirect3DSurface8 **Surface) = 0;
};

// The rest of the device's interface, which versus_d3d8_interfaces.h leaves out.
struct IDirect3DDevice8PixelShaders : public IDirect3DDevice8 {
    virtual HRESULT __stdcall GetStreamSource(UINT StreamNumber,
        IDirect3DVertexBuffer8 **StreamData, UINT *Stride) = 0;
    virtual HRESULT __stdcall SetIndices(IDirect3DIndexBuffer8 *IndexData,
        UINT BaseVertexIndex) = 0;
    virtual HRESULT __stdcall GetIndices(IDirect3DIndexBuffer8 **IndexData,
        UINT *BaseVertexIndex) = 0;
    virtual HRESULT __stdcall CreatePixelShader(const DWORD *Function, DWORD *Handle) = 0;
    virtual HRESULT __stdcall SetPixelShader(DWORD Handle) = 0;
    virtual HRESULT __stdcall GetPixelShader(DWORD *Handle) = 0;
    virtual HRESULT __stdcall DeletePixelShader(DWORD Handle) = 0;
    virtual HRESULT __stdcall SetPixelShaderConstant(DWORD Register, const void *ConstantData,
        DWORD ConstantCount) = 0;
};

struct _D3DVIEWPORT8 {
    DWORD X, Y;
    DWORD Width, Height;
    FLOAT MinZ, MaxZ;
};

struct D3DCOLORVALUE {
    FLOAT r, g, b, a;
};

struct _D3DLIGHT8 {
    INT Type;                           // 0x00
    D3DCOLORVALUE Diffuse;              // 0x04
    D3DCOLORVALUE Specular;             // 0x14
    D3DCOLORVALUE Ambient;              // 0x24
    FLOAT Position[3];                  // 0x34
    FLOAT Direction[3];                 // 0x40
    FLOAT Range;                        // 0x4c
    FLOAT Falloff;                      // 0x50
    FLOAT Attenuation0;                 // 0x54
    FLOAT Attenuation1;                 // 0x58
    FLOAT Attenuation2;                 // 0x5c
    FLOAT Theta;                        // 0x60
    FLOAT Phi;                          // 0x64
};

enum _D3DRENDERSTATETYPE {
    D3DRS_ZENABLE = 7,
    D3DRS_STENCILENABLE = 52,
    D3DRS_DIFFUSEMATERIALSOURCE = 145,
    D3DRS_POINTSIZE = 154,
    D3DRS_COLORWRITEENABLE = 168
};

enum _D3DTEXTURESTAGESTATETYPE {
    D3DTSS_MAGFILTER = 16,
    D3DTSS_MINFILTER = 17,
    D3DTSS_MIPFILTER = 18
};

enum D3DTEXTUREFILTERTYPE {
    D3DTEXF_NONE,
    D3DTEXF_POINT,
    D3DTEXF_LINEAR,
    D3DTEXF_ANISOTROPIC,
    D3DTEXF_FLATCUBIC,
    D3DTEXF_GAUSSIANCUBIC
};

enum D3DTEXTUREADDRESS {
    D3DTADDRESS_WRAP = 1,
    D3DTADDRESS_CLAMP = 3
};

enum D3DBLEND {
    D3DBLEND_INVDESTCOLOR = 10,
    D3DBLEND_ZERO = 1,
    D3DBLEND_ONE = 2,
    D3DBLEND_SRCCOLOR = 3,
    D3DBLEND_INVSRCCOLOR = 4,
    D3DBLEND_SRCALPHA = 5,
    D3DBLEND_INVSRCALPHA = 6,
    D3DBLEND_DESTCOLOR = 9
};

#define D3DTA_DIFFUSE 0
#define D3DTA_TEXTURE 2
#define D3DTA_TFACTOR 3

#define D3DFVF_XYZ 0x2
#define D3DFVF_XYZRHW 0x4
#define D3DFVF_DIFFUSE 0x40
#define D3DFVF_TEX1 0x100
#define D3DFVF_TEX4 0x400

enum _D3DPRIMITIVETYPE {
    D3DPT_POINTLIST = 1,
    D3DPT_LINELIST = 2,
    D3DPT_TRIANGLELIST = 4,
    D3DPT_TRIANGLESTRIP = 5,
    D3DPT_TRIANGLEFAN = 6
};

enum D3DCOLORWRITEENABLE {
    D3DCOLORWRITEENABLE_RED = 1,
    D3DCOLORWRITEENABLE_GREEN = 2,
    D3DCOLORWRITEENABLE_BLUE = 4,
    D3DCOLORWRITEENABLE_ALPHA = 8
};

enum D3DCLEAR {
    D3DCLEAR_TARGET = 1,
    D3DCLEAR_ZBUFFER = 2,
    D3DCLEAR_STENCIL = 4
};

enum D3DCULL {
    D3DCULL_NONE = 1,
    D3DCULL_CW = 2,
    D3DCULL_CCW = 3
};

enum D3DFILLMODE {
    D3DFILL_POINT = 1,
    D3DFILL_WIREFRAME = 2,
    D3DFILL_SOLID = 3
};

enum D3DTEXTUREOP {
    D3DTOP_DISABLE = 1,
    D3DTOP_SELECTARG1 = 2,
    D3DTOP_SELECTARG2 = 3,
    D3DTOP_MODULATE = 4
};

enum D3DCMPFUNC {
    D3DCMP_NEVER = 1,
    D3DCMP_LESS = 2,
    D3DCMP_EQUAL = 3,
    D3DCMP_LESSEQUAL = 4,
    D3DCMP_GREATER = 5,
    D3DCMP_NOTEQUAL = 6,
    D3DCMP_GREATEREQUAL = 7,
    D3DCMP_ALWAYS = 8
};

enum D3DSTENCILOP {
    D3DSTENCILOP_KEEP = 1,
    D3DSTENCILOP_ZERO = 2,
    D3DSTENCILOP_REPLACE = 3,
    D3DSTENCILOP_INCRSAT = 4,
    D3DSTENCILOP_DECRSAT = 5,
    D3DSTENCILOP_INVERT = 6,
    D3DSTENCILOP_INCR = 7,
    D3DSTENCILOP_DECR = 8
};

struct IDirect3DIndexBuffer8 : public IDirect3DResource8 {
    virtual HRESULT __stdcall Lock(UINT OffsetToLock, UINT SizeToLock, BYTE **ppbData,
        DWORD Flags) = 0;
    virtual HRESULT __stdcall Unlock() = 0;
};

class FD3DTexture {
public:
    BYTE unk_00[0x2c];
    IDirect3DTexture8 *Texture;         // 0x2c
    IDirect3DTexture8 *CubeTexture;     // 0x30
};

// One texture stage. 0x7c bytes.
struct FD3DStageState {
    FD3DTexture *Texture;               // 0x00
    DWORD AddressU;                     // 0x04
    DWORD AddressV;                     // 0x08
    DWORD AddressW;                     // 0x0c
    FLOAT MipBias;                      // 0x10
    DWORD ColorOp;                      // 0x14
    DWORD AlphaOp;                      // 0x18
    DWORD ColorArg0;                    // 0x1c
    DWORD ColorArg1;                    // 0x20
    DWORD ColorArg2;                    // 0x24
    DWORD AlphaArg1;                    // 0x28
    DWORD AlphaArg2;                    // 0x2c
    DWORD TexCoordIndex;                // 0x30
    DWORD TextureTransformFlags;        // 0x34
    UBOOL UseMatrix;                    // 0x38
    FMatrix Matrix;                     // 0x3c
};

// One rendering pass. The class name comes from its allocation tag.
class FD3DMaterialState {
public:
    UBOOL AlphaBlending;                // 0x00
    UBOOL AlphaTest;                    // 0x04
    BYTE AlphaRef;                      // 0x08
    INT ZTest;                          // 0x0c
    UBOOL ZWrite;                       // 0x10
    UBOOL TwoSided;                     // 0x14
    INT FillMode;                       // 0x18
    DWORD TextureFactor;                // 0x1c
    DWORD SrcBlend;                     // 0x20
    DWORD DestBlend;                    // 0x24
    UBOOL OverrideFogColor;             // 0x28
    FColor FogColor;                    // 0x2c
    INT StagesUsed;                     // 0x30
    FD3DStageState Stages[8];           // 0x34
    DWORD PixelShader;                  // 0x414
    INT NumPixelShaderConstants;        // 0x418
    FPlane PixelShaderConstants[1];     // 0x41c
    INT RefCount;                       // 0x42c

    FD3DMaterialState();
};

extern const TCHAR D3DMaterialStateTag[];

// The states that are free for reuse.
// Runs the destructor of one element of an array.
template <class T> inline void DestroyElement(T *Element)
{
    Element->~T();
}

class FD3DMaterialStateArray : public FArray {
public:
    INT Num() const { return ArrayNum; }
    FD3DMaterialState *&operator()(INT Index) { return ((FD3DMaterialState **)Data)[Index]; }
    void Remove(INT Index, INT Count = 1)
    {
        for (INT i = Index; i < Index + Count; i++) {
            DestroyElement(&(*this)(i));
        }
        FArray::Remove(Index, Count, sizeof(FD3DMaterialState *));
    }
    INT AddItem(FD3DMaterialState *const &Item)
    {
        INT Index = Add(1, sizeof(FD3DMaterialState *));
        ((FD3DMaterialState **)Data)[Index] = Item;
        return Index;
    }
    // Takes a free state, or makes one, and copies the template to it.
    __forceinline FD3DMaterialState *Get(FD3DMaterialState *Template)
    {
        FD3DMaterialState *State;
        if (ArrayNum) {
            State = (*this)(ArrayNum - 1);
            Remove(ArrayNum - 1);
        } else {
            State = new(D3DMaterialStateTag) FD3DMaterialState;
        }
        if (Template) {
            appMemcpy(State, Template, sizeof(FD3DMaterialState));
        }
        State->RefCount = 1;
        return State;
    }
};

class TArrayBytes : public FArray {
public:
    BYTE &operator()(INT Index) { return ((BYTE *)Data)[Index]; }
    INT Num() const { return ArrayNum; }
    INT Add(INT Count) { return FArray::Add(Count, 1); }
    void Remove(INT Index, INT Count) { FArray::Remove(Index, Count, 1); }
};

class UD3DRenderDevice;

struct FD3DStreamBinding {
    IDirect3DVertexBuffer8 *Buffer;
    INT Stride;
};

struct FD3DHardwareStage {
    DWORD ColorOp, ColorArg1, ColorArg2;            // 0x00
    DWORD AlphaOp, AlphaArg1, AlphaArg2;            // 0x0c
    DWORD TexCoordIndex;                            // 0x18
    DWORD AddressU, AddressV;                       // 0x1c
    DWORD TextureTransformFlags;                    // 0x24
    DWORD AddressW;                                 // 0x28
    DWORD ColorArg0;                                // 0x2c
    FLOAT MipBias;                                  // 0x30
};

// What the device will be told before the next draw call, at 0x2fb58 of the render device.
struct FD3DDeferredState {
    UD3DRenderDevice *RenDev;                       // 0x000
    DWORD FillMode;                                 // 0x004
    UBOOL ZWriteEnable;                             // 0x008
    UBOOL AlphaTestEnable;                          // 0x00c
    DWORD SrcBlend, DestBlend;                      // 0x010
    DWORD CullMode;                                 // 0x018
    DWORD ZFunc;                                    // 0x01c
    DWORD AlphaRef;                                 // 0x020
    UBOOL AlphaBlendEnable;                         // 0x024
    UBOOL FogEnable;                                // 0x028
    DWORD FogColor;                                 // 0x02c
    FLOAT FogStart, FogEnd;                         // 0x030
    INT ZBias;                                      // 0x038
    DWORD StencilFail, StencilZFail, StencilPass;   // 0x03c
    DWORD StencilFunc;                              // 0x048
    DWORD StencilRef, StencilMask, StencilWriteMask;    // 0x04c
    DWORD TextureFactor;                            // 0x058
    UBOOL Lighting;                                 // 0x05c
    DWORD Ambient;                                  // 0x060
    UBOOL ColorVertex;                              // 0x064
    FD3DHardwareStage Stages[8];                    // 0x068
    FMatrix Matrices[11];                           // 0x208
    DWORD DirtyMatrices;                            // 0x4c8
    DWORD VertexShader;                             // 0x4cc
    DWORD PixelShader;                              // 0x4d0
    FD3DStreamBinding Streams[16];                  // 0x4d4
    IDirect3DIndexBuffer8 *IndexBuffer;             // 0x554
    INT BaseVertexIndex;                            // 0x558
    IDirect3DBaseTexture8 *Textures[8];             // 0x55c
    _D3DLIGHT8 Lights[8];                           // 0x57c
    UBOOL LightEnabled[8];                          // 0x8bc
    BYTE unk_8dc[0x11b4 - 0x8dc];
    UBOOL PixelShaderConstantsDirty;                // 0x11b4
    FPlane PixelShaderConstants[1];                 // 0x11b8

    void Commit();
    void SetMatrix(INT Index, const FMatrix *Matrix)
    {
        appMemcpy(&Matrices[Index], Matrix, sizeof(FMatrix));
        DirtyMatrices |= 1 << Index;
    }
    void SetFogColor(DWORD Color) { FogColor = Color; }
    void SetStream(INT Index, IDirect3DVertexBuffer8 *Buffer, INT Stride)
    {
        Streams[Index].Buffer = Buffer;
        Streams[Index].Stride = Stride;
    }
    void SetIndices(IDirect3DIndexBuffer8 *Buffer, INT InBaseVertexIndex)
    {
        IndexBuffer = Buffer;
        BaseVertexIndex = InBaseVertexIndex;
    }
    void SetPixelShaderConstants(const FPlane *Constants)
    {
        PixelShaderConstants[0] = *Constants;
        PixelShaderConstantsDirty = 1;
    }
};

struct FHitArea {
    INT X, Y;
    INT XL, YL;
};

class UViewport {
public:
    BYTE unk_00[0xa0];
    INT SizeX, SizeY;                   // 0xa0
    BYTE unk_a8[8];
    FLOAT ScaleX, ScaleY;               // 0xb0
    INT ColorBytes;                     // 0xb8
    BYTE unk_bc[0x158 - 0xbc];
    INT HitX, HitY;                     // 0x158
    INT HitXL, HitYL;                   // 0x160
};

#pragma pack(push, 4)

class FD3DResource {
public:
    UD3DRenderDevice *RenDev;           // 0x04
    QWORD CacheId;                      // 0x08
    INT CachedRevision;                 // 0x10
    INT HashIndex;                      // 0x14
    FD3DResource *NextResource;         // 0x18
    FD3DResource *HashNext;             // 0x1c
    INT LastFrameUsed;                  // 0x20

    FD3DResource(UD3DRenderDevice *InRenDev, QWORD InCacheId);
    virtual ~FD3DResource() throw();
};

#pragma pack(pop)

class UD3DRenderDevice {
public:
    FD3DResource *GetCachedResource(QWORD CacheId);

    BYTE unk_0000[0x5c];
    UBOOL UseStencil;                               // 0x5c
    BYTE unk_0060[0xb0 - 0x60];
    FD3DResource *ResourceList;                     // 0xb0
    FD3DResource *ResourceHash[4096];               // 0xb4
    BYTE unk_40b4[0x40cc - 0x40b4];
    UBOOL UseTrilinear;                             // 0x40cc
    UBOOL unk_40d0;                                 // 0x40d0
    BYTE unk_40d4[4];
    UBOOL UseHardwareTL;                            // 0x40d8
    BYTE unk_40dc[0x4118 - 0x40dc];
    INT EffectActive;                               // 0x4118
    BYTE unk_411c[0x4130 - 0x411c];
    FLOAT DefaultTexMipBias;                        // 0x4130
    BYTE unk_4134[0x41d0 - 0x4134];
    INT MaxTextureBlendStages;                      // 0x41d0
    BYTE unk_41d4[0x4684 - 0x41d4];
    UViewport *LockedViewport;                      // 0x4684
    BYTE unk_4688[0x4698 - 0x4688];
    INT FrameCounter;                               // 0x4698
    BYTE unk_469c[0x46a4 - 0x469c];
    IDirect3DDevice8PixelShaders *Direct3DDevice8;  // 0x46a4
    DWORD BackBufferWidth;                          // 0x46a8
    DWORD BackBufferHeight;                         // 0x46ac
    BYTE unk_46b0[0x2fb58 - 0x46b0];
    FD3DDeferredState DeferredState;                // 0x2fb58
    BYTE unk_30d20[0x30e1c - 0x30d20];
    IDirect3DSurface8 *unk_30e1c;                   // 0x30e1c
    IDirect3DSurface8 *unk_30e20;                   // 0x30e20
    IDirect3DTexture8 *unk_30e24;                   // 0x30e24
    IDirect3DSurface8 *unk_30e28;                   // 0x30e28
    IDirect3DSurface8 *unk_30e2c;                   // 0x30e2c
    IDirect3DTexture8 *unk_30e30[11];               // 0x30e30
    IDirect3DTexture8 *unk_30e5c;                   // 0x30e5c
    IDirect3DSurface8 *unk_30e60;                   // 0x30e60
    IDirect3DTexture8 *unk_30e64;                   // 0x30e64
    IDirect3DTexture8 *GlowTextures[9];             // 0x30e68
    IDirect3DTexture8 *unk_30e8c;                   // 0x30e8c
    BYTE unk_30e90[0x30f6c - 0x30e90];
    DWORD GlowShader;                               // 0x30f6c
    DWORD GlowBlendShader;                          // 0x30f70
    DWORD GlowScaledShader;                         // 0x30f74
    DWORD unk_30f78;                                // 0x30f78
    BYTE unk_30f7c[0x30f98 - 0x30f7c];
    DWORD GlowCombineShader;                        // 0x30f98
    DWORD unk_30f9c;                                // 0x30f9c
    DWORD unk_30fa0;                                // 0x30fa0
    BYTE unk_30fa4[0x30fb8 - 0x30fa4];
    DWORD unk_30fb8;                                // 0x30fb8
};

struct FD3DVertexShader {
    BYTE unk_000[0x454];
    DWORD Handle;                       // 0x454
};

class FD3DVertexStream {
public:
    BYTE unk_00[0x24];
    IDirect3DVertexBuffer8 *Direct3DVertexBuffer8;  // 0x24
};

class FIndexBuffer {
public:
    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual INT GetSize();
    virtual void GetContents(void *Data);
};

class FD3DIndexBuffer : public FD3DResource {
public:
    IDirect3DIndexBuffer8 *Direct3DIndexBuffer8;    // 0x24
    INT IndexBufferSize;                            // 0x28

    FD3DIndexBuffer(UD3DRenderDevice *InRenDev, QWORD InCacheId)
        : FD3DResource(InRenDev, InCacheId), Direct3DIndexBuffer8(0) {}
    virtual ~FD3DIndexBuffer();
    void Cache(FIndexBuffer *SourceIndexBuffer);
};

// The state that PushState and PopState save, from the render target to the passes of the
// material.
struct FD3DRenderState {
    IDirect3DSurface8 *RenderTarget;                // 0x000
    IDirect3DSurface8 *DepthStencilSurface;         // 0x004
    INT ViewportX, ViewportY;                       // 0x008
    INT ViewportWidth, ViewportHeight;              // 0x010
    INT ZBias;                                      // 0x018
    INT StencilCompare;                             // 0x01c
    INT StencilFailOp, StencilZFailOp, StencilPassOp;   // 0x020
    INT StencilRef;                                 // 0x02c
    INT StencilMask;                                // 0x030
    INT StencilWriteMask;                           // 0x034
    FMatrix LocalToWorld;                           // 0x038
    FMatrix WorldToCamera;                          // 0x078
    FMatrix CameraToScreen;                         // 0x0b8
    FD3DVertexShader *VertexShader;                 // 0x0f8
    FD3DVertexStream *VertexStreams[16];            // 0x0fc
    INT VertexStreamStrides[16];                    // 0x13c
    INT NumVertexStreams;                           // 0x17c
    FD3DIndexBuffer *IndexBuffer;                   // 0x180
    INT BaseVertexIndex;                            // 0x184
    DWORD CullMode;                                 // 0x188
    UBOOL DetailTextureEnabled;                     // 0x18c
    UBOOL UseDynamicLighting;                       // 0x190
    UBOOL UseStaticLighting;                        // 0x194
    UBOOL LightingModulate2X;                       // 0x198
    UBOOL LightingOnly;                             // 0x19c
    FD3DTexture *Lightmap;                          // 0x1a0
    FPlane LitSphere;                               // 0x1a4
    DWORD AmbientColor;                             // 0x1b4
    _D3DLIGHT8 Lights[8];                           // 0x1b8
    UBOOL LightEnabled[8];                          // 0x4f8
    UBOOL FogEnabled;                               // 0x518
    FLOAT FogStart, FogEnd;                         // 0x51c
    FColor FogColor;                                // 0x524
    UBOOL SavedFogEnabled;                          // 0x528
    FColor SavedFogColor;                           // 0x52c
    BYTE unk_530[4];
    FD3DMaterialState *Passes[8];                   // 0x534
    INT NumPasses;                                  // 0x554
    FD3DMaterialState *CommittedPass;               // 0x558
};

class FD3DRenderInterface;
class UMaterial;

// What the vision effects are drawn for.
struct FEffectSource {
    BYTE unk_00[0x40];
    INT Channel;                        // 0x40
};

// One way of drawing: what a material becomes, and how lights, transforms and vertex data reach the
// device.
class FD3DMaterialSetup {
public:
    virtual void Set(FD3DRenderInterface *RI);
    virtual void Restore(FD3DRenderInterface *RI);
    virtual bool UsesVertexShader();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void EnableLighting(FD3DRenderInterface *RI, UBOOL UseDynamic, UBOOL UseStatic,
        class FBaseTexture *Lightmap, UBOOL LightingOnly, FPlane LitSphere);
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void SetMaterial(FD3DRenderInterface *RI, UMaterial *Material, INT *NumPasses);
};

struct FVector;
struct FDynamicLightList;

// The setups that the interface has functions for. The number in a name is the offset of the object
// in the interface.
class FD3DSetup2c : public FD3DMaterialSetup {
};

// 0x74d30. A member of the setup in the original.
void __stdcall SetHeatLight(FD3DSetup2c *Setup, FD3DRenderInterface *RI, INT Mode, UBOOL Lit,
    FLOAT Heat);

class FD3DSetup30 : public FD3DMaterialSetup {
public:
    void SetHeatPasses(FD3DRenderInterface *RI, FDynamicLightList *Lights);
};

class FD3DSetup58 : public FD3DMaterialSetup {
public:
    void SetFade(FD3DRenderInterface *RI, BYTE Alpha, const FPlane &Location,
        const FVector &ViewLocation);

    FLOAT unk_4;                        // 0x04
    FLOAT unk_8;                        // 0x08
};

class FD3DSetup68 : public FD3DMaterialSetup {
public:
    void SetGrey(FD3DRenderInterface *RI, FLOAT Level, bool Enabled, BYTE InFlag);

    BYTE unk_4;                         // 0x04
    BYTE unk_5;                         // 0x05
};

class FD3DSetup70 : public FD3DMaterialSetup {
public:
    void SetGrey(BYTE InFlag, FD3DRenderInterface *RI, BYTE Enabled, FLOAT Level);

    BYTE unk_4;                         // 0x04
    BYTE unk_5;                         // 0x05
};

// A rectangle in pixels.
struct FScreenRect {
    INT X1, Y1, X2, Y2;

    FScreenRect() {}
    FScreenRect(INT InX1, INT InY1, INT InX2, INT InY2) : X1(InX1), Y1(InY1), X2(InX2), Y2(InY2) {}
};

// The part of a texture that is drawn.
struct FTextureRect {
    FLOAT U1, V1, U2, V2;
};

// The distance of one sample of a filter from the pixel, in texels.
struct FFilterOffset {
    FLOAT X, Y;
};

class FD3DRenderInterface {
public:
    virtual void PushState();                                                   // 0x00
    virtual void PopState();                                                    // 0x04
    virtual UBOOL SetRenderTarget(class FRenderTarget *RenderTarget);           // 0x08
    virtual void SetViewport(INT X, INT Y, INT Width, INT Height);              // 0x0c
    virtual void Clear(UBOOL UseColor, FColor Color, UBOOL UseDepth, FLOAT Depth,
        UBOOL UseStencil, DWORD Stencil);                                       // 0x10
    virtual void PushHit(const BYTE *Data, INT Count);                          // 0x14
    virtual void PopHit(INT Count, UBOOL Force);                                // 0x18
    virtual void SetCullMode(INT Mode);                                         // 0x1c
    virtual void EnableColorWrite(UBOOL Alpha, UBOOL Red, UBOOL Green, UBOOL Blue);     // 0x20
    virtual void SetDistanceFog(UBOOL Enable, FLOAT FogStart, FLOAT FogEnd, FColor Color);  // 0x24
    virtual void SuspendFog(UBOOL KeepBlack);                                   // 0x28
    virtual void ResumeFog();                                                   // 0x2c
    virtual void SetGlobalColor(FColor Color);                                  // 0x30
    virtual void SetMaterial(UMaterial *Material, INT *NumPasses);              // 0x34
    virtual void SetGreenLight(INT Mode, UBOOL Lit, FLOAT Level);               // 0x38
    virtual void Slot3c();                                                      // 0x3c
    virtual void SetHeatPasses(FDynamicLightList *Lights);                      // 0x40
    virtual void SetFade(BYTE Alpha, const FPlane &Location,
        const FVector &ViewLocation);                                           // 0x44
    virtual void SetGrey68(bool Enabled, FLOAT Level, BYTE Flag);               // 0x48
    virtual void SetGrey70(BYTE Enabled, FLOAT Level, BYTE Flag);               // 0x4c
    virtual void SetStencilOp(INT Compare, INT Ref, INT Mask, INT FailOp, INT ZFailOp, INT PassOp,
        INT WriteMask);                                                         // 0x50
    virtual void Slot54();                                                      // 0x54
    virtual void SetZBias(INT ZBias);                                           // 0x58
    virtual INT SetIndexBuffer(FIndexBuffer *IndexBuffer, INT BaseVertexIndex);     // 0x5c
    virtual INT SetDynamicIndexBuffer(FIndexBuffer *IndexBuffer, INT BaseVertexIndex);  // 0x60
    virtual void DrawPrimitive(INT Type, INT FirstIndex, INT NumPrimitives, INT MinIndex,
        INT MaxIndex);                                                          // 0x64
    virtual void SetPointSize(FLOAT Size);                                      // 0x68
    virtual void Slot6c();                                                      // 0x6c
    virtual void Slot70();                                                      // 0x70
    virtual void Slot74();                                                      // 0x74
    virtual void UpdateEffects();                                               // 0x78
    virtual void Slot7c(INT SizeX, INT SizeY);                                  // 0x7c
    virtual void Slot80(INT SizeX, INT SizeY);                                  // 0x80
    virtual void Slot84(INT SizeX, INT SizeY, FLOAT Amount);                    // 0x84
    virtual void Slot88(INT SizeX, INT SizeY);                                  // 0x88
    virtual void Slot8c(INT SizeX, INT SizeY);                                  // 0x8c
    virtual void Slot90(INT SizeX, INT SizeY, class UTexture *Texture);         // 0x90
    virtual void Slot94(INT SizeX, INT SizeY, class UTexture *Texture);         // 0x94
    virtual void Slot98();                                                      // 0x98
    virtual void Slot9c();                                                      // 0x9c
    virtual void Slota0();                                                      // 0xa0
    virtual void Slota4();                                                      // 0xa4
    virtual void Slota8();                                                      // 0xa8

    void SetMaterialState(FD3DMaterialState *State, DWORD CullMode);
    void EnableLighting(UBOOL UseDynamic, UBOOL UseStatic, UBOOL Modulate2X,
        class FBaseTexture *Lightmap, UBOOL LightingOnly, FPlane LitSphere);
    // Gives up the passes of the current state. A state that nobody holds is free for reuse.
    __forceinline void ReleasePasses()
    {
        for (INT i = 0; i < CurrentState->NumPasses; i++) {
            CurrentState->Passes[i]->RefCount--;
            FD3DMaterialState *Pass = CurrentState->Passes[i];
            if (Pass->RefCount == 0) {
                MaterialStates.AddItem(Pass);
            }
            CurrentState->Passes[i] = 0;
        }
    }
    void FilterTexture(IDirect3DTexture8 *Dest, IDirect3DTexture8 *Source, DWORD NumSamples,
        const FFilterOffset *Offsets, DWORD DivideX, DWORD DivideY, const FScreenRect *DestRect,
        const FScreenRect *SourceRect);
    void Blur(IDirect3DTexture8 *Temp, IDirect3DTexture8 *Source, IDirect3DTexture8 *Dest,
        const FScreenRect *DestRect, const FScreenRect *TempRect, const FScreenRect *SourceRect);
    void GlowPass(DWORD Shader, IDirect3DTexture8 *Dest, IDirect3DTexture8 *Source, FLOAT Alpha,
        BYTE Smooth, const FScreenRect *DestRect, const FPlane *Color,
        const FScreenRect *SourceRect);
    void CombineGlow(IDirect3DTexture8 *Dest, IDirect3DTexture8 *Source0,
        IDirect3DTexture8 *Source1, IDirect3DTexture8 *Source2, IDirect3DTexture8 *Source3,
        const FScreenRect *DestRect, const FScreenRect *Rect0, const FScreenRect *Rect1,
        const FScreenRect *Rect2, const FScreenRect *Rect3, BYTE Additive);
    void DrawToTexture(IDirect3DTexture8 *Dest, IDirect3DTexture8 *Source);
    void GlowHeat(INT SizeX, INT SizeY);
    void Glow(INT Mode, IDirect3DTexture8 *Source, IDirect3DTexture8 **OutTexture,
        FTextureRect *OutRect, FLOAT Alpha, const FPlane *Color);

    INT Fading;                                     // 0x04
    INT Flashing;                                   // 0x08
    BYTE EffectAlpha;                               // 0x0c
    BYTE unk_0d[3];
    INT CurrentPass;                                // 0x10
    FD3DMaterialSetup *Setup;                       // 0x14
    FEffectSource *EffectSource;                    // 0x18
    INT unk_1c;                                     // 0x1c
    INT unk_20;                                     // 0x20
    INT unk_24;                                     // 0x24
    FD3DMaterialSetup DefaultSetup;                 // 0x28
    FD3DSetup2c Setup2c;                            // 0x2c
    FD3DSetup30 Setup30;                            // 0x30
    BYTE unk_34[0x58 - 0x34];
    FD3DSetup58 Setup58;                            // 0x58
    BYTE unk_64[4];
    FD3DSetup68 Setup68;                            // 0x68
    FD3DSetup70 Setup70;                            // 0x70
    BYTE unk_78[0x108 - 0x78];
    UD3DRenderDevice *RenDev;                       // 0x108
    UViewport *Viewport;                            // 0x10c
    FD3DRenderState States[128];                    // 0x110
    FD3DRenderState *CurrentState;                  // 0x2af10
    FD3DMaterialState DefaultMaterialState;         // 0x2af14
    INT CurrentStateIndex;                          // 0x2b344
    FD3DMaterialStateArray MaterialStates;          // 0x2b348
    BYTE unk_2b354[4];
    TArrayBytes HitStack;                           // 0x2b358
    BYTE *HitData;                                  // 0x2b364
    INT *HitSize;                                   // 0x2b368
    INT HitCount;                                   // 0x2b36c
    INT HitPixels[8][8];                            // 0x2b370
};

#endif
