// versus_d3d_setups.h -- the Direct3D render interface and the material setups it can switch
// between: one object for each way of drawing, all with the same virtual functions. The material
// classes carry the script classes' names. The setup classes' names and their functions' names are
// invented: a setup without a known purpose is named after its offset in the render interface. The
// offsets come from the binary.

#ifndef VERSUS_D3D_SETUPS_H
#define VERSUS_D3D_SETUPS_H

typedef int INT;
typedef unsigned long DWORD;
typedef int UBOOL;
typedef float FLOAT;
typedef double DOUBLE;
typedef unsigned char BYTE;

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    UBOOL Normalize();
};

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(const FVector &V, FLOAT InW) : FVector(V), W(InW) {}
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : FVector(InX, InY, InZ), W(InW) {}
};

struct FCoords {
    FVector Origin;
    FVector XAxis;
    FVector YAxis;
    FVector ZAxis;

    FCoords() {}
};

struct FMatrix {
    FLOAT M[4][4];

    FMatrix() {}
    FMatrix(const FPlane &InX, const FPlane &InY, const FPlane &InZ, const FPlane &InW);
    void operator*=(const FMatrix &Other);
    UBOOL operator==(const FMatrix &Other) const;
    FPlane TransformFPlane(const FPlane &P) const;
    FCoords Coords();
    FMatrix(FLOAT M00, FLOAT M01, FLOAT M02, FLOAT M03, FLOAT M10, FLOAT M11, FLOAT M12, FLOAT M13,
        FLOAT M20, FLOAT M21, FLOAT M22, FLOAT M23, FLOAT M30, FLOAT M31, FLOAT M32, FLOAT M33)
    {
        M[0][0] = M00; M[0][1] = M01; M[0][2] = M02; M[0][3] = M03;
        M[1][0] = M10; M[1][1] = M11; M[1][2] = M12; M[1][3] = M13;
        M[2][0] = M20; M[2][1] = M21; M[2][2] = M22; M[2][3] = M23;
        M[3][0] = M30; M[3][1] = M31; M[3][2] = M32; M[3][3] = M33;
    }
    FMatrix operator*(const FMatrix &Other) const;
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
    FColor operator+(FColor C) const;
};

typedef unsigned __int64 QWORD;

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

inline void operator delete(void *Ptr, const TCHAR *Tag)
{
    GMalloc->Free(Ptr);
}

void appMemcpy(void *Dest, const void *Src, INT Count);

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Add(INT Count, INT ElementSize);
    void Remove(INT Index, INT Count, INT ElementSize);
    void Empty()
    {
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
};

struct FSphere : public FPlane {
    FSphere() {}
    FSphere(const FVector &V, FLOAT InW) : FPlane(V, InW) {}
};

class UClass;

// Names of the engine's table, by index.
enum EName {
    NAME_None = 0,
    NAME_unk_d4 = 0xd4,
    NAME_unk_d5 = 0xd5,
    NAME_unk_180 = 0x180
};

class FName {
public:
    FName(EName Name) : Index(Name) {}

    INT Index;
};

class UObject {
public:
    static UObject *StaticLoadObject(class UClass *ObjectClass, UObject *InOuter, FName PackageName,
        FName GroupName, FName InName, const TCHAR *Filename, DWORD LoadFlags,
        class UPackageMap *Sandbox);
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
    void *Defaults;                     // 0xac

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

// FAKEMATCH: the original has one inline Cast. The retail link expands most uses and calls the
// out-of-line copy from a few, and this twin stands for the called uses.
template<class T> __declspec(noinline) T *CastCalled(UObject *Src)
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

    UMaterial *LinkedMaterial;          // 0x28
    FLOAT SpecificScaleCoeff;           // 0x2c
    INT bClimbable;                     // 0x30
    INT bNoSplitJump;                   // 0x34
    INT bNoStickyCam;                   // 0x38
    UMaterial *FallbackMaterial;        // 0x3c
    UMaterial *DefaultMaterial;         // 0x40
    DWORD UseFallback : 1;              // 0x44
    DWORD Validated : 1;
    DWORD IsSpecificVersion : 1;
    DWORD IsLinkInitialized : 1;
    DWORD bEchelonLightThrough : 1;
    DWORD bHideInEMFVision : 1;
    DWORD bHideInThermalVision : 1;
    BYTE SurfaceType;                   // 0x48
    BYTE OcclusionType;                 // 0x49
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
    virtual FBaseTexture *GetRenderInterface();                 // 0x8c
    virtual UBitmapMaterial *Get(DOUBLE Time, UViewport *Viewport);     // 0x90

    INT USize, VSize;                   // 0x4c
    INT UClamp, VClamp;                 // 0x54
    BYTE Format;                        // 0x5c
    BYTE UClampMode, VClampMode;        // 0x5d
};

class UTexture : public UBitmapMaterial {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BYTE unk_60[0x40];
    UMaterial *Detail;                  // 0xa0
    FLOAT DetailScale;                  // 0xa4
    BYTE unk_a8[0xc];
    DWORD bMasked : 1;                  // 0xb4
    DWORD bAlphaTexture : 1;
    DWORD bTwoSided : 1;
};

class UVertexColor : public URenderedMaterial {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UConstantMaterial : public URenderedMaterial {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    virtual FColor GetColor(FLOAT TimeSeconds);                 // 0x8c
};

// How a shader mixes with what is behind it.
enum EOutputBlending {
    OB_Normal,
    OB_Masked,
    OB_Modulate,
    OB_Translucent,
    OB_Invisible,
    OB_Brighten,
    OB_Darken
};

class UShader : public URenderedMaterial {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UMaterial *Diffuse;                 // 0x4c
    UMaterial *Opacity;                 // 0x50
    UMaterial *Specular;                // 0x54
    UMaterial *SpecularityMask;         // 0x58
    UMaterial *SelfIllumination;        // 0x5c
    UMaterial *SelfIlluminationMask;    // 0x60
    UMaterial *Detail;                  // 0x64
    FLOAT DetailScale;                  // 0x68
    BYTE OutputBlending;                // 0x6c
    DWORD TwoSided : 1;                 // 0x70
    DWORD Wireframe : 1;
    DWORD ModulateStaticLighting2X : 1;
    DWORD PerformLightingOnSpecularPass : 1;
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

struct FParticleProjectorInfo {
    UBitmapMaterial *BitmapMaterial;    // 0x00
    FMatrix Matrix;                     // 0x04
    UBOOL Projected;                    // 0x44
    INT BlendMode;                      // 0x48
};

class UParticleMaterial : public URenderedMaterial {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    INT ParticleBlending;               // 0x4c
    UBOOL BlendBetweenSubdivisions;     // 0x50
    UBOOL RenderTwoSided;               // 0x54
    UBOOL UseTFactor;                   // 0x58
    UBitmapMaterial *BitmapMaterial;    // 0x5c
    UBOOL AlphaTest;                    // 0x60
    INT AlphaRef;                       // 0x64
    UBOOL ZTest;                        // 0x68
    UBOOL ZWrite;                       // 0x6c
    UBOOL Wireframe;                    // 0x70
    DWORD AcceptsProjectors : 1;        // 0x74
    INT NumProjectors;                  // 0x78
    FParticleProjectorInfo Projectors[8];   // 0x7c
};

// How a projector mixes with the material below it, and the result with what is behind it.
enum EProjectorBlending {
    PB_None,
    PB_Modulate,
    PB_AlphaBlend,
    PB_Add
};

class UProjectorMaterial : public URenderedMaterial {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FMatrix Matrix;                     // 0x4c
    FMatrix GradientMatrix;             // 0x8c
    UBitmapMaterial *Gradient;          // 0xcc
    UMaterial *Projected;               // 0xd0
    UMaterial *BaseMaterial;            // 0xd4
    BYTE BaseMaterialBlending;          // 0xd8
    BYTE FrameBufferBlending;           // 0xd9
    DWORD bProjected : 1;               // 0xdc
    DWORD bProjectOnUnlit : 1;
    DWORD bGradient : 1;
    DWORD bProjectOnAlpha : 1;
    DWORD bProjectOnBackfaces : 1;
    DWORD bStaticProjector : 1;
    DWORD bBorderClampMode : 1;
    DWORD bTwoSided : 1;
};

class UCombiner : public UMaterial {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BYTE CombineOperation;              // 0x4c
    BYTE AlphaOperation;                // 0x4d
    UMaterial *Material1;               // 0x50
    UMaterial *Material2;               // 0x54
    UMaterial *Mask;                    // 0x58
    DWORD InvertMask : 1;               // 0x5c
    DWORD Modulate2X : 1;
    DWORD Modulate4X : 1;
};

class UModifier : public UMaterial {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UMaterial *Material;                // 0x4c
};

class UTexModifier : public UModifier {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    virtual FMatrix *GetMatrix(FLOAT TimeSeconds);              // 0x8c

    BYTE TexCoordSource;                // 0x50
    BYTE TexCoordCount;                 // 0x51
    DWORD TexCoordProjected : 1;        // 0x54
};

class UFinalBlend : public UModifier {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BYTE FrameBufferBlending;           // 0x50
    DWORD ZWrite : 1;                   // 0x54
    DWORD ZTest : 1;
    DWORD AlphaTest : 1;
    DWORD TwoSided : 1;
    BYTE AlphaRef;                      // 0x58
};

class UColorModifier : public UModifier {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FColor Color;                       // 0x50
    DWORD RenderTwoSided : 1;           // 0x54
    DWORD AlphaBlend : 1;
};

class UOpacityModifier : public UModifier {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UMaterial *Opacity;                 // 0x50
    DWORD bOverrideTexModifier : 1;     // 0x54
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
    UModifier *UsedModifier;            // 0x78
    UMaterial *Opacity;                 // 0x7c
    UBOOL OpacityOverrideTexModifier;   // 0x80

    FModifierInfo();
    void Scale(FLOAT Amount);
};

// The members are named by offset.
class UEchelonLightingMaterial : public UMaterial {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BYTE unk_4c;                        // 0x4c
    UBitmapMaterial *unk_50;            // 0x50
};

class ALevelInfo {
public:
    BYTE unk_0[0x348];
    UBitmapMaterial *DefaultTexture;    // 0x348
    UBitmapMaterial *pOmniAtten2D;      // 0x34c
    BYTE unk_350[4];
    UBitmapMaterial *unk_354;           // 0x354
    class UEchelonLightingMaterial *DefaultEchelonLightMaterial; // 0x358
    BYTE unk_35c[0x3a0 - 0x35c];
    UBitmapMaterial *pLinearAttenuationTexture; // 0x3a0
    UBitmapMaterial *pLateAttenuationTexture; // 0x3a4
    BYTE unk_3a8[0x3b0 - 0x3a8];
    FLOAT TimeSeconds;                  // 0x3b0
    BYTE unk_3b4[0x494 - 0x3b4];
    UBitmapMaterial *WhiteSquareTexture; // 0x494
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
    FD3DMaterialState *Get(FD3DMaterialState *Template);
};

struct D3DCOLORVALUE {
    FLOAT r, g, b, a;
};

// One light, laid out as Direct3D 8 takes it. 0x68 bytes.
struct D3DLIGHT8 {
    INT Type;                           // 0x00
    D3DCOLORVALUE Diffuse;              // 0x04
    D3DCOLORVALUE Specular;             // 0x14
    D3DCOLORVALUE Ambient;              // 0x24
    FVector Position;                   // 0x34
    FVector Direction;                  // 0x40
    FLOAT Range;                        // 0x4c
    FLOAT Falloff;                      // 0x50
    FLOAT Attenuation0;                 // 0x54
    FLOAT Attenuation1;                 // 0x58
    FLOAT Attenuation2;                 // 0x5c
    FLOAT Theta;                        // 0x60
    FLOAT Phi;                          // 0x64

    D3DLIGHT8() {}
};

#define D3DTSS_BORDERCOLOR 15
#define D3DTSS_MAGFILTER 16
#define D3DTSS_MINFILTER 17
#define D3DRS_STENCILENABLE 52
#define D3DRS_DIFFUSEMATERIALSOURCE 145
#define D3DRS_EMISSIVEMATERIALSOURCE 148

class IDirect3DDevice8 {
public:
    virtual void VirtualSlot0(); virtual void VirtualSlot1(); virtual void VirtualSlot2();
    virtual void VirtualSlot3(); virtual void VirtualSlot4();
    virtual long __stdcall ResourceManagerDiscardBytes(DWORD Bytes);  // 0x14
    virtual void VirtualSlot6(); virtual void VirtualSlot7(); virtual void VirtualSlot8();
    virtual void VirtualSlot9(); virtual void VirtualSlot10(); virtual void VirtualSlot11();
    virtual void VirtualSlot12(); virtual void VirtualSlot13(); virtual void VirtualSlot14();
    virtual void VirtualSlot15(); virtual void VirtualSlot16(); virtual void VirtualSlot17();
    virtual void VirtualSlot18(); virtual void VirtualSlot19(); virtual void VirtualSlot20();
    virtual void VirtualSlot21(); virtual void VirtualSlot22();
    virtual long __stdcall CreateVertexBuffer(DWORD Length, DWORD Usage, DWORD VertexFormat, DWORD Pool,
        struct IDirect3DVertexBuffer8 **VertexBuffer);
    virtual void VirtualSlot24(); virtual void VirtualSlot25(); virtual void VirtualSlot26();
    virtual void VirtualSlot27(); virtual void VirtualSlot28(); virtual void VirtualSlot29();
    virtual void VirtualSlot30(); virtual void VirtualSlot31(); virtual void VirtualSlot32();
    virtual void VirtualSlot33(); virtual void VirtualSlot34(); virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual long __stdcall SetTransform(DWORD Type, const FMatrix *Matrix);  // 0x94
    virtual void VirtualSlot38(); virtual void VirtualSlot39(); virtual void VirtualSlot40();
    virtual void VirtualSlot41(); virtual void VirtualSlot42(); virtual void VirtualSlot43();
    virtual void VirtualSlot44(); virtual void VirtualSlot45(); virtual void VirtualSlot46();
    virtual void VirtualSlot47(); virtual void VirtualSlot48(); virtual void VirtualSlot49();
    virtual long __stdcall SetRenderState(DWORD State, DWORD Value);  // 0xc8
    virtual void VirtualSlot51(); virtual void VirtualSlot52(); virtual void VirtualSlot53();
    virtual void VirtualSlot54(); virtual void VirtualSlot55(); virtual void VirtualSlot56();
    virtual void VirtualSlot57(); virtual void VirtualSlot58(); virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual long __stdcall SetTexture(DWORD Stage, void *Texture);  // 0xf4
    virtual void VirtualSlot62();
    virtual long __stdcall SetTextureStageState(DWORD Stage, DWORD Type, DWORD Value);  // 0xfc
    virtual void VirtualSlot64(); virtual void VirtualSlot65(); virtual void VirtualSlot66();
    virtual void VirtualSlot67(); virtual void VirtualSlot68(); virtual void VirtualSlot69();
    virtual void VirtualSlot70(); virtual void VirtualSlot71(); virtual void VirtualSlot72();
    virtual void VirtualSlot73(); virtual void VirtualSlot74();
    virtual long __stdcall CreateVertexShader(const DWORD *Declaration, const DWORD *Function,
        DWORD *Handle, DWORD Usage);
    virtual void VirtualSlot76(); virtual void VirtualSlot77(); virtual void VirtualSlot78();
    virtual long __stdcall SetVertexShaderConstant(DWORD Register, const void *Data, DWORD Count);  // 0x13c
    virtual void VirtualSlot80(); virtual void VirtualSlot81(); virtual void VirtualSlot82();
    virtual long __stdcall SetStreamSource(DWORD Stream, struct IDirect3DVertexBuffer8 *Buffer, DWORD Stride);  // 0x14c
};

class UD3DRenderDevice;

struct IDirect3DVertexBuffer8 {
    virtual long __stdcall QueryInterface(const void *Id, void **Object);
    virtual DWORD __stdcall AddRef();
    virtual DWORD __stdcall Release();
    virtual void __stdcall VirtualSlot3(); virtual void __stdcall VirtualSlot4();
    virtual void __stdcall VirtualSlot5(); virtual void __stdcall VirtualSlot6();
    virtual void __stdcall VirtualSlot7(); virtual void __stdcall VirtualSlot8();
    virtual void __stdcall VirtualSlot9(); virtual void __stdcall VirtualSlot10();
    virtual long __stdcall Lock(DWORD Offset, DWORD Size, BYTE **Data, DWORD Flags);
    virtual long __stdcall Unlock();
};

#pragma pack(push, 4)

struct FVertexComponent {
    DWORD Type;
    DWORD Function;

    FVertexComponent() {}
};

class FVertexStream {
public:
    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual INT GetStride();
    virtual INT GetSize();
    virtual INT HintDynamic();
    virtual INT UseNPatches();
    virtual INT GetComponents(FVertexComponent *Components);
    virtual void GetStreamData(void *Dest);
};

struct FStreamDeclaration {
    FVertexComponent Components[8];
    INT NumComponents;                  // 0x40

    FStreamDeclaration() : NumComponents(0) {}
    FStreamDeclaration(FVertexStream *Stream)
        : NumComponents(Stream->GetComponents(Components)) {}
};

struct FShaderDeclaration {
    FStreamDeclaration Streams[16];
    INT NumStreams;                     // 0x440

    FShaderDeclaration();
    UBOOL operator==(const FShaderDeclaration &Other) const;
};

// A vertex shader made for one vertex declaration.
struct FD3DVertexShader {
    DWORD Type;                         // 0x000
    FShaderDeclaration Declaration;     // 0x004
    DWORD *Tokens;                      // 0x448
    BYTE unk_44c[8];
    DWORD Handle;                       // 0x454
    UD3DRenderDevice *RenDev;           // 0x458
    FD3DVertexShader *NextShader;       // 0x45c

    FD3DVertexShader(UD3DRenderDevice *InRenDev, const FShaderDeclaration &InDeclaration);
    ~FD3DVertexShader();
};

struct FD3DFixedVertexShader : public FD3DVertexShader {
    FD3DFixedVertexShader(UD3DRenderDevice *InRenDev, const FShaderDeclaration &InDeclaration);
};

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
    virtual ~FD3DResource();
};

class FD3DVertexStream : public FD3DResource {
public:
    IDirect3DVertexBuffer8 *Direct3DVertexBuffer8;  // 0x24
    INT CachedSize;                     // 0x28

    FD3DVertexStream(UD3DRenderDevice *InRenDev, QWORD InCacheId) throw();
    FD3DVertexStream(UD3DRenderDevice *InRenDev)
        : FD3DResource(InRenDev, 0), Direct3DVertexBuffer8(0) {}
    virtual ~FD3DVertexStream();
    void Cache(FVertexStream *SourceStream);
};

class FD3DDynamicVertexStream : public FD3DVertexStream {
public:
    INT Tail;                           // 0x2c

    FD3DDynamicVertexStream(UD3DRenderDevice *InRenDev);
    void Reallocate(INT NewBufferSize);
    INT AddVertices(FVertexStream *Stream);
};

#pragma pack(pop)

struct FD3DStreamBinding {
    IDirect3DVertexBuffer8 *Buffer;
    INT Stride;
};

// What the device will be told before the next draw call, at 0x2fb58 of the render device.
struct FD3DDeferredState {
    UD3DRenderDevice *RenDev;           // 0x000
    BYTE unk_4[0x5c - 4];
    UBOOL Lighting;                     // 0x05c
    DWORD Ambient;                      // 0x060
    UBOOL ColorVertex;                  // 0x064
    BYTE unk_68[0x208 - 0x68];
    FMatrix Matrices[11];               // 0x208
    DWORD DirtyMatrices;                // 0x4c8
    DWORD VertexShader;                 // 0x4cc
    BYTE unk_4d0[4];
    FD3DStreamBinding Streams[16];      // 0x4d4
    BYTE unk_554[0x57c - 0x554];
    D3DLIGHT8 Lights[8];                // 0x57c
    UBOOL LightEnabled[8];              // 0x8bc
    BYTE unk_8dc[0xdac - 0x8dc];
    FD3DStreamBinding HardwareStreams[16];  // 0xdac
    BYTE unk_e2c[8];
    void *HardwareTextures[8];          // 0xe34

    void SetTexture(INT Stage, void *Texture);
    void UnSetVertexBuffer(IDirect3DVertexBuffer8 *VertexBuffer);
    void SetStream(INT Index, IDirect3DVertexBuffer8 *Buffer, INT Stride)
    {
        Streams[Index].Buffer = Buffer;
        Streams[Index].Stride = Stride;
    }
    __declspec(noinline) void SetMatrix(INT Index, const FMatrix *Matrix);
    void SetWorldMatrix(const FMatrix *Matrix)
    {
        appMemcpy(&Matrices[10], Matrix, sizeof(FMatrix));
        InvalidateMatrix(10);
    }
    void SetViewMatrix(const FMatrix *Matrix)
    {
        appMemcpy(&Matrices[8], Matrix, sizeof(FMatrix));
        InvalidateMatrix(8);
    }
    void InvalidateMatrix(INT Index) { DirtyMatrices |= 1 << Index; }
};

// The list of the device's cache that holds an id.
inline DWORD GetResourceHashIndex(QWORD CacheId)
{
    DWORD Low = (DWORD)CacheId;
    DWORD Index = (Low >> 4) & 0xff0;
    Index += (Low >> 16) & 0xf;
    Index ^= Low & 0xfff;
    return Index;
}

class UD3DRenderDevice {
public:
    FD3DVertexShader *GetVertexShader(DWORD Type, const FShaderDeclaration &Declaration);
    void SetBorderColor(DWORD Stage, DWORD Color)
    {
        if (BorderColors[Stage] != Color) {
            Direct3DDevice8->SetTextureStageState(Stage, D3DTSS_BORDERCOLOR, Color);
            BorderColors[Stage] = Color;
        }
    }

    FD3DResource *GetCachedResource(QWORD CacheId)
    {
        for (FD3DResource *Resource = ResourceHash[GetResourceHashIndex(CacheId)]; Resource;
             Resource = Resource->HashNext) {
            if (Resource->CacheId == CacheId) {
                return Resource;
            }
        }
        return 0;
    }

    BYTE unk_0[0x4c];
    UBOOL DetailTextures;               // 0x4c
    BYTE unk_50[0x5c - 0x50];
    UBOOL UseStencil;                   // 0x5c
    BYTE unk_60[0xb0 - 0x60];
    FD3DResource *ResourceList;         // 0xb0
    FD3DResource *ResourceHash[4096];   // 0xb4
    FD3DVertexShader *VertexShaders;    // 0x40b4
    BYTE unk_40b8[4];
    FD3DDynamicVertexStream *DynamicVertexStream;  // 0x40bc
    BYTE unk_40c0[0x40d8 - 0x40c0];
    UBOOL UseHardwareTL;                // 0x40d8
    BYTE unk_40dc[0x4100 - 0x40dc];
    UBOOL unk_4100;                     // 0x4100
    BYTE unk_4104[8];
    UBOOL unk_410c;                     // 0x410c
    UBOOL UseNPatches;                  // 0x4110
    BYTE unk_4114[0x4128 - 0x4114];
    INT LevelOfAnisotropy;              // 0x4128
    FLOAT DetailTexMipBias;             // 0x412c
    BYTE unk_4130[0x41d0 - 0x4130];
    DWORD MaxTextureBlendStages;        // 0x41d0
    DWORD MaxSimultaneousTextures;      // 0x41d4
    BYTE unk_41d8[0x41f4 - 0x41d8];
    DWORD MaxVertexIndex;               // 0x41f4
    INT MaxStreams;                     // 0x41f8
    BYTE unk_41fc[0x4658 - 0x41fc];
    DWORD DefaultTexAddress;            // 0x4658
    BYTE unk_465c[0x4698 - 0x465c];
    INT FrameCounter;                   // 0x4698
    BYTE unk_469c[0x46a4 - 0x469c];
    IDirect3DDevice8 *Direct3DDevice8;  // 0x46a4
    DWORD BackBufferWidth;              // 0x46a8
    DWORD BackBufferHeight;             // 0x46ac
    BYTE unk_46b0[0x2fb4c - 0x46b0];
    FArray ScratchVertices;             // 0x2fb4c
    FD3DDeferredState DeferredState;    // 0x2fb58
    BYTE unk_309ac[0x30d20 - 0x309ac];
    DWORD BorderColors[8];              // 0x30d20
    BYTE unk_30d40[0x30e24 - 0x30d40];
    void *unk_30e24;                    // 0x30e24
    BYTE unk_30e28[0x30e30 - 0x30e28];
    void *unk_30e30[4];                 // 0x30e30
    void *unk_30e40;                    // 0x30e40
    DWORD unk_30e44;                    // 0x30e44
    DWORD unk_30e48;                    // 0x30e48
    DWORD unk_30e4c;                    // 0x30e4c
    DWORD unk_30e50;                    // 0x30e50
    BYTE unk_30e54[0x30e5c - 0x30e54];
    void *unk_30e5c;                    // 0x30e5c
    BYTE unk_30e60[0x30f2c - 0x30e60];
    DWORD unk_30f2c;                    // 0x30f2c
    DWORD unk_30f30;                    // 0x30f30
    DWORD unk_30f34;                    // 0x30f34
    DWORD unk_30f38;                    // 0x30f38
    DWORD unk_30f3c;                    // 0x30f3c
    DWORD unk_30f40;                    // 0x30f40
    DWORD unk_30f44;                    // 0x30f44
    DWORD unk_30f48;                    // 0x30f48
    DWORD unk_30f4c;                    // 0x30f4c
    DWORD unk_30f50;                    // 0x30f50
    DWORD unk_30f54;                    // 0x30f54
    DWORD unk_30f58;                    // 0x30f58
    DWORD unk_30f5c;                    // 0x30f5c
    DWORD unk_30f60;                    // 0x30f60
    DWORD unk_30f64;                    // 0x30f64
    DWORD unk_30f68;                    // 0x30f68
    BYTE unk_30f6c[0x30fa4 - 0x30f6c];
    DWORD LitSpecularLightmapShader;    // 0x30fa4
    DWORD LitSpecularBlendShader;       // 0x30fa8
    DWORD LitSpecularAmbientShader;     // 0x30fac
    DWORD LitSpecularDynamicShader;     // 0x30fb0
};

inline void FD3DDeferredState::SetTexture(INT Stage, void *Texture)
{
    RenDev->Direct3DDevice8->SetTexture(Stage, Texture);
    HardwareTextures[Stage] = 0;
}

class FD3DTexture {
public:
    BYTE unk_0[0x30];
    void *CubeTexture;                  // 0x30
};

// The state that PushState and PopState save, from the vertex data to the passes of the material.
struct FRenderState {
    BYTE unk_0[0x38];
    FMatrix LocalToWorld;               // 0x38
    FMatrix WorldToCamera;              // 0x78
    FMatrix CameraToScreen;             // 0xb8
    FD3DVertexShader *VertexShader;     // 0xf8
    FD3DVertexStream *VertexStreams[16];            // 0xfc
    INT VertexStreamStrides[16];        // 0x13c
    INT NumVertexStreams;               // 0x17c
    BYTE unk_180[0x18c - 0x180];
    UBOOL DetailTextureEnabled;         // 0x18c
    UBOOL UseDynamicLighting;           // 0x190
    UBOOL UseStaticLighting;            // 0x194
    UBOOL LightingModulate2X;           // 0x198
    UBOOL LightingOnly;                 // 0x19c
    FD3DTexture *Lightmap;              // 0x1a0
    FSphere LitSphere;                  // 0x1a4
    DWORD AmbientColor;                 // 0x1b4
    D3DLIGHT8 Lights[8];                // 0x1b8
    UBOOL LightEnabled[8];              // 0x4f8
    BYTE unk_518[0x534 - 0x518];
    FD3DMaterialState *Passes[8];       // 0x534
    INT NumPasses;                      // 0x554
    INT unk_558;                        // 0x558
};

class FD3DRenderInterface;

// One way of drawing: what a material becomes, and how lights, transforms and vertex data reach the
// device.
class FD3DMaterialSetup {
public:
    virtual void Set(FD3DRenderInterface *RI);
    virtual void Restore(FD3DRenderInterface *RI);
    virtual bool UsesVertexShader();
    virtual void SetLight(FD3DRenderInterface *RI, INT Index, class FDynamicLight *Light);
    virtual void SetAmbientLight(FD3DRenderInterface *RI, FColor Color);
    virtual void EnableLighting(FD3DRenderInterface *RI, UBOOL UseDynamic, UBOOL UseStatic,
        FBaseTexture *Lightmap, UBOOL LightingOnly, FSphere LitSphere);
    virtual void SetTransform(FD3DRenderInterface *RI, INT Type, const FMatrix &Matrix);
    virtual INT SetVertexStreams(FD3DRenderInterface *RI, INT Type, FVertexStream **Streams,
        INT NumStreams);
    virtual INT SetDynamicStream(FD3DRenderInterface *RI, INT Type, FVertexStream *Stream);
    virtual void SetMaterial(FD3DRenderInterface *RI, UMaterial *Material, INT *NumPasses);
    virtual void VirtualSlot10(FD3DRenderInterface *RI);
};

template<class T> T *CheckMaterial(FD3DRenderInterface *RI, UMaterial *Material,
    FModifierInfo *ModifierInfo, UBOOL UseFallback);

template<class T> inline T Min(const T A, const T B)
{
    return A <= B ? A : B;
}

template<class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}

// The names of the member functions but CacheTexture are invented.
class FD3DRenderInterface {
public:
    FD3DTexture *CacheTexture(FBaseTexture *Texture);
    void SetStageTexture(UBitmapMaterial *Material, FD3DStageState *Stage);
    void SetStageTransform(FD3DStageState *Stage, FModifierInfo *ModifierInfo);
    void SetStageLightmap(FD3DStageState *Stage, FD3DTexture *Lightmap);
    void SetStageLightmapAlone(FD3DStageState *Stage, FD3DTexture *Lightmap, UBOOL StaticLighting);
    void SetStageTextureFactor(FD3DStageState *Stage);
    void SetStageDiffuseModulate(FD3DStageState *Stage, INT Unused);
    void SetStageCurrentModulate(FD3DStageState *Stage, INT Unused);
    void SetStageEnvironment(UBitmapMaterial *Material, FD3DStageState *Stage);
    void SetStageSpecular(UBitmapMaterial *Material, FD3DStageState *Stage, UBOOL Masked,
        UBOOL Unlit);
    void SetStageVertexColor(FD3DStageState *Stage, UVertexColor *Material);
    void SetFramebufferBlending(FModifierInfo *ModifierInfo);
    void SetDetailStage(UBitmapMaterial *Material, INT &PassIndex, INT &StageIndex,
        INT &ExtraStages, FModifierInfo ModifierInfo, UBOOL CheckBlending);
    UBOOL SetMaterialStages(UMaterial *Material, INT &PassIndex, INT &StageIndex,
        INT &ExtraStages, FModifierInfo ModifierInfo, UBOOL InvertAlpha, UBOOL Modulate);
    UBOOL SetBitmapMaterial(UMaterial *Material, FModifierInfo ModifierInfo);
    UBOOL SetShaderMaterial(UShader *Shader, FModifierInfo ModifierInfo);
    UBOOL SetLitSpecularMaterial(ULitSpecularMaterial *Material, FModifierInfo ModifierInfo);
    UBOOL SetProjectorMaterial(UProjectorMaterial *ProjectorMaterial, FModifierInfo ModifierInfo);
    UBOOL SetParticleMaterial(UParticleMaterial *ParticleMaterial, FModifierInfo ModifierInfo);

    virtual void VirtualSlot0(); virtual void VirtualSlot1(); virtual void VirtualSlot2();
    virtual void VirtualSlot3(); virtual void VirtualSlot4(); virtual void VirtualSlot5();
    virtual void VirtualSlot6(); virtual void VirtualSlot7();
    virtual void EnableColorWrite(UBOOL Alpha, UBOOL Red, UBOOL Green, UBOOL Blue);  // 0x20
    virtual void VirtualSlot9(); virtual void VirtualSlot10(); virtual void VirtualSlot11();
    virtual void VirtualSlot12(); virtual void VirtualSlot13(); virtual void VirtualSlot14();
    virtual void VirtualSlot15(); virtual void VirtualSlot16(); virtual void VirtualSlot17();
    virtual void VirtualSlot18(); virtual void VirtualSlot19(); virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void SetZBias(INT ZBias);  // 0x58
    virtual void VirtualSlot23(); virtual void VirtualSlot24(); virtual void VirtualSlot25();
    virtual void VirtualSlot26(); virtual void VirtualSlot27(); virtual void VirtualSlot28();
    virtual void VirtualSlot29(); virtual void VirtualSlot30(); virtual void VirtualSlot31();
    virtual void VirtualSlot32(); virtual void VirtualSlot33(); virtual void VirtualSlot34();
    virtual void VirtualSlot35(); virtual void VirtualSlot36(); virtual void VirtualSlot37();
    virtual void VirtualSlot38(); virtual void VirtualSlot39(); virtual void VirtualSlot40();
    virtual void VirtualSlot41(); virtual void VirtualSlot42();

    BYTE unk_4[8];
    BYTE EffectAlpha;                   // 0x0c
    BYTE unk_d[3];
    INT unk_10;                         // 0x10
    FD3DMaterialSetup *Setup;           // 0x14
    class AEffectSource *unk_18;        // 0x18
    BYTE unk_1c[8];
    UBOOL unk_24;                       // 0x24
    BYTE unk_28[0x104 - 0x28];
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

#endif
