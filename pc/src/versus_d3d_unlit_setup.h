// versus_d3d_unlit_setup.h -- the materials, the pass state and the render interface as the setup
// without lights sees them. The material classes carry the script classes' names, and
// FD3DMaterialState the name of its allocation tag. The other names are invented unless a comment
// says otherwise. The offsets come from the binary.

#ifndef VERSUS_D3D_UNLIT_SETUP_H
#define VERSUS_D3D_UNLIT_SETUP_H

typedef int INT;
typedef unsigned long DWORD;
typedef int UBOOL;
typedef float FLOAT;
typedef unsigned char BYTE;
typedef unsigned short TCHAR;

struct FPlane {
    FLOAT X, Y, Z, W;

    FPlane() {}
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : X(InX), Y(InY), Z(InZ), W(InW) {}
};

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
    static FMatrix Identity;
};

struct FColor {
    union {
        struct {
            BYTE B, G, R, A;
        };
        DWORD DWColor;
    };
};

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;
extern const TCHAR D3DMaterialStateTag[];       // L"D3DMaterialState"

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
    BYTE *Defaults;                     // 0xac: the default object

    UObject *GetDefaultObject() { return (UObject *)Defaults; }
};

inline UBOOL UObject::IsA(UClass *SomeBase) const
{
    for (UClass *TempClass = Class; TempClass; TempClass = TempClass->SuperClass) {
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

template<class T> inline T *GetDefault()
{
    return Cast<T>(T::StaticClass()->GetDefaultObject());
}

class UMaterial : public UObject {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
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
};

enum D3DTEXTUREOP {
    D3DTOP_SELECTARG1 = 2,
    D3DTOP_SELECTARG2 = 3,
    D3DTOP_MODULATE = 4
};

#define D3DTA_CURRENT 1
#define D3DTA_TEXTURE 2
#define D3DTA_TFACTOR 3

enum D3DBLEND {
    D3DBLEND_ZERO = 1,
    D3DBLEND_SRCCOLOR = 3,
    D3DBLEND_SRCALPHA = 5,
    D3DBLEND_INVSRCALPHA = 6,
    D3DBLEND_DESTCOLOR = 9
};

#define D3DTTFF_COUNT3 3
#define D3DTSS_TCI_CAMERASPACEPOSITION 0x20000

class FD3DTexture;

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

class UD3DRenderDevice {
public:
    BYTE unk_0[0x30fbc];
    DWORD FogShader;                    // 0x30fbc
};

// The state that the render interface saves and restores as a whole.
struct FRenderState {
    BYTE unk_0[0x198];
    UBOOL LightingModulate2X;           // 0x198
    BYTE unk_19c[0x51c - 0x19c];
    FLOAT FogStart, FogEnd;             // 0x51c
    BYTE unk_524[4];
    UBOOL SavedFogEnabled;              // 0x528
    FColor SavedFogColor;               // 0x52c
    BYTE unk_530[4];
    FD3DMaterialState *Passes[8];       // 0x534
    INT NumPasses;                      // 0x554
    INT unk_558;                        // 0x558
};

class FD3DRenderInterface {
public:
    void SetStageTexture(UBitmapMaterial *Material, FD3DStageState *Stage);
    void SetStageTransform(FD3DStageState *Stage, FModifierInfo *ModifierInfo);
    UBOOL SetBitmapMaterial(UMaterial *Material, FModifierInfo ModifierInfo);
    UBOOL SetProjectorMaterial(UProjectorMaterial *ProjectorMaterial, FModifierInfo ModifierInfo);
    UBOOL SetParticleMaterial(UParticleMaterial *ParticleMaterial, FModifierInfo ModifierInfo);

    BYTE unk_0[0x104];
    BYTE unk_104;                       // 0x104
    UD3DRenderDevice *RenDev;           // 0x108
    BYTE unk_10c[0x2af10 - 0x10c];
    FRenderState *CurrentState;         // 0x2af10
    FD3DMaterialState DefaultMaterialState;     // 0x2af14
    INT unk_2b344;                      // 0x2b344
    FD3DMaterialStateArray MaterialStates;      // 0x2b348
    UBOOL unk_2b354;                    // 0x2b354
};

// Finds the material of a class behind its modifiers and collects what the modifiers ask for.
template<class T> T *CheckMaterial(FD3DRenderInterface *RI, UMaterial *Material,
    FModifierInfo *ModifierInfo, UBOOL UseFallback);

// The setup for lit materials with the lights left out. Its vtable is at 0x30bea4. The name is a
// placeholder, and so are the slots that this function does not call.
class UnnamedMaterialSetup_10c0bec8 {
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
    virtual void SetMaterial(FD3DRenderInterface *RI, UMaterial *Material, INT *NumPasses);  // 0x24

    UBOOL SetShaderMaterial(FD3DRenderInterface *RI, UShader *Shader, FModifierInfo ModifierInfo);
    UBOOL SetLitSpecularMaterial(FD3DRenderInterface *RI, ULitSpecularMaterial *Material,
        FModifierInfo ModifierInfo);
};

#endif
