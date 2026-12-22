// versus_d3d_lit_set_material.h -- what the lit setup of the Direct3D render interface needs to turn a
// material into passes: the materials, the modifier record, the render state and the interface. The
// class names of the materials are the script classes'. The offsets come from the binary.

#ifndef VERSUS_D3D_LIT_SET_MATERIAL_H
#define VERSUS_D3D_LIT_SET_MATERIAL_H

typedef int INT;
typedef unsigned long DWORD;
typedef int UBOOL;
typedef float FLOAT;
typedef double DOUBLE;
typedef unsigned char BYTE;

struct FPlane {
    FLOAT X, Y, Z, W;

    FPlane() {}
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : X(InX), Y(InY), Z(InZ), W(InW) {}
};

struct FMatrix {
    FLOAT M[4][4];

    FMatrix() {}
    FMatrix(const FPlane &InX, const FPlane &InY, const FPlane &InZ, const FPlane &InW);
    void operator*=(const FMatrix &Other);
    static FMatrix Identity;
};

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

class UClass;

class UObject {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();

    UBOOL IsA(UClass *SomeBase) const;

    BYTE unk_4[0x20];
    UClass *Class;                      // 0x24
};

class UClass : public UObject {
public:
    UClass *SuperClass;                 // 0x28

    BYTE unk_2c[0xac - 0x2c];
    BYTE *Defaults;                     // 0xac

    UClass *GetSuperClass() const { return SuperClass; }
    UObject *GetDefaultObject() { return (UObject *)Defaults; }
};

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    for (UClass *TempClass = Class; TempClass; TempClass = TempClass->GetSuperClass()) {
        if (TempClass == SomeBase) {
            return 1;
        }
    }
    return 0;
}

template<class T> inline T *Cast(UObject *Src)
{
    return Src && Src->IsA(T::StaticClass()) ? (T *)Src : 0;
}

class FBaseTexture;
class UBitmapMaterial;
class UViewport;

class UMaterial : public UObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25(FLOAT TimeSeconds);              // 0x64
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual UMaterial *CheckFallback();                         // 0x84
    virtual UBOOL VirtualSlot34();                              // 0x88

    BYTE unk_28[0x40 - 0x28];
    UMaterial *DefaultMaterial;         // 0x40
    DWORD UseFallback : 1;              // 0x44
    DWORD Validated : 1;
    BYTE unk_48[4];
};

class URenderedMaterial : public UMaterial {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UBitmapMaterial : public URenderedMaterial {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UConstantMaterial : public URenderedMaterial {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UShader : public URenderedMaterial {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class ULitSpecularMaterial : public URenderedMaterial {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UMaterial *Diffuse;                 // 0x4c
    UMaterial *Specular;                // 0x50
    UMaterial *SpecularityMask;         // 0x54
    UMaterial *SelfIllumination;        // 0x58
    UMaterial *SelfIlluminationMask;    // 0x5c
    DWORD TwoSided : 1;                 // 0x60
};

class UParticleMaterial : public URenderedMaterial {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UProjectorMaterial : public URenderedMaterial {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UCombiner : public UMaterial {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// What a chain of modifiers does to the material below it. 0x84 bytes. The structure's name is
// invented, and so are the names of the members that no modifier's script class has.
struct FModifierInfo {
    UBOOL ModifyTextureTransforms;      // 0x00
    UBOOL ModifyFramebufferBlending;    // 0x04
    UBOOL ModifyColor;                  // 0x08
    UBOOL ModifyOpacity;                // 0x0c
    FMatrix Matrix;                     // 0x10
    BYTE TexCoordSource;                // 0x50
    BYTE TexCoordCount;                 // 0x51
    UBOOL TexCoordProjected;            // 0x54
    BYTE FrameBufferBlending;           // 0x58
    UBOOL ZWrite;                       // 0x5c
    UBOOL ZTest;                        // 0x60
    UBOOL AlphaTest;                    // 0x64
    UBOOL TwoSided;                     // 0x68
    BYTE AlphaRef;                      // 0x6c
    FColor Color;                       // 0x70
    UBOOL AlphaBlend;                   // 0x74
    UMaterial *UsedModifier;            // 0x78
    UMaterial *Opacity;                 // 0x7c
    UBOOL OpacityOverrideTexModifier;   // 0x80

    FModifierInfo();
    void Scale(FLOAT Amount);
};

class ALevelInfo {
public:
    BYTE unk_0[0x348];
    UBitmapMaterial *DefaultTexture;    // 0x348
    BYTE unk_34c[0x3b0 - 0x34c];
    FLOAT TimeSeconds;                  // 0x3b0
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

typedef unsigned short TCHAR;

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

void appMemcpy(void *Dest, const void *Src, INT Count);

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Add(INT Count, INT ElementSize);
    void Remove(INT Index, INT Count, INT ElementSize);
};

extern const TCHAR D3DMaterialStateTag[];       // L"D3DMaterialState"

enum D3DTEXTUREOP {
    D3DTOP_DISABLE = 1,
    D3DTOP_SELECTARG1 = 2,
    D3DTOP_SELECTARG2 = 3,
    D3DTOP_MODULATE = 4,
    D3DTOP_MODULATE2X = 5,
    D3DTOP_MODULATE4X = 6,
    D3DTOP_ADD = 7,
    D3DTOP_SUBTRACT = 10,
    D3DTOP_BLENDDIFFUSEALPHA = 12,
    D3DTOP_BLENDTEXTUREALPHA = 13,
    D3DTOP_BLENDFACTORALPHA = 14,
    D3DTOP_BLENDCURRENTALPHA = 16,
    D3DTOP_MODULATEALPHA_ADDCOLOR = 18,
    D3DTOP_MULTIPLYADD = 25
};

#define D3DTA_DIFFUSE 0
#define D3DTA_CURRENT 1
#define D3DTA_TEXTURE 2
#define D3DTA_TFACTOR 3
#define D3DTA_SPECULAR 4
#define D3DTA_COMPLEMENT 0x10
#define D3DTA_ALPHAREPLICATE 0x20

enum D3DTEXTUREADDRESS {
    D3DTADDRESS_WRAP = 1,
    D3DTADDRESS_CLAMP = 3,
    D3DTADDRESS_BORDER = 4
};

enum D3DBLEND {
    D3DBLEND_ZERO = 1,
    D3DBLEND_ONE = 2,
    D3DBLEND_SRCCOLOR = 3,
    D3DBLEND_INVSRCCOLOR = 4,
    D3DBLEND_SRCALPHA = 5,
    D3DBLEND_INVSRCALPHA = 6,
    D3DBLEND_DESTCOLOR = 9
};

#define D3DTTFF_COUNT2 2
#define D3DTTFF_COUNT3 3
#define D3DTTFF_COUNT4 4
#define D3DTTFF_PROJECTED 256
#define D3DTSS_TCI_CAMERASPACENORMAL 0x10000
#define D3DTSS_TCI_CAMERASPACEPOSITION 0x20000
#define D3DTSS_TCI_CAMERASPACEREFLECTIONVECTOR 0x30000

enum ETexClampMode {
    TC_Wrap,
    TC_Clamp
};

enum EFillMode {
    FM_Wireframe,
    FM_Solid = 2
};

// How a modifier mixes the material with what is behind it. The names are UnrealScript's.
enum EFrameBufferBlending {
    FB_Overwrite,
    FB_Modulate,
    FB_AlphaBlend,
    FB_AlphaModulate_MightNotFogCorrectly,
    FB_Translucent,
    FB_Darken,
    FB_Brighten,
    FB_Invisible,
    FB_ShadowBlend
};

class FD3DTexture;

// One texture stage. 0x7c bytes.
struct FD3DStageState {
    FD3DTexture *Texture;         // 0x00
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
    FD3DStageState Stages[8];              // 0x34
    DWORD PixelShader;                  // 0x414
    INT NumPixelShaderConstants;        // 0x418
    FPlane PixelShaderConstants[1];     // 0x41c
    INT RefCount;                       // 0x42c

    FD3DMaterialState();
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
    FD3DMaterialState *Pop()
    {
        INT Index = ArrayNum - 1;
        FD3DMaterialState *Result = ((FD3DMaterialState **)Data)[Index];
        Remove(Index, 1, sizeof(FD3DMaterialState *));
        return Result;
    }
    FD3DMaterialState *Get(FD3DMaterialState *Template);
};

// The part of the current render state that the setup touches.
struct FRenderState {
    BYTE unk_0[0x78];
    FMatrix WorldToCamera;              // 0x78
    BYTE unk_b8[0x18c - 0xb8];
    UBOOL DetailTextureEnabled;         // 0x18c
    UBOOL UseDynamicLighting;           // 0x190
    UBOOL UseStaticLighting;            // 0x194
    UBOOL LightingModulate2X;           // 0x198
    UBOOL LightingOnly;                 // 0x19c
    FD3DTexture *Lightmap;              // 0x1a0
    BYTE unk_1a4[0x534 - 0x1a4];
    FD3DMaterialState *Passes[8];       // 0x534
    INT NumPasses;                      // 0x554
    INT unk_558;                        // 0x558
};

class UD3DRenderDevice;

// The names of the member functions are invented.
class FD3DRenderInterface {
public:
    void SetStageTexture(UBitmapMaterial *Material, FD3DStageState *Stage);
    void SetStageTransform(FD3DStageState *Stage, FModifierInfo *ModifierInfo);
    void SetStageLightmap(FD3DStageState *Stage, FD3DTexture *Lightmap);
    void SetLightingOnly();
    UBOOL SetBitmapMaterial(UMaterial *Material, FModifierInfo ModifierInfo);
    UBOOL SetShaderMaterial(UShader *Shader, FModifierInfo ModifierInfo);
    UBOOL SetLitSpecularMaterial(ULitSpecularMaterial *Material, FModifierInfo ModifierInfo);
    UBOOL SetProjectorMaterial(UProjectorMaterial *ProjectorMaterial, FModifierInfo ModifierInfo);
    UBOOL SetParticleMaterial(UParticleMaterial *ParticleMaterial, FModifierInfo ModifierInfo);

    BYTE unk_0[0xc];
    BYTE unk_c;                         // 0x0c
    BYTE unk_d[3];
    INT unk_10;                         // 0x10
    BYTE unk_14[0x104 - 0x14];
    BYTE unk_104;                       // 0x104
    UD3DRenderDevice *RenDev;           // 0x108
    UViewport *LockedViewport;          // 0x10c
    BYTE unk_110[0x2af10 - 0x110];
    FRenderState *CurrentState;         // 0x2af10
    FD3DMaterialState DefaultMaterialState;     // 0x2af14
    INT unk_2b344;                      // 0x2b344
    FD3DMaterialStateArray MaterialStates;      // 0x2b348
    UBOOL unk_2b354;                    // 0x2b354
};

template<class T> T *CheckMaterial(FD3DRenderInterface *RI, UMaterial *Material,
    FModifierInfo *ModifierInfo, UBOOL UseFallback);

#endif
