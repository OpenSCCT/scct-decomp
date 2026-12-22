#ifndef VERSUS_D3D_LIGHT_BEAM_SETUP_H
#define VERSUS_D3D_LIGHT_BEAM_SETUP_H

// versus_d3d_light_beam_setup.h -- the material setup that draws the beam of a spotlight
//
// The light's members carry the names of the script class Engine.Actor, and the lighting material's
// those of Engine.EchelonLightingMaterial. The setup and function names are invented.

typedef int INT;
typedef unsigned long DWORD;
typedef int UBOOL;
typedef float FLOAT;
typedef double DOUBLE;
typedef unsigned char BYTE;
typedef unsigned short TCHAR;

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
};
extern __declspec(dllimport) const FVector GMath_Zero;

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(const FVector &V, FLOAT InW) : FVector(V), W(InW) {}
    FPlane operator*=(FLOAT Scale)
    {
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        W *= Scale;
        return *this;
    }
};

struct FSphere : public FPlane {
    FSphere() {}
    FSphere(const FVector &V, FLOAT InW) : FPlane(V, InW) {}
};

struct FMatrix {
    FLOAT M[4][4];

    static FMatrix Identity;
};

struct FColor {
    DWORD DWColor;
};

FPlane FGetHSV(BYTE H, BYTE S, BYTE V);
void appMemcpy(void *Dest, const void *Src, INT Count) throw();

extern "C" FMatrix *__stdcall D3DXMatrixMultiply(FMatrix *Out, const FMatrix *A, const FMatrix *B);
extern "C" FMatrix *__stdcall D3DXMatrixTranspose(FMatrix *Out, const FMatrix *M);

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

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

extern INT GVersusGameMode;
extern const TCHAR D3DMaterialStateTag[];       // L"D3DMaterialState"

enum D3DTEXTUREOP {
    D3DTOP_SELECTARG1 = 2,
    D3DTOP_SELECTARG2 = 3,
    D3DTOP_MODULATE = 4,
    D3DTOP_MODULATE2X = 5
};

#define D3DTA_CURRENT 1
#define D3DTA_TEXTURE 2

enum D3DTEXTUREADDRESS {
    D3DTADDRESS_CLAMP = 3,
    D3DTADDRESS_BORDER = 4
};

enum D3DBLEND {
    D3DBLEND_ZERO = 1,
    D3DBLEND_ONE = 2,
    D3DBLEND_INVSRCCOLOR = 4
};

#define D3DTTFF_PROJECTED 256
#define D3DTSS_TCI_CAMERASPACEPOSITION 0x20000
#define D3DTSS_BORDERCOLOR 15
#define D3DTSS_MAGFILTER 16
#define D3DTSS_MINFILTER 17

class FBaseTexture;
class FD3DTexture;
class UMaterial;
class UViewport;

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
    virtual void VirtualSlot24(); virtual void VirtualSlot25(); virtual void VirtualSlot26();
    virtual void VirtualSlot27(); virtual void VirtualSlot28(); virtual void VirtualSlot29();
    virtual void VirtualSlot30(); virtual void VirtualSlot31(); virtual void VirtualSlot32();
    virtual void VirtualSlot33(); virtual void VirtualSlot34();
    virtual FBaseTexture *GetRenderInterface();                 // 0x8c
    virtual UBitmapMaterial *Get(DOUBLE Time, UViewport *Viewport);     // 0x90
};

class UEchelonLightingMaterial {
public:
    BYTE unk_0[0x50];
    UBitmapMaterial *ProjectedLightingTexture;  // 0x50
    UBitmapMaterial *ProjectedEffectTexture;    // 0x54
};

class AActor {
public:
    BYTE unk_0[0x144];
    UEchelonLightingMaterial *EchelonLightMaterial;     // 0x144
    FLOAT NearPlaneRatio;               // 0x148
    FLOAT EchelonRange;                 // 0x14c
    FLOAT SpotHeight;                   // 0x150
    FLOAT SpotWidth;                    // 0x154
    BYTE unk_158[0x168 - 0x158];
    FLOAT LightBeamFalloffScale;        // 0x168
    BYTE unk_16c[0x2d3 - 0x16c];
    BYTE LightHue;                      // 0x2d3
    BYTE LightSaturation;               // 0x2d4
    BYTE unk_2d5[0x2dc - 0x2d5];
    BYTE LightBeamInitialAlpha;         // 0x2dc
};

// The light that the interface draws for. The members are named by offset.
class AEffectSource {
public:
    AActor *Light;                      // 0x000
    BYTE unk_4[0x14 - 4];
    FLOAT unk_14;                       // 0x014
    BYTE unk_18[0x34 - 0x18];
    DWORD unk_34;                       // 0x034
    BYTE unk_38[0x40 - 0x38];
    INT unk_40;                         // 0x040
    BYTE unk_44[0x1a0 - 0x44];
    FMatrix unk_1a0;                    // 0x1a0
    BYTE unk_1e0[0x220 - 0x1e0];
    FMatrix unk_220;                    // 0x220
};

class ALevelInfo {
public:
    BYTE unk_0[0x348];
    UBitmapMaterial *pWhiteDotTexture;  // 0x348
};

class APlayerController {
public:
    BYTE unk_0[0x1a0];
    ALevelInfo *Level;                  // 0x1a0
};

class UViewport {
public:
    BYTE unk_0[0x30];
    APlayerController *Actor;           // 0x30
    BYTE unk_34[0x130 - 0x34];
    DOUBLE CurrentTime;                 // 0x130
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
    UBOOL ZTest;                        // 0x0c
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

    FD3DMaterialState() throw();
};

// The states that are free for reuse.
class FD3DMaterialStateArray : public FArray {
public:
    INT AddItem(FD3DMaterialState *Item)
    {
        INT Index = Add(1, sizeof(FD3DMaterialState *));
        ((FD3DMaterialState **)Data)[Index] = Item;
        return Index;
    }
};

class IDirect3DDevice8 {
public:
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
    virtual void VirtualSlot30(); virtual void VirtualSlot31(); virtual void VirtualSlot32();
    virtual void VirtualSlot33(); virtual void VirtualSlot34(); virtual void VirtualSlot35();
    virtual void VirtualSlot36(); virtual void VirtualSlot37(); virtual void VirtualSlot38();
    virtual void VirtualSlot39(); virtual void VirtualSlot40(); virtual void VirtualSlot41();
    virtual void VirtualSlot42(); virtual void VirtualSlot43(); virtual void VirtualSlot44();
    virtual void VirtualSlot45(); virtual void VirtualSlot46(); virtual void VirtualSlot47();
    virtual void VirtualSlot48(); virtual void VirtualSlot49(); virtual void VirtualSlot50();
    virtual void VirtualSlot51(); virtual void VirtualSlot52(); virtual void VirtualSlot53();
    virtual void VirtualSlot54(); virtual void VirtualSlot55(); virtual void VirtualSlot56();
    virtual void VirtualSlot57(); virtual void VirtualSlot58(); virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual long __stdcall SetTexture(DWORD Stage, void *Texture);      // 0xf4
    virtual void VirtualSlot62();
    virtual long __stdcall SetTextureStageState(DWORD Stage, DWORD Type, DWORD Value);  // 0xfc
    virtual void VirtualSlot64(); virtual void VirtualSlot65(); virtual void VirtualSlot66();
    virtual void VirtualSlot67(); virtual void VirtualSlot68(); virtual void VirtualSlot69();
    virtual void VirtualSlot70(); virtual void VirtualSlot71(); virtual void VirtualSlot72();
    virtual void VirtualSlot73(); virtual void VirtualSlot74(); virtual void VirtualSlot75();
    virtual void VirtualSlot76(); virtual void VirtualSlot77(); virtual void VirtualSlot78();
    virtual long __stdcall SetVertexShaderConstant(DWORD Register, const void *Data,
        DWORD Count);                   // 0x13c
};

class UD3DRenderDevice;

// What the device will be told before the next draw call, at 0x2fb58 of the render device.
struct FD3DDeferredState {
    UD3DRenderDevice *RenDev;           // 0x000
    BYTE unk_4[0x4cc - 4];
    DWORD VertexShader;                 // 0x4cc
    BYTE unk_4d0[0xe34 - 0x4d0];
    void *HardwareTextures[8];          // 0xe34

    void SetTexture(INT Stage, void *Texture);
};

struct FD3DVertexShader {
    INT RefCount;                       // 0x000
    BYTE unk_4[0x444];
    INT unk_448;                        // 0x448
    INT unk_44c;                        // 0x44c
    INT unk_450;                        // 0x450
    DWORD Handle;                       // 0x454
    UD3DRenderDevice *RenDev;           // 0x458
    FD3DVertexShader *NextShader;       // 0x45c

    FD3DVertexShader(UD3DRenderDevice *InRenDev, DWORD InHandle);
};

// Writes and assembles the vertex shader of a light beam.
struct FLightBeamShaderGenerator {
    UD3DRenderDevice *RenDev;           // 0x00

    DWORD GenerateShader(DWORD Flags);
};

class UD3DRenderDevice {
public:
    void SetBorderColor(DWORD Stage, DWORD Color)
    {
        if (BorderColors[Stage] != Color) {
            Direct3DDevice8->SetTextureStageState(Stage, D3DTSS_BORDERCOLOR, Color);
            BorderColors[Stage] = Color;
        }
    }

    BYTE unk_0[0x40b4];
    FD3DVertexShader *VertexShaders;    // 0x40b4
    BYTE unk_40b8[0x40dc - 0x40b8];
    UBOOL unk_40dc;                     // 0x40dc
    BYTE unk_40e0[0x4658 - 0x40e0];
    DWORD DefaultTexAddress;            // 0x4658
    BYTE unk_465c[0x46a4 - 0x465c];
    IDirect3DDevice8 *Direct3DDevice8;  // 0x46a4
    BYTE unk_46a8[0x2fb58 - 0x46a8];
    FD3DDeferredState DeferredState;    // 0x2fb58
    BYTE unk_309ac[0x30d20 - 0x309ac];
    DWORD BorderColors[8];              // 0x30d20
    BYTE unk_30d40[0x30e30 - 0x30d40];
    void *unk_30e30[4];                 // 0x30e30
    void *unk_30e40;                    // 0x30e40
    BYTE unk_30e44[0x30e54 - 0x30e44];
    DWORD unk_30e54;                    // 0x30e54
    DWORD unk_30e58;                    // 0x30e58
    BYTE unk_30e5c[0x30ea8 - 0x30e5c];
    FLightBeamShaderGenerator LightBeamGenerator;       // 0x30ea8
    FD3DVertexShader *LightBeamShaders[32];     // 0x30eac, by the flags of the beam
};

inline void FD3DDeferredState::SetTexture(INT Stage, void *Texture)
{
    RenDev->Direct3DDevice8->SetTexture(Stage, Texture);
    HardwareTextures[Stage] = 0;
}

// The state that PushState and PopState save, from the vertex data to the passes of the material.
struct FRenderState {
    BYTE unk_0[0x38];
    FMatrix LocalToWorld;               // 0x38
    BYTE unk_78[0x534 - 0x78];
    FD3DMaterialState *Passes[8];       // 0x534
    INT NumPasses;                      // 0x554
    INT unk_558;                        // 0x558
};

class FD3DRenderInterface;

// One way of drawing: what a material becomes, and how lights, transforms and vertex data reach the
// device.
class FD3DMaterialSetup {
public:
    virtual void VirtualSlot0(); virtual void VirtualSlot1(); virtual void VirtualSlot2();
    virtual void VirtualSlot3(); virtual void VirtualSlot4();
    virtual void EnableLighting(FD3DRenderInterface *RI, UBOOL UseDynamic, UBOOL UseStatic,
        FBaseTexture *Lightmap, UBOOL LightingOnly, FSphere LitSphere);         // 0x14
    virtual void VirtualSlot6(); virtual void VirtualSlot7(); virtual void VirtualSlot8();
    virtual void SetMaterial(FD3DRenderInterface *RI, UMaterial *Material, INT *NumPasses);
};

// vtable 0x30c088, at 0x54 of the interface: draws the volume that a spotlight lights in the air.
class FD3DLightBeamSetup : public FD3DMaterialSetup {
public:
    virtual void SetMaterial(FD3DRenderInterface *RI, UMaterial *Material, INT *NumPasses);
    FD3DVertexShader *GetVertexShader(FD3DRenderInterface *RI, DWORD Flags);
};

class FD3DRenderInterface {
public:
    FD3DTexture *CacheTexture(FBaseTexture *Texture);

    BYTE unk_0[0x14];
    FD3DMaterialSetup *Setup;           // 0x14
    AEffectSource *unk_18;              // 0x18
    BYTE unk_1c[0x108 - 0x1c];
    UD3DRenderDevice *RenDev;           // 0x108
    UViewport *LockedViewport;          // 0x10c
    BYTE unk_110[0x2af10 - 0x110];
    FRenderState *CurrentState;         // 0x2af10
    FD3DMaterialState DefaultMaterialState;     // 0x2af14
    INT unk_2b344;                      // 0x2b344
    FD3DMaterialStateArray MaterialStates;      // 0x2b348
};

#endif
