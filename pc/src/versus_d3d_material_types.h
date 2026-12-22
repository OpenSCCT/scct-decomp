// versus_d3d_material_types.h -- the materials as the Direct3D render interface sees them, the
// modifier record built from a modifier chain, and the render interface itself. The class names of
// the materials are the script classes'. The offsets come from the binary.

#ifndef VERSUS_D3D_MATERIAL_TYPES_H
#define VERSUS_D3D_MATERIAL_TYPES_H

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

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    UBOOL Normalize();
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
    FCoords Coords();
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

    UClass *GetSuperClass() const { return SuperClass; }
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

    BYTE unk_28[0x24];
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

#include "versus_d3d_material_state.h"

class UD3DRenderDevice;
struct FRenderState;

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
};

#endif
