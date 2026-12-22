// versus_d3d_motion_tracking.h -- the Direct3D render interface as the motion tracking vision and the
// setter of a material's pass see it: the material states, the deferred device state, the effect
// textures of the render device and the player's motion tracking members. The class names come from
// the allocation tags and the sibling builds, the names of script members from the script packages,
// the offsets from the binary. The names of the interface's own functions are invented.
#ifndef VERSUS_D3D_MOTION_TRACKING_H
#define VERSUS_D3D_MOTION_TRACKING_H

#include "unreal_types.h"
#include "versus_malloc.h"

typedef long HRESULT;

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
};

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(const FVector &V, FLOAT InW) : FVector(V), W(InW) {}
};

struct FSphere : public FPlane {
    FSphere(const FPlane &P) : FPlane(P) {}
};

extern const FVector *GMath_Zero;

struct FMatrix {
    FLOAT M[4][4];

    FMatrix() {}
    FMatrix(FLOAT M00, FLOAT M01, FLOAT M02, FLOAT M03, FLOAT M10, FLOAT M11, FLOAT M12, FLOAT M13,
        FLOAT M20, FLOAT M21, FLOAT M22, FLOAT M23, FLOAT M30, FLOAT M31, FLOAT M32, FLOAT M33)
    {
        M[0][0] = M00; M[0][1] = M01; M[0][2] = M02; M[0][3] = M03;
        M[1][0] = M10; M[1][1] = M11; M[1][2] = M12; M[1][3] = M13;
        M[2][0] = M20; M[2][1] = M21; M[2][2] = M22; M[2][3] = M23;
        M[3][0] = M30; M[3][1] = M31; M[3][2] = M32; M[3][3] = M33;
    }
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
    void Empty(INT ElementSize, INT Slack)
    {
        ArrayNum = 0;
        if (ArrayMax != Slack) {
            ArrayMax = Slack;
            if (!Data) {
                Data = GMalloc->Malloc(ArrayMax * ElementSize, L"FArray::Empty");
            } else {
                Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
            }
        }
    }
};

template<class T> class TArray : public FArray {
public:
    T &operator()(INT i) { return ((T *)Data)[i]; }
    INT Num() const { return ArrayNum; }
    void Empty(INT Slack = 0) { FArray::Empty(sizeof(T), Slack); }
};

struct D3DSURFACE_DESC {
    DWORD Format, Type, Usage, Pool, Size, MultiSampleType;
    DWORD Width, Height;
};

struct IDirect3DSurface8 {
    virtual HRESULT __stdcall QueryInterface(const void *Id, void **Object);
    virtual DWORD __stdcall AddRef();
    virtual DWORD __stdcall Release();
};

struct IDirect3DTexture8 {
    virtual HRESULT __stdcall QueryInterface(const void *Id, void **Object);
    virtual DWORD __stdcall AddRef();
    virtual DWORD __stdcall Release();
    virtual void VirtualSlot3(); virtual void VirtualSlot4(); virtual void VirtualSlot5();
    virtual void VirtualSlot6(); virtual void VirtualSlot7(); virtual void VirtualSlot8();
    virtual void VirtualSlot9(); virtual void VirtualSlot10(); virtual void VirtualSlot11();
    virtual void VirtualSlot12(); virtual void VirtualSlot13();
    virtual HRESULT __stdcall GetLevelDesc(DWORD Level, D3DSURFACE_DESC *Desc);         // 0x38
    virtual HRESULT __stdcall GetSurfaceLevel(DWORD Level, IDirect3DSurface8 **Surface);    // 0x3c
};

enum D3DRENDERSTATETYPE {
    D3DRS_ZENABLE = 7,
    D3DRS_STENCILENABLE = 52
};

enum D3DTEXTURESTAGESTATETYPE {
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

#define D3DPT_TRIANGLESTRIP 5
#define D3DCLEAR_TARGET 1
#define D3DFVF_XYZRHW 0x4
#define D3DFVF_TEX1 0x100
#define D3DFVF_TEX4 0x400

#define D3DTADDRESS_WRAP 1
#define D3DTADDRESS_CLAMP 3
#define D3DTOP_SELECTARG1 2
#define D3DTOP_MODULATE 4
#define D3DTA_DIFFUSE 0
#define D3DTA_TEXTURE 2
#define D3DTA_TFACTOR 3

struct IDirect3DDevice8 {
    virtual void VirtualSlot0(); virtual void VirtualSlot1(); virtual void VirtualSlot2();
    virtual void VirtualSlot3(); virtual void VirtualSlot4(); virtual void VirtualSlot5();
    virtual void VirtualSlot6(); virtual void VirtualSlot7(); virtual void VirtualSlot8();
    virtual void VirtualSlot9(); virtual void VirtualSlot10(); virtual void VirtualSlot11();
    virtual void VirtualSlot12(); virtual void VirtualSlot13(); virtual void VirtualSlot14();
    virtual void VirtualSlot15(); virtual void VirtualSlot16(); virtual void VirtualSlot17();
    virtual void VirtualSlot18(); virtual void VirtualSlot19(); virtual void VirtualSlot20();
    virtual void VirtualSlot21(); virtual void VirtualSlot22(); virtual void VirtualSlot23();
    virtual void VirtualSlot24(); virtual void VirtualSlot25(); virtual void VirtualSlot26();
    virtual void VirtualSlot27(); virtual void VirtualSlot28(); virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual HRESULT __stdcall SetRenderTarget(IDirect3DSurface8 *RenderTarget,
        IDirect3DSurface8 *DepthStencil);                                               // 0x7c
    virtual void VirtualSlot32(); virtual void VirtualSlot33(); virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual HRESULT __stdcall Clear(DWORD Count, const void *Rects, DWORD Flags, DWORD Color,
        FLOAT Z, DWORD Stencil);                                                        // 0x90
    virtual void VirtualSlot37(); virtual void VirtualSlot38(); virtual void VirtualSlot39();
    virtual void VirtualSlot40(); virtual void VirtualSlot41(); virtual void VirtualSlot42();
    virtual void VirtualSlot43(); virtual void VirtualSlot44(); virtual void VirtualSlot45();
    virtual void VirtualSlot46(); virtual void VirtualSlot47(); virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual HRESULT __stdcall SetRenderState(DWORD State, DWORD Value);                 // 0xc8
    virtual void VirtualSlot51(); virtual void VirtualSlot52(); virtual void VirtualSlot53();
    virtual void VirtualSlot54(); virtual void VirtualSlot55(); virtual void VirtualSlot56();
    virtual void VirtualSlot57(); virtual void VirtualSlot58(); virtual void VirtualSlot59();
    virtual void VirtualSlot60(); virtual void VirtualSlot61(); virtual void VirtualSlot62();
    virtual HRESULT __stdcall SetTextureStageState(DWORD Stage, DWORD Type, DWORD Value);   // 0xfc
    virtual void VirtualSlot64(); virtual void VirtualSlot65(); virtual void VirtualSlot66();
    virtual void VirtualSlot67(); virtual void VirtualSlot68(); virtual void VirtualSlot69();
    virtual void VirtualSlot70(); virtual void VirtualSlot71();
    virtual HRESULT __stdcall DrawPrimitiveUP(DWORD Type, DWORD Count, const void *Data,
        DWORD Stride);                                                                  // 0x120
    virtual void VirtualSlot73(); virtual void VirtualSlot74(); virtual void VirtualSlot75();
    virtual void VirtualSlot76(); virtual void VirtualSlot77(); virtual void VirtualSlot78();
    virtual HRESULT __stdcall SetVertexShaderConstant(DWORD Register, const void *Data,
        DWORD Count);                                                                   // 0x13c
    virtual void VirtualSlot80(); virtual void VirtualSlot81(); virtual void VirtualSlot82();
    virtual void VirtualSlot83(); virtual void VirtualSlot84(); virtual void VirtualSlot85();
    virtual void VirtualSlot86(); virtual void VirtualSlot87(); virtual void VirtualSlot88();
    virtual void VirtualSlot89(); virtual void VirtualSlot90();
    virtual HRESULT __stdcall SetPixelShaderConstant(DWORD Register, const void *Data,
        DWORD Count);                                                                   // 0x16c
};

class FBaseTexture;
class UViewport;

// The size and the current frame of a texture. The material classes' other virtual functions are
// not used here.
class UBitmapMaterial {
public:
    virtual void VirtualSlot0(); virtual void VirtualSlot1(); virtual void VirtualSlot2();
    virtual void VirtualSlot3(); virtual void VirtualSlot4(); virtual void VirtualSlot5();
    virtual void VirtualSlot6(); virtual void VirtualSlot7(); virtual void VirtualSlot8();
    virtual void VirtualSlot9(); virtual void VirtualSlot10(); virtual void VirtualSlot11();
    virtual void VirtualSlot12(); virtual void VirtualSlot13(); virtual void VirtualSlot14();
    virtual void VirtualSlot15(); virtual void VirtualSlot16(); virtual void VirtualSlot17();
    virtual void VirtualSlot18(); virtual void VirtualSlot19(); virtual void VirtualSlot20();
    virtual void VirtualSlot21(); virtual void VirtualSlot22(); virtual void VirtualSlot23();
    virtual void VirtualSlot24(); virtual void VirtualSlot25();
    virtual INT MaterialUSize();                                                        // 0x68
    virtual INT MaterialVSize();                                                        // 0x6c
    virtual void VirtualSlot28(); virtual void VirtualSlot29(); virtual void VirtualSlot30();
    virtual void VirtualSlot31(); virtual void VirtualSlot32(); virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual FBaseTexture *GetRenderInterface();                                         // 0x8c
    virtual UBitmapMaterial *Get(DOUBLE Time, UViewport *Viewport);                     // 0x90
};

class ALevelInfo {
public:
    BYTE unk_000[0x340];
    UBitmapMaterial *pNoise0Gauss;      // 0x340
    BYTE unk_344[0x350 - 0x344];
    UBitmapMaterial *pSoundVisionBackground;    // 0x350
    BYTE unk_354[0x481 - 0x354];
    BYTE MTVSlope;                      // 0x481
    BYTE MTVOffset;                     // 0x482
};

class APlayerController {
public:
    BYTE unk_000[0x1a0];
    ALevelInfo *Level;                  // 0x1a0
    BYTE unk_1a4[0x51c - 0x1a4];
    BYTE unk_51c[4];
    FLOAT unk_520;                      // 0x520
};

class UViewport {
public:
    BYTE unk_00[0x30];
    APlayerController *Actor;           // 0x30
    BYTE unk_34[0x80 - 0x34];
    TArray<FPlane> MotionRects;         // 0x80
    BYTE unk_8c[0xb0 - 0x8c];
    FLOAT ScaleX, ScaleY;               // 0xb0
    BYTE unk_b8[0x130 - 0xb8];
    DOUBLE CurrentTime;                 // 0x130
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
    DWORD FogColor;                     // 0x2c
    INT StagesUsed;                     // 0x30
    FD3DStageState Stages[8];           // 0x34
    DWORD PixelShader;                  // 0x414
    INT NumPixelShaderConstants;        // 0x418
    FPlane PixelShaderConstants[1];     // 0x41c
    INT RefCount;                       // 0x42c

    FD3DMaterialState();
};

extern const TCHAR D3DMaterialStateTag[];       // L"D3DMaterialState"

// The states that are free for reuse.
class FD3DMaterialStateArray : public FArray {
public:
    INT AddItem(FD3DMaterialState *Item)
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
            INT Index = ArrayNum - 1;
            State = ((FD3DMaterialState **)Data)[Index];
            Remove(Index, 1, sizeof(FD3DMaterialState *));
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

class UD3DRenderDevice;

struct FD3DStreamBinding {
    void *Buffer;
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
    BYTE unk_02c[0x058 - 0x02c];
    DWORD TextureFactor;                            // 0x058
    UBOOL Lighting;                                 // 0x05c
    BYTE unk_060[8];
    FD3DHardwareStage Stages[8];                    // 0x068
    FMatrix Matrices[11];                           // 0x208
    DWORD DirtyMatrices;                            // 0x4c8
    DWORD VertexShader;                             // 0x4cc
    DWORD PixelShader;                              // 0x4d0
    FD3DStreamBinding Streams[16];                  // 0x4d4
    BYTE unk_554[8];
    void *Textures[8];                              // 0x55c
    BYTE unk_57c[0x11b4 - 0x57c];
    UBOOL PixelShaderConstantsDirty;                // 0x11b4
    FPlane PixelShaderConstants[1];                 // 0x11b8

    void Commit();
    void SetMatrix(INT Index, const FMatrix *Matrix)
    {
        appMemcpy(&Matrices[Index], Matrix, sizeof(FMatrix));
        DirtyMatrices |= 1 << Index;
    }
    void SetStream(INT Index, void *Buffer, INT Stride)
    {
        Streams[Index].Buffer = Buffer;
        Streams[Index].Stride = Stride;
    }
    void SetPixelShaderConstants(const FPlane *Constants)
    {
        PixelShaderConstants[0] = *Constants;
        PixelShaderConstantsDirty = 1;
    }
};

class UD3DRenderDevice {
public:
    BYTE unk_0000[0x5c];
    UBOOL UseStencil;                               // 0x5c
    BYTE unk_0060[0x40cc - 0x60];
    UBOOL UseTrilinear;                             // 0x40cc
    UBOOL unk_40d0;                                 // 0x40d0
    BYTE unk_40d4[0x4128 - 0x40d4];
    INT LevelOfAnisotropy;                          // 0x4128
    FLOAT DetailTexMipBias;                         // 0x412c
    FLOAT DefaultTexMipBias;                        // 0x4130
    BYTE unk_4134[0x41d0 - 0x4134];
    INT MaxTextureBlendStages;                      // 0x41d0
    BYTE unk_41d4[0x46a4 - 0x41d4];
    IDirect3DDevice8 *Direct3DDevice8;              // 0x46a4
    BYTE unk_46a8[0x2fb58 - 0x46a8];
    FD3DDeferredState DeferredState;                // 0x2fb58
    BYTE unk_30d20[0x30e1c - 0x30d20];
    IDirect3DSurface8 *unk_30e1c;                   // 0x30e1c
    IDirect3DSurface8 *unk_30e20;                   // 0x30e20
    IDirect3DTexture8 *unk_30e24;                   // 0x30e24
    BYTE unk_30e28[0x30e64 - 0x30e28];
    IDirect3DTexture8 *unk_30e64;                   // 0x30e64
    IDirect3DTexture8 *GlowTextures[9];             // 0x30e68
    IDirect3DTexture8 *unk_30e8c;                   // 0x30e8c
    BYTE unk_30e90[0x30f34 - 0x30e90];
    DWORD unk_30f34;                                // 0x30f34
    DWORD MotionScreenShader;                       // 0x30f38
    DWORD MotionRectShader;                         // 0x30f3c
    BYTE unk_30f40[0x30f6c - 0x30f40];
    DWORD GlowShader;                               // 0x30f6c
    DWORD GlowBlendShader;                          // 0x30f70
    DWORD GlowScaledShader;                         // 0x30f74
    BYTE unk_30f78[0x30f98 - 0x30f78];
    DWORD GlowCombineShader;                        // 0x30f98
};

// The state that PushState and PopState save, from the render target to the passes of the
// material.
struct FD3DRenderState {
    BYTE unk_000[0x17c];
    INT NumVertexStreams;                           // 0x17c
    BYTE unk_180[0x188 - 0x180];
    DWORD CullMode;                                 // 0x188
    BYTE unk_18c[0x534 - 0x18c];
    FD3DMaterialState *Passes[8];                   // 0x534
    INT NumPasses;                                  // 0x554
    FD3DMaterialState *CommittedPass;               // 0x558
};

class FD3DRenderInterface;

// One way of drawing. Only the function that sets the lighting is used here.
class FD3DMaterialSetup {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual bool UsesVertexShader();                                                    // 0x08
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void EnableLighting(FD3DRenderInterface *RI, UBOOL UseDynamic, UBOOL UseStatic,
        FBaseTexture *Lightmap, UBOOL LightingOnly, FSphere LitSphere);                 // 0x14
};

// A rectangle in pixels.
struct FScreenRect {
    INT X1, Y1, X2, Y2;

    FScreenRect(INT InX1, INT InY1, INT InX2, INT InY2) : X1(InX1), Y1(InY1), X2(InX2), Y2(InY2) {}
};

// The part of a texture that is drawn.
struct FTextureRect {
    FLOAT U1, V1, U2, V2;
};

// A corner of a screen-filling quad with three sets of texture coordinates.
struct FScreenVertex {
    FLOAT X, Y, Z, RHW;
    FLOAT U0, V0;
    FLOAT U1, V1;
    FLOAT U2, V2;
};

class FD3DRenderInterface {
public:
    virtual void PushState();                                                           // 0x00
    virtual void PopState();                                                            // 0x04
    virtual void VirtualSlot2();
    virtual void SetViewport(INT X, INT Y, INT Width, INT Height);                      // 0x0c
    virtual void VirtualSlot4(); virtual void VirtualSlot5(); virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void EnableColorWrite(UBOOL Alpha, UBOOL Red, UBOOL Green, UBOOL Blue);     // 0x20
    virtual void VirtualSlot9(); virtual void VirtualSlot10(); virtual void VirtualSlot11();
    virtual void VirtualSlot12(); virtual void VirtualSlot13(); virtual void VirtualSlot14();
    virtual void VirtualSlot15(); virtual void VirtualSlot16(); virtual void VirtualSlot17();
    virtual void VirtualSlot18(); virtual void VirtualSlot19(); virtual void VirtualSlot20();
    virtual void VirtualSlot21(); virtual void VirtualSlot22(); virtual void VirtualSlot23();
    virtual void VirtualSlot24(); virtual void VirtualSlot25(); virtual void VirtualSlot26();
    virtual void VirtualSlot27(); virtual void VirtualSlot28(); virtual void VirtualSlot29();
    virtual void RestoreRenderTarget();                                                 // 0x78
    virtual void VirtualSlot31(); virtual void VirtualSlot32(); virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void DrawMotionTracking(INT SizeX, INT SizeY);                              // 0x8c

    FD3DTexture *CacheTexture(FBaseTexture *Texture);
    void SetMaterialState(FD3DMaterialState *State, DWORD CullMode);
    void DrawToTexture(IDirect3DTexture8 *Dest, IDirect3DTexture8 *Source);
    void BlurPass(IDirect3DTexture8 *Dest, IDirect3DTexture8 *Source, INT NumTaps,
        const FLOAT *Offsets, INT DivideX, INT DivideY, FScreenRect *DestRect,
        FScreenRect *SourceRect);
    void Blur(IDirect3DTexture8 *Temp, IDirect3DTexture8 *Source, IDirect3DTexture8 *Dest,
        FScreenRect *DestRect, FScreenRect *TempRect, FScreenRect *SourceRect);
    void GlowPass(DWORD Shader, IDirect3DTexture8 *Dest, IDirect3DTexture8 *Source, FLOAT Alpha,
        BYTE Filtered, FScreenRect *DestRect, const FPlane *Color, FScreenRect *SourceRect);
    void CombineGlow(IDirect3DTexture8 *Dest, IDirect3DTexture8 *Source0,
        IDirect3DTexture8 *Source1, IDirect3DTexture8 *Source2, IDirect3DTexture8 *Source3,
        FScreenRect *DestRect, FScreenRect *Rect0, FScreenRect *Rect1, FScreenRect *Rect2,
        FScreenRect *Rect3, BYTE Additive);
    void Glow(INT Mode, IDirect3DTexture8 *Source, IDirect3DTexture8 **OutTexture,
        FTextureRect *OutRect, FLOAT Alpha, const FPlane *Color);

    // Gives up the passes of the current state. A state that nobody holds is free for reuse.
    __forceinline void ReleasePasses()
    {
        for (INT i = 0; i < CurrentState->NumPasses; i++) {
            CurrentState->Passes[i]->RefCount--;
            FD3DMaterialState *Pass = CurrentState->Passes[i];
            if (!Pass->RefCount) {
                MaterialStates.AddItem(Pass);
            }
            CurrentState->Passes[i] = 0;
        }
    }

    BYTE unk_00004[0x10];
    FD3DMaterialSetup *Setup;                       // 0x14
    BYTE unk_00018[0x108 - 0x18];
    UD3DRenderDevice *RenDev;                       // 0x108
    UViewport *Viewport;                            // 0x10c
    BYTE unk_00110[0x2af10 - 0x110];
    FD3DRenderState *CurrentState;                  // 0x2af10
    FD3DMaterialState DefaultMaterialState;         // 0x2af14
    INT CurrentStateIndex;                          // 0x2b344
    FD3DMaterialStateArray MaterialStates;          // 0x2b348
};

#endif
