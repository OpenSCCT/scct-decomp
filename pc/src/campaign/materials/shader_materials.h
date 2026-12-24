// shader_materials.h -- the SCX materials: one class for each shader family of the game
#ifndef CAMPAIGN_MATERIALS_SHADER_MATERIALS_H
#define CAMPAIGN_MATERIALS_SHADER_MATERIALS_H

#include "material.h"
#include "textures.h"

class AEOceanWaterInfo;

// Two rows of four, for texture coordinates.
struct FMatrix24 {
    FLOAT M[2][4];
};

struct FMatrix22 {
    FLOAT M[2][2];
};

struct FVector2 {
    FLOAT X, Y;
};

// Stands for a material slot of a list that has none. The value is retail's, the name is invented.
extern UMaterial *GNoMaterial;                          // 0x111b189c: 0xdeaddead

// The colors that the editor shows for a shader material, and for a deprecated one. Invented names.
extern FColor GShaderMaterialColor;                     // 0x111b18a0
extern FColor GDeprecatedMaterialColor;                 // 0x111b18a4

// Engine.TexTransform.TexFlipParams: 0x20 bytes
struct FTexFlipParams {
    FLOAT FramesU;  // 0x0
    FLOAT FramesV;  // 0x4
    FLOAT CurrFrameU;  // 0x8
    FLOAT CurrFrameV;  // 0xc
    FLOAT FlipSpeedU;  // 0x10
    FLOAT FlipSpeedV;  // 0x14
    FLOAT lastUpdateTime;  // 0x18
    DWORD UseRandomFrame : 1;  // 0x1c
    DWORD BlendBetweenFrames : 1;
};

// Engine.TexTransform: 0x4c bytes
class UTexTransform : public UObject {
public:
    virtual void Update(DOUBLE Time);                   // 24, the name is invented
    virtual void GetFlipParams(FTexFlipParams &Params); // 25

    FMatrix24 m_transform;  // 0x28
    FLOAT m_lastUpdateTime;  // 0x48

    DECLARE_LAZY_CLASS(UTexTransform)
};

enum EGlowType {
    GT_None,
    GT_Incandescent,
    GT_Fluorescent,
    GT_Sodium,
    GT_IndirectDayLight,
    GT_DirectDayLight,
};

// Engine.SCX_ALL_unlit_material: 0x58 bytes
class USCX_ALL_unlit_material : public URenderedMaterial {
public:
    void PostEditChange();
    void GetReferences(TArray<FMaterialReference> &References);
    INT MaterialUSize();
    INT MaterialVSize();
    UBitmapMaterial *GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
                                     BYTE &AlphaRef, UBOOL &Blended);
    void CollectStreamedTextures(TArray<UTexture *> &Textures);
    void CollectMaterials(TArray<UMaterial *> &Materials);
    void CheckTextures();
    void SetupPass(FRenderInterface *RI, FMaterialPass *Pass);
    bool SetupSecondPass(FRenderInterface *RI, FMaterialPass *Pass);
    void SetupThirdPass(FRenderInterface *RI, FMaterialPass *Pass);
    bool IsShaderMaterial();
    bool IsReflective();
    bool IsLit();
    bool IsTranslucent();
    bool WritesDepth();
    INT GetBlendingMode();
    bool IsSelfLit();
    FLOAT GetLightingTranslucency();
    bool CastsShadow();
    bool HasNormalMap();
    BYTE GetPunchThroughLevel(AActor *Owner);
    UMaterial *GetBaseMaterial();
    bool GetDisplayColor(FColor &Color);
    bool GetDescription(FString &Text);
    bool GetFlipParams(FTexFlipParams &Params);
    bool ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X, INT Y,
                      INT Indent);

    UMaterial *Base;  // 0x48
    DWORD bIsTransparent : 1;  // 0x4c
    BYTE Alpha;  // 0x50
    BYTE Brightness;  // 0x51
    BYTE Hue;  // 0x52
    BYTE Saturation;  // 0x53
    BYTE GlowType;  // 0x54 EGlowType

    DECLARE_LAZY_CLASS(USCX_ALL_unlit_material)
};

enum SpecSrc {
    SpecSrc_SRed,
    SpecSrc_SGreen,
    SpecSrc_SBlue,
    SpecSrc_NAlpha,
};

// Engine.SCX_basic_material.SCX_basic_material_state: 0x18 bytes
struct FSCX_basic_material_state {
    INT pad;  // 0x0
    BYTE SpecularExponentMapFactor;  // 0x4
    BYTE SpecularExponentLevel;  // 0x5
    BYTE SpecularMaskMapFactor;  // 0x6
    BYTE SpecularMaskLevel;  // 0x7
    BYTE SpecularFresnelTerm;  // 0x8
    BYTE LightingTranslucency;  // 0x9
    BYTE SpecularBrightness;  // 0xa
    BYTE SpecularHue;  // 0xb
    BYTE SpecularSaturation;  // 0xc
    BYTE DiffuseBrightness;  // 0xd
    BYTE DiffuseHue;  // 0xe
    BYTE DiffuseSaturation;  // 0xf
    BYTE EnvironmentBrightness;  // 0x10
    BYTE EnvironmentHue;  // 0x11
    BYTE EnvironmentSaturation;  // 0x12
    BYTE PunchThroughLevel;  // 0x13
    BYTE WaterLevel;  // 0x14
};

// Engine.SCX_basic_material: 0xd4 bytes
class USCX_basic_material : public URenderedMaterial {
public:
    void PostEditChange();
    void GetReferences(TArray<FMaterialReference> &References);
    INT MaterialUSize();
    INT MaterialVSize();
    UBitmapMaterial *GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
                                     BYTE &AlphaRef, UBOOL &Blended);
    void CollectStreamedTextures(TArray<UTexture *> &Textures);
    void CollectMaterials(TArray<UMaterial *> &Materials);
    void CheckTextures();
    void SetupPass(FRenderInterface *RI, FMaterialPass *Pass);
    bool SetupSecondPass(FRenderInterface *RI, FMaterialPass *Pass);
    void SetupThirdPass(FRenderInterface *RI, FMaterialPass *Pass);
    bool IsShaderMaterial();
    bool IsReflective();
    bool IsLit();
    bool IsTranslucent();
    bool WritesDepth();
    INT GetBlendingMode();
    bool IsSelfLit();
    FLOAT GetLightingTranslucency();
    bool CastsShadow();
    bool HasNormalMap();
    BYTE GetPunchThroughLevel(AActor *Owner);
    UMaterial *GetBaseMaterial();
    bool GetDisplayColor(FColor &Color);
    bool GetDescription(FString &Text);
    bool GetFlipParams(FTexFlipParams &Params);
    bool ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X, INT Y,
                      INT Indent);
    void SetShaderModel3();
    void ClearShaderModel3();
    void CheckCPUTextures(FFeedbackContext &Ar);

    UTexture *Base;  // 0x48
    UTexTransform *BaseTransform;  // 0x4c
    UTexture *Normal;  // 0x50
    UTexTransform *NormalTransform;  // 0x54
    UTexture *SpecularMask;  // 0x58
    UTexTransform *SpecularTransform;  // 0x5c
    UCubemap *Environment;  // 0x60
    UTexture *HeightMap;  // 0x64
    UTexture *HDRMask;  // 0x68
    INT pad;  // 0x6c
    BYTE SpecularSource;  // 0x70 SpecSrc
    BYTE SpecularExponentMapFactor;  // 0x71
    BYTE SpecularExponentLevel;  // 0x72
    BYTE SpecularMaskMapFactor;  // 0x73
    BYTE SpecularMaskLevel;  // 0x74
    BYTE SpecularFresnelTerm;  // 0x75
    BYTE HDRMaskMapFactor;  // 0x76
    BYTE HDRMaskLevel;  // 0x77
    BYTE LightingTranslucency;  // 0x78
    BYTE SpecularBrightness;  // 0x79
    BYTE SpecularHue;  // 0x7a
    BYTE SpecularSaturation;  // 0x7b
    BYTE DiffuseBrightness;  // 0x7c
    BYTE DiffuseHue;  // 0x7d
    BYTE DiffuseSaturation;  // 0x7e
    BYTE EnvironmentBrightness;  // 0x7f
    BYTE EnvironmentHue;  // 0x80
    BYTE EnvironmentSaturation;  // 0x81
    BYTE WrapBrightness;  // 0x82
    BYTE WrapHue;  // 0x83
    BYTE WrapSaturation;  // 0x84
    BYTE WrapLevel;  // 0x85
    BYTE PunchThroughLevel;  // 0x86
    BYTE WaterLevel;  // 0x87
    BYTE HeightScale;  // 0x88
    UTexture *Interior;  // 0x8c
    UTexTransform *InteriorTransform;  // 0x90
    UTexture *InteriorNormal;  // 0x94
    UTexTransform *InteriorNormalTransform;  // 0x98
    UTexture *RainNormal;  // 0x9c
    FLOAT RainScale;  // 0xa0
    FSCX_basic_material_state StateWet;  // 0xa4
    FSCX_basic_material_state StateRain;  // 0xbc

    DECLARE_LAZY_CLASS(USCX_basic_material)
};

// Engine.SCX_BSP_basic_material: 0x64 bytes
class USCX_BSP_basic_material : public URenderedMaterial {
public:
    void PostEditChange();
    void GetReferences(TArray<FMaterialReference> &References);
    INT MaterialUSize();
    INT MaterialVSize();
    UBitmapMaterial *GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
                                     BYTE &AlphaRef, UBOOL &Blended);
    void CollectStreamedTextures(TArray<UTexture *> &Textures);
    void CollectMaterials(TArray<UMaterial *> &Materials);
    void CheckTextures();
    void SetupPass(FRenderInterface *RI, FMaterialPass *Pass);
    bool SetupSecondPass(FRenderInterface *RI, FMaterialPass *Pass);
    void SetupThirdPass(FRenderInterface *RI, FMaterialPass *Pass);
    bool IsShaderMaterial();
    bool IsReflective();
    bool IsLit();
    bool IsTranslucent();
    bool WritesDepth();
    INT GetBlendingMode();
    bool IsSelfLit();
    FLOAT GetLightingTranslucency();
    bool CastsShadow();
    bool HasNormalMap();
    BYTE GetPunchThroughLevel(AActor *Owner);
    UMaterial *GetBaseMaterial();
    bool GetDisplayColor(FColor &Color);
    bool GetDescription(FString &Text);
    bool GetFlipParams(FTexFlipParams &Params);
    bool ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X, INT Y,
                      INT Indent);

    UMaterial *Base;  // 0x48
    UMaterial *Normal;  // 0x4c
    UMaterial *SpecularMask;  // 0x50
    BYTE DiffuseSpecularMaskMapFactor;  // 0x54
    BYTE DiffuseSpecularMaskLevel;  // 0x55
    BYTE SpecularExponentMapFactor;  // 0x56
    BYTE SpecularExponentLevel;  // 0x57
    BYTE SpecularMaskMapFactor;  // 0x58
    BYTE SpecularMaskLevel;  // 0x59
    BYTE SpecularMaskMapFactorR;  // 0x5a
    BYTE SpecularMaskMapFactorG;  // 0x5b
    BYTE SpecularMaskMapFactorB;  // 0x5c
    BYTE SpecularMaskExpMapFactorA;  // 0x5d
    BYTE SpecularBrightness;  // 0x5e
    BYTE SpecularHue;  // 0x5f
    BYTE SpecularSaturation;  // 0x60

    DECLARE_LAZY_CLASS(USCX_BSP_basic_material)
};

enum EMaskMode {
    eMaskMode_None,
    eMaskMode_Use,
    eMaskMode_Set,
};

enum EColorOP {
    eColorOP_Modulate,
    eColorOP_Modulate2X,
    eColorOP_Modulate4X,
};

// Engine.SCX_canvas_material: 0x98 bytes
class USCX_canvas_material : public URenderedMaterial {
public:
    void PostEditChange();
    void GetReferences(TArray<FMaterialReference> &References);
    INT MaterialUSize();
    INT MaterialVSize();
    UBitmapMaterial *GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
                                     BYTE &AlphaRef, UBOOL &Blended);
    void CollectStreamedTextures(TArray<UTexture *> &Textures);
    void CollectMaterials(TArray<UMaterial *> &Materials);
    void CheckTextures();
    void SetupPass(FRenderInterface *RI, FMaterialPass *Pass);
    bool SetupSecondPass(FRenderInterface *RI, FMaterialPass *Pass);
    void SetupThirdPass(FRenderInterface *RI, FMaterialPass *Pass);
    bool IsShaderMaterial();
    bool IsReflective();
    bool IsLit();
    bool IsTranslucent();
    bool WritesDepth();
    INT GetBlendingMode();
    bool IsSelfLit();
    FLOAT GetLightingTranslucency();
    bool CastsShadow();
    bool HasNormalMap();
    BYTE GetPunchThroughLevel(AActor *Owner);
    UMaterial *GetBaseMaterial();
    bool GetDisplayColor(FColor &Color);
    bool GetDescription(FString &Text);
    bool GetFlipParams(FTexFlipParams &Params);
    bool ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X, INT Y,
                      INT Indent);
    void SetShaderModel3();
    void ClearShaderModel3();
    void CheckCPUTextures(FFeedbackContext &Ar);

    UTexture *Base;  // 0x48
    FMatrix m_transformPos;  // 0x4c
    BYTE BlendingMode;  // 0x8c EBlendingMode
    DWORD ZTest : 1;  // 0x90
    DWORD ZWrite : 1;
    DWORD AlphaTest : 1;
    BYTE AlphaRef;  // 0x94
    BYTE m_eColorOp;  // 0x95 EColorOP
    BYTE m_eMaksMode;  // 0x96 EMaskMode

    DECLARE_LAZY_CLASS(USCX_canvas_material)
};

// Engine.SCX_CHR_basic_material: 0x64 bytes
class USCX_CHR_basic_material : public URenderedMaterial {
public:
    void PostEditChange();
    void GetReferences(TArray<FMaterialReference> &References);
    INT MaterialUSize();
    INT MaterialVSize();
    UBitmapMaterial *GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
                                     BYTE &AlphaRef, UBOOL &Blended);
    void CollectStreamedTextures(TArray<UTexture *> &Textures);
    void CollectMaterials(TArray<UMaterial *> &Materials);
    void CheckTextures();
    void SetupPass(FRenderInterface *RI, FMaterialPass *Pass);
    bool SetupSecondPass(FRenderInterface *RI, FMaterialPass *Pass);
    void SetupThirdPass(FRenderInterface *RI, FMaterialPass *Pass);
    bool IsShaderMaterial();
    bool IsReflective();
    bool IsLit();
    bool IsTranslucent();
    bool WritesDepth();
    INT GetBlendingMode();
    bool IsSelfLit();
    FLOAT GetLightingTranslucency();
    bool CastsShadow();
    bool HasNormalMap();
    BYTE GetPunchThroughLevel(AActor *Owner);
    UMaterial *GetBaseMaterial();
    bool GetDisplayColor(FColor &Color);
    bool GetDescription(FString &Text);
    bool GetFlipParams(FTexFlipParams &Params);
    bool ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X, INT Y,
                      INT Indent);

    UMaterial *Base;  // 0x48
    UMaterial *Normal;  // 0x4c
    UMaterial *SpecularMask;  // 0x50
    BYTE DiffuseSpecularMaskMapFactor;  // 0x54
    BYTE DiffuseSpecularMaskLevel;  // 0x55
    BYTE SpecularExponentMapFactor;  // 0x56
    BYTE SpecularExponentLevel;  // 0x57
    BYTE SpecularMaskMapFactor;  // 0x58
    BYTE SpecularMaskLevel;  // 0x59
    BYTE SpecularMaskMapFactorR;  // 0x5a
    BYTE SpecularMaskMapFactorG;  // 0x5b
    BYTE SpecularMaskMapFactorB;  // 0x5c
    BYTE SpecularMaskExpMapFactorA;  // 0x5d
    BYTE SpecularBrightness;  // 0x5e
    BYTE SpecularHue;  // 0x5f
    BYTE SpecularSaturation;  // 0x60

    DECLARE_LAZY_CLASS(USCX_CHR_basic_material)
};

// Engine.SCX_combine_material: 0x5c bytes
class USCX_combine_material : public URenderedMaterial {
public:
    void PostEditChange();
    void GetReferences(TArray<FMaterialReference> &References);
    INT MaterialUSize();
    INT MaterialVSize();
    UBitmapMaterial *GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
                                     BYTE &AlphaRef, UBOOL &Blended);
    void CollectStreamedTextures(TArray<UTexture *> &Textures);
    void CollectMaterials(TArray<UMaterial *> &Materials);
    void CheckTextures();
    void SetupPass(FRenderInterface *RI, FMaterialPass *Pass);
    bool SetupSecondPass(FRenderInterface *RI, FMaterialPass *Pass);
    void SetupThirdPass(FRenderInterface *RI, FMaterialPass *Pass);
    bool IsShaderMaterial();
    bool IsReflective();
    bool IsLit();
    bool IsTranslucent();
    bool WritesDepth();
    INT GetBlendingMode();
    bool IsSelfLit();
    FLOAT GetLightingTranslucency();
    bool CastsShadow();
    bool HasNormalMap();
    BYTE GetPunchThroughLevel(AActor *Owner);
    UMaterial *GetBaseMaterial();
    bool GetDisplayColor(FColor &Color);
    bool GetDescription(FString &Text);
    bool GetFlipParams(FTexFlipParams &Params);
    bool ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X, INT Y,
                      INT Indent);
    void SetShaderModel3();
    void ClearShaderModel3();

    UMaterial *Materials[5];  // 0x48

    DECLARE_LAZY_CLASS(USCX_combine_material)
};

// Engine.SCX_decal_material: 0x70 bytes
class USCX_decal_material : public URenderedMaterial {
public:
    void PostEditChange();
    void GetReferences(TArray<FMaterialReference> &References);
    INT MaterialUSize();
    INT MaterialVSize();
    UBitmapMaterial *GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
                                     BYTE &AlphaRef, UBOOL &Blended);
    void CollectStreamedTextures(TArray<UTexture *> &Textures);
    void CollectMaterials(TArray<UMaterial *> &Materials);
    void CheckTextures();
    void SetupPass(FRenderInterface *RI, FMaterialPass *Pass);
    bool SetupSecondPass(FRenderInterface *RI, FMaterialPass *Pass);
    void SetupThirdPass(FRenderInterface *RI, FMaterialPass *Pass);
    bool IsShaderMaterial();
    bool IsReflective();
    bool IsLit();
    bool IsTranslucent();
    bool WritesDepth();
    INT GetBlendingMode();
    bool IsSelfLit();
    FLOAT GetLightingTranslucency();
    bool CastsShadow();
    bool HasNormalMap();
    BYTE GetPunchThroughLevel(AActor *Owner);
    UMaterial *GetBaseMaterial();
    bool GetDisplayColor(FColor &Color);
    bool GetDescription(FString &Text);
    bool GetFlipParams(FTexFlipParams &Params);
    bool ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X, INT Y,
                      INT Indent);
    void SetShaderModel3();
    void ClearShaderModel3();
    void CheckCPUTextures(FFeedbackContext &Ar);

    DWORD PunchThrough : 1;  // 0x48
    DWORD ClearMask : 1;
    DWORD TestPunchThrough : 1;
    UTexture *decalsTexture[4];  // 0x4c
    FLOAT decalsFadeOut[4];  // 0x5c
    BYTE channelSelector[4];  // 0x6c

    DECLARE_LAZY_CLASS(USCX_decal_material)
};

// Engine.SCX_depth_material: 0x4c bytes
class USCX_depth_material : public URenderedMaterial {
public:
    void PostEditChange();
    void GetReferences(TArray<FMaterialReference> &References);
    INT MaterialUSize();
    INT MaterialVSize();
    UBitmapMaterial *GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
                                     BYTE &AlphaRef, UBOOL &Blended);
    void CollectStreamedTextures(TArray<UTexture *> &Textures);
    void CollectMaterials(TArray<UMaterial *> &Materials);
    void CheckTextures();
    void SetupPass(FRenderInterface *RI, FMaterialPass *Pass);
    bool SetupSecondPass(FRenderInterface *RI, FMaterialPass *Pass);
    void SetupThirdPass(FRenderInterface *RI, FMaterialPass *Pass);
    bool IsShaderMaterial();
    bool IsReflective();
    bool IsLit();
    bool IsTranslucent();
    bool WritesDepth();
    INT GetBlendingMode();
    bool IsSelfLit();
    FLOAT GetLightingTranslucency();
    bool CastsShadow();
    bool HasNormalMap();
    BYTE GetPunchThroughLevel(AActor *Owner);
    UMaterial *GetBaseMaterial();
    bool GetDisplayColor(FColor &Color);
    bool GetDescription(FString &Text);
    bool GetFlipParams(FTexFlipParams &Params);
    bool ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X, INT Y,
                      INT Indent);
    void SetShaderModel3();
    void ClearShaderModel3();

    UMaterial *OriginalMaterial;  // 0x48

    DECLARE_LAZY_CLASS(USCX_depth_material)
};

// Engine.SCX_eev_material: 0x8c bytes
class USCX_eev_material : public URenderedMaterial {
public:
    void PostEditChange();
    void GetReferences(TArray<FMaterialReference> &References);
    INT MaterialUSize();
    INT MaterialVSize();
    UBitmapMaterial *GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
                                     BYTE &AlphaRef, UBOOL &Blended);
    void CollectStreamedTextures(TArray<UTexture *> &Textures);
    void CollectMaterials(TArray<UMaterial *> &Materials);
    void CheckTextures();
    void SetupPass(FRenderInterface *RI, FMaterialPass *Pass);
    bool SetupSecondPass(FRenderInterface *RI, FMaterialPass *Pass);
    void SetupThirdPass(FRenderInterface *RI, FMaterialPass *Pass);
    bool IsShaderMaterial();
    bool IsReflective();
    bool IsLit();
    bool IsTranslucent();
    bool WritesDepth();
    INT GetBlendingMode();
    bool IsSelfLit();
    FLOAT GetLightingTranslucency();
    bool CastsShadow();
    bool HasNormalMap();
    BYTE GetPunchThroughLevel(AActor *Owner);
    UMaterial *GetBaseMaterial();
    bool GetDisplayColor(FColor &Color);
    bool GetDescription(FString &Text);
    bool GetFlipParams(FTexFlipParams &Params);
    bool ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X, INT Y,
                      INT Indent);
    void SetShaderModel3();
    void ClearShaderModel3();

    BYTE GlowBrightness;  // 0x48
    BYTE GlowHue;  // 0x49
    BYTE GlowSaturation;  // 0x4a
    BYTE GlowAmbient;  // 0x4b
    BYTE VolumeBrightness;  // 0x4c
    FVector VolumeVelocityA;  // 0x50
    FVector VolumeVelocityB;  // 0x5c
    FLOAT VolumeScaleA;  // 0x68
    FLOAT VolumeScaleB;  // 0x6c
    BYTE SideFade;  // 0x70
    UMaterial *OriginalMaterial;  // 0x74
    FLOAT Alpha;  // 0x78
    FPlane GlowColor;  // 0x7c

    DECLARE_LAZY_CLASS(USCX_eev_material)
};

// Engine.SCX_glass_material.SCX_glass_material_state: 0x14 bytes
struct FSCX_glass_material_state {
    INT pad;  // 0x0
    BYTE Alpha;  // 0x4
    BYTE SpecularExponentMapFactor;  // 0x5
    BYTE SpecularExponentLevel;  // 0x6
    BYTE SpecularMaskMapFactor;  // 0x7
    BYTE SpecularMaskLevel;  // 0x8
    BYTE SpecularFresnelTerm;  // 0x9
    BYTE LightingTranslucency;  // 0xa
    BYTE DiffuseBrightness;  // 0xb
    BYTE DiffuseHue;  // 0xc
    BYTE DiffuseSaturation;  // 0xd
    BYTE EnvironmentBrightness;  // 0xe
    BYTE EnvironmentHue;  // 0xf
    BYTE EnvironmentSaturation;  // 0x10
    BYTE WaterLevel;  // 0x11
};

// Engine.SCX_glass_material: 0xa8 bytes
class USCX_glass_material : public URenderedMaterial {
public:
    void PostEditChange();
    void GetReferences(TArray<FMaterialReference> &References);
    INT MaterialUSize();
    INT MaterialVSize();
    UBitmapMaterial *GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
                                     BYTE &AlphaRef, UBOOL &Blended);
    void CollectStreamedTextures(TArray<UTexture *> &Textures);
    void CollectMaterials(TArray<UMaterial *> &Materials);
    void CheckTextures();
    void SetupPass(FRenderInterface *RI, FMaterialPass *Pass);
    bool SetupSecondPass(FRenderInterface *RI, FMaterialPass *Pass);
    void SetupThirdPass(FRenderInterface *RI, FMaterialPass *Pass);
    bool IsShaderMaterial();
    bool IsReflective();
    bool IsLit();
    bool IsTranslucent();
    bool WritesDepth();
    INT GetBlendingMode();
    bool IsSelfLit();
    FLOAT GetLightingTranslucency();
    bool CastsShadow();
    bool HasNormalMap();
    BYTE GetPunchThroughLevel(AActor *Owner);
    UMaterial *GetBaseMaterial();
    bool GetDisplayColor(FColor &Color);
    bool GetDescription(FString &Text);
    bool GetFlipParams(FTexFlipParams &Params);
    bool ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X, INT Y,
                      INT Indent);
    void CheckCPUTextures(FFeedbackContext &Ar);
    virtual void SetShaderModel3Textures();         // 53
    virtual void ClearShaderModel3Textures();       // 54

    UTexture *Base;  // 0x48
    UTexTransform *BaseTransform;  // 0x4c
    UTexture *Normal;  // 0x50
    UTexTransform *NormalTransform;  // 0x54
    UCubemap *Environment;  // 0x58
    UTexture *HeightMap;  // 0x5c
    BYTE Alpha;  // 0x60
    DWORD bEnableZWrite : 1;  // 0x64
    DWORD bCastShadow : 1;
    BYTE SpecularExponentMapFactor;  // 0x68
    BYTE SpecularExponentLevel;  // 0x69
    BYTE SpecularMaskMapFactor;  // 0x6a
    BYTE SpecularMaskLevel;  // 0x6b
    BYTE SpecularFresnelTerm;  // 0x6c
    BYTE LightingTranslucency;  // 0x6d
    BYTE DiffuseBrightness;  // 0x6e
    BYTE DiffuseHue;  // 0x6f
    BYTE DiffuseSaturation;  // 0x70
    BYTE EnvironmentBrightness;  // 0x71
    BYTE EnvironmentHue;  // 0x72
    BYTE EnvironmentSaturation;  // 0x73
    BYTE WaterLevel;  // 0x74
    BYTE HeightScale;  // 0x75
    UTexture *RainNormal;  // 0x78
    FLOAT RainScale;  // 0x7c
    FSCX_glass_material_state StateWet;  // 0x80
    FSCX_glass_material_state StateRain;  // 0x94

    DECLARE_LAZY_CLASS(USCX_glass_material)
};

// Engine.SCX_glow_material: 0x64 bytes
class USCX_glow_material : public URenderedMaterial {
public:
    void PostEditChange();
    void GetReferences(TArray<FMaterialReference> &References);
    INT MaterialUSize();
    INT MaterialVSize();
    UBitmapMaterial *GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
                                     BYTE &AlphaRef, UBOOL &Blended);
    void CollectStreamedTextures(TArray<UTexture *> &Textures);
    void CollectMaterials(TArray<UMaterial *> &Materials);
    void CheckTextures();
    void SetupPass(FRenderInterface *RI, FMaterialPass *Pass);
    bool SetupSecondPass(FRenderInterface *RI, FMaterialPass *Pass);
    void SetupThirdPass(FRenderInterface *RI, FMaterialPass *Pass);
    bool IsShaderMaterial();
    bool IsReflective();
    bool IsLit();
    bool IsTranslucent();
    bool WritesDepth();
    INT GetBlendingMode();
    bool IsSelfLit();
    FLOAT GetLightingTranslucency();
    bool CastsShadow();
    bool HasNormalMap();
    BYTE GetPunchThroughLevel(AActor *Owner);
    UMaterial *GetBaseMaterial();
    bool GetDisplayColor(FColor &Color);
    bool GetDescription(FString &Text);
    bool GetFlipParams(FTexFlipParams &Params);
    bool ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X, INT Y,
                      INT Indent);
    void SetShaderModel3();
    void ClearShaderModel3();
    void CheckCPUTextures(FFeedbackContext &Ar);

    UTexture *Base;  // 0x48
    UTexture *Volume;  // 0x4c
    UTexTransform *GlowTransform;  // 0x50
    UTexTransform *VolumeTransform;  // 0x54
    FLOAT VolumeHeight;  // 0x58
    DWORD bRenderBase : 1;  // 0x5c
    DWORD bDistanceAmplify : 1;
    DWORD bSideFade : 1;
    BYTE Brightness;  // 0x60
    BYTE Hue;  // 0x61
    BYTE Saturation;  // 0x62

    DECLARE_LAZY_CLASS(USCX_glow_material)
};

// Engine.SCX_particle_material: 0x64 bytes
class USCX_particle_material : public URenderedMaterial {
public:
    void PostEditChange();
    void GetReferences(TArray<FMaterialReference> &References);
    INT MaterialUSize();
    INT MaterialVSize();
    UBitmapMaterial *GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
                                     BYTE &AlphaRef, UBOOL &Blended);
    void CollectStreamedTextures(TArray<UTexture *> &Textures);
    void CollectMaterials(TArray<UMaterial *> &Materials);
    void CheckTextures();
    void SetupPass(FRenderInterface *RI, FMaterialPass *Pass);
    bool SetupSecondPass(FRenderInterface *RI, FMaterialPass *Pass);
    void SetupThirdPass(FRenderInterface *RI, FMaterialPass *Pass);
    bool IsShaderMaterial();
    bool IsReflective();
    bool IsLit();
    bool IsTranslucent();
    bool WritesDepth();
    INT GetBlendingMode();
    bool IsSelfLit();
    FLOAT GetLightingTranslucency();
    bool CastsShadow();
    bool HasNormalMap();
    BYTE GetPunchThroughLevel(AActor *Owner);
    UMaterial *GetBaseMaterial();
    bool GetDisplayColor(FColor &Color);
    bool GetDescription(FString &Text);
    bool GetFlipParams(FTexFlipParams &Params);
    bool ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X, INT Y,
                      INT Indent);
    void SetShaderModel3();
    void ClearShaderModel3();
    void CheckCPUTextures(FFeedbackContext &Ar);

    BYTE DrawStyle;  // 0x48 EBlendingMode
    UTexture *Base;  // 0x4c
    UTexTransform *BaseTransform;  // 0x50
    UTexture *Normal;  // 0x54
    BYTE LightingTranslucency;  // 0x58
    BYTE AlphaRef;  // 0x59
    DWORD AlphaTest : 1;  // 0x5c
    DWORD ZTest : 1;
    DWORD ZWrite : 1;
    DWORD BlendBetweenSubdivisions : 1;
    DWORD UseRandomSubdivision : 1;
    FLOAT BrightnessFactor;  // 0x60

    DECLARE_LAZY_CLASS(USCX_particle_material)
};

// Engine.SCX_rain_material: 0x58 bytes
class USCX_rain_material : public URenderedMaterial {
public:
    void PostEditChange();
    void GetReferences(TArray<FMaterialReference> &References);
    INT MaterialUSize();
    INT MaterialVSize();
    UBitmapMaterial *GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
                                     BYTE &AlphaRef, UBOOL &Blended);
    void CollectStreamedTextures(TArray<UTexture *> &Textures);
    void CollectMaterials(TArray<UMaterial *> &Materials);
    void CheckTextures();
    void SetupPass(FRenderInterface *RI, FMaterialPass *Pass);
    bool SetupSecondPass(FRenderInterface *RI, FMaterialPass *Pass);
    void SetupThirdPass(FRenderInterface *RI, FMaterialPass *Pass);
    bool IsShaderMaterial();
    bool IsReflective();
    bool IsLit();
    bool IsTranslucent();
    bool WritesDepth();
    INT GetBlendingMode();
    bool IsSelfLit();
    FLOAT GetLightingTranslucency();
    bool CastsShadow();
    bool HasNormalMap();
    BYTE GetPunchThroughLevel(AActor *Owner);
    UMaterial *GetBaseMaterial();
    bool GetDisplayColor(FColor &Color);
    bool GetDescription(FString &Text);
    bool GetFlipParams(FTexFlipParams &Params);
    bool ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X, INT Y,
                      INT Indent);
    void CheckCPUTextures(FFeedbackContext &Ar);
    virtual void SetShaderModel3Textures() {}       // 53
    virtual void ClearShaderModel3Textures()        // 54
    {
        if (Base)
            Base->bShaderModel3 = 0;
    }

    UTexture *Base;  // 0x48
    UTexTransform *BaseTransform;  // 0x4c
    BYTE Alpha;  // 0x50
    BYTE DiffuseBrightness;  // 0x51
    BYTE DiffuseHue;  // 0x52
    BYTE DiffuseSaturation;  // 0x53
    BYTE AmbientBrightness;  // 0x54
    BYTE AmbientHue;  // 0x55
    BYTE AmbientSaturation;  // 0x56

    DECLARE_LAZY_CLASS(USCX_rain_material)
};

// Engine.SCX_reflection_material: 0x70 bytes
class USCX_reflection_material : public URenderedMaterial {
public:
    void PostEditChange();
    void GetReferences(TArray<FMaterialReference> &References);
    INT MaterialUSize();
    INT MaterialVSize();
    UBitmapMaterial *GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
                                     BYTE &AlphaRef, UBOOL &Blended);
    void CollectStreamedTextures(TArray<UTexture *> &Textures);
    void CollectMaterials(TArray<UMaterial *> &Materials);
    void CheckTextures();
    void SetupPass(FRenderInterface *RI, FMaterialPass *Pass);
    bool SetupSecondPass(FRenderInterface *RI, FMaterialPass *Pass);
    void SetupThirdPass(FRenderInterface *RI, FMaterialPass *Pass);
    bool IsShaderMaterial();
    bool IsReflective();
    bool IsLit();
    bool IsTranslucent();
    bool WritesDepth();
    INT GetBlendingMode();
    bool IsSelfLit();
    FLOAT GetLightingTranslucency();
    bool CastsShadow();
    bool HasNormalMap();
    BYTE GetPunchThroughLevel(AActor *Owner);
    UMaterial *GetBaseMaterial();
    bool GetDisplayColor(FColor &Color);
    bool GetDescription(FString &Text);
    bool GetFlipParams(FTexFlipParams &Params);
    bool ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X, INT Y,
                      INT Indent);
    void SetShaderModel3();
    void ClearShaderModel3();
    void CheckCPUTextures(FFeedbackContext &Ar);

    UTexture *Base;  // 0x48
    UTexture *Dirt;  // 0x4c
    UTexture *CleanMask;  // 0x50
    UTexTransform *CleanMaskTransform;  // 0x54
    BYTE Reflectivity;  // 0x58
    BYTE DiffuseBrightness;  // 0x59
    BYTE DiffuseHue;  // 0x5a
    BYTE DiffuseSaturation;  // 0x5b
    FPlane ReflectionPlane;  // 0x5c
    INT ZoneIdx;  // 0x6c

    DECLARE_LAZY_CLASS(USCX_reflection_material)
};

// Engine.SCX_skin_material: 0x48 bytes
class USCX_skin_material : public URenderedMaterial {
public:
    void PostEditChange();
    void GetReferences(TArray<FMaterialReference> &References);
    INT MaterialUSize();
    INT MaterialVSize();
    UBitmapMaterial *GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
                                     BYTE &AlphaRef, UBOOL &Blended);
    void CollectStreamedTextures(TArray<UTexture *> &Textures);
    void CollectMaterials(TArray<UMaterial *> &Materials);
    void CheckTextures();
    void SetupPass(FRenderInterface *RI, FMaterialPass *Pass);
    bool SetupSecondPass(FRenderInterface *RI, FMaterialPass *Pass);
    void SetupThirdPass(FRenderInterface *RI, FMaterialPass *Pass);
    bool IsShaderMaterial();
    bool IsReflective();
    bool IsLit();
    bool IsTranslucent();
    bool WritesDepth();
    INT GetBlendingMode();
    bool IsSelfLit();
    FLOAT GetLightingTranslucency();
    bool CastsShadow();
    bool HasNormalMap();
    BYTE GetPunchThroughLevel(AActor *Owner);
    UMaterial *GetBaseMaterial();
    bool GetDisplayColor(FColor &Color);
    bool GetDescription(FString &Text);
    bool GetFlipParams(FTexFlipParams &Params);
    bool ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X, INT Y,
                      INT Indent);

    DECLARE_LAZY_CLASS(USCX_skin_material)
};

// Engine.SCX_state_material: 0x54 bytes
class USCX_state_material : public URenderedMaterial {
public:
    void PostEditChange();
    void GetReferences(TArray<FMaterialReference> &References);
    INT MaterialUSize();
    INT MaterialVSize();
    UBitmapMaterial *GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
                                     BYTE &AlphaRef, UBOOL &Blended);
    void CollectStreamedTextures(TArray<UTexture *> &Textures);
    void CollectMaterials(TArray<UMaterial *> &Materials);
    void CheckTextures();
    void SetupPass(FRenderInterface *RI, FMaterialPass *Pass);
    bool SetupSecondPass(FRenderInterface *RI, FMaterialPass *Pass);
    void SetupThirdPass(FRenderInterface *RI, FMaterialPass *Pass);
    bool IsShaderMaterial();
    bool IsReflective();
    bool IsLit();
    bool IsTranslucent();
    bool WritesDepth();
    INT GetBlendingMode();
    bool IsSelfLit();
    FLOAT GetLightingTranslucency();
    bool CastsShadow();
    bool HasNormalMap();
    BYTE GetPunchThroughLevel(AActor *Owner);
    UMaterial *GetBaseMaterial();
    bool GetDisplayColor(FColor &Color);
    bool GetDescription(FString &Text);
    bool GetFlipParams(FTexFlipParams &Params);
    bool ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X, INT Y,
                      INT Indent);
    void SetShaderModel3();
    void ClearShaderModel3();

    // The material for the state that a pass asks for. The name is invented.
    UMaterial *GetStateMaterial(const FMaterialPass *Pass);          // 0x115c30

    UMaterial *Default;  // 0x48
    UMaterial *Off;  // 0x4c
    UMaterial *Damaged;  // 0x50

    DECLARE_LAZY_CLASS(USCX_state_material)
};

// Engine.SCX_STM_basic_material: 0x64 bytes
class USCX_STM_basic_material : public URenderedMaterial {
public:
    void PostEditChange();
    void GetReferences(TArray<FMaterialReference> &References);
    INT MaterialUSize();
    INT MaterialVSize();
    UBitmapMaterial *GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
                                     BYTE &AlphaRef, UBOOL &Blended);
    void CollectStreamedTextures(TArray<UTexture *> &Textures);
    void CollectMaterials(TArray<UMaterial *> &Materials);
    void CheckTextures();
    void SetupPass(FRenderInterface *RI, FMaterialPass *Pass);
    bool SetupSecondPass(FRenderInterface *RI, FMaterialPass *Pass);
    void SetupThirdPass(FRenderInterface *RI, FMaterialPass *Pass);
    bool IsShaderMaterial();
    bool IsReflective();
    bool IsLit();
    bool IsTranslucent();
    bool WritesDepth();
    INT GetBlendingMode();
    bool IsSelfLit();
    FLOAT GetLightingTranslucency();
    bool CastsShadow();
    bool HasNormalMap();
    BYTE GetPunchThroughLevel(AActor *Owner);
    UMaterial *GetBaseMaterial();
    bool GetDisplayColor(FColor &Color);
    bool GetDescription(FString &Text);
    bool GetFlipParams(FTexFlipParams &Params);
    bool ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X, INT Y,
                      INT Indent);

    UMaterial *Base;  // 0x48
    UMaterial *Normal;  // 0x4c
    UMaterial *SpecularMask;  // 0x50
    BYTE DiffuseSpecularMaskMapFactor;  // 0x54
    BYTE DiffuseSpecularMaskLevel;  // 0x55
    BYTE SpecularExponentMapFactor;  // 0x56
    BYTE SpecularExponentLevel;  // 0x57
    BYTE SpecularMaskMapFactor;  // 0x58
    BYTE SpecularMaskLevel;  // 0x59
    BYTE SpecularMaskMapFactorR;  // 0x5a
    BYTE SpecularMaskMapFactorG;  // 0x5b
    BYTE SpecularMaskMapFactorB;  // 0x5c
    BYTE SpecularMaskExpMapFactorA;  // 0x5d
    BYTE SpecularBrightness;  // 0x5e
    BYTE SpecularHue;  // 0x5f
    BYTE SpecularSaturation;  // 0x60

    DECLARE_LAZY_CLASS(USCX_STM_basic_material)
};

// Engine.SCX_thermalvision_material: 0x60 bytes
class USCX_thermalvision_material : public URenderedMaterial {
public:
    void PostEditChange();
    void GetReferences(TArray<FMaterialReference> &References);
    INT MaterialUSize();
    INT MaterialVSize();
    UBitmapMaterial *GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
                                     BYTE &AlphaRef, UBOOL &Blended);
    void CollectStreamedTextures(TArray<UTexture *> &Textures);
    void CollectMaterials(TArray<UMaterial *> &Materials);
    void CheckTextures();
    void SetupPass(FRenderInterface *RI, FMaterialPass *Pass);
    bool SetupSecondPass(FRenderInterface *RI, FMaterialPass *Pass);
    void SetupThirdPass(FRenderInterface *RI, FMaterialPass *Pass);
    bool IsShaderMaterial();
    bool IsReflective();
    bool IsLit();
    bool IsTranslucent();
    bool WritesDepth();
    INT GetBlendingMode();
    bool IsSelfLit();
    FLOAT GetLightingTranslucency();
    bool CastsShadow();
    bool HasNormalMap();
    BYTE GetPunchThroughLevel(AActor *Owner);
    UMaterial *GetBaseMaterial();
    bool GetDisplayColor(FColor &Color);
    bool GetDescription(FString &Text);
    bool GetFlipParams(FTexFlipParams &Params);
    bool ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X, INT Y,
                      INT Indent);
    void SetShaderModel3();
    void ClearShaderModel3();
    virtual void SetSideFadeIntensity(FLOAT NewIntensity) { SideFadeIntensity = NewIntensity; }     // 53
    virtual void SetThermalOpacity(FLOAT NewOpacity) { ThermalOpacity = NewOpacity; }   // 54
    virtual void SetThermalRange(FLOAT NewFar, FLOAT NewNear)                           // 55
    {
        fThermalFar = NewFar;
        fThermalNear = NewNear;
    }

    UMaterial *BaseMaterial;  // 0x48
    FLOAT SideFadeIntensity;  // 0x4c
    FLOAT ThermalOpacity;  // 0x50
    FLOAT fThermalFar;  // 0x54
    FLOAT fThermalNear;  // 0x58
    DWORD bZWrite : 1;  // 0x5c
    DWORD bFadeWithAlpha : 1;
    DWORD bUseTexAlpha : 1;

    DECLARE_LAZY_CLASS(USCX_thermalvision_material)
};

enum ELightingMode {
    Lighting_None,
    Lighting_Vertex,
};

// Engine.SCX_unlit_material: 0x58 bytes
class USCX_unlit_material : public URenderedMaterial {
public:
    void PostEditChange();
    void GetReferences(TArray<FMaterialReference> &References);
    INT MaterialUSize();
    INT MaterialVSize();
    UBitmapMaterial *GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
                                     BYTE &AlphaRef, UBOOL &Blended);
    void CollectStreamedTextures(TArray<UTexture *> &Textures);
    void CollectMaterials(TArray<UMaterial *> &Materials);
    void CheckTextures();
    void SetupPass(FRenderInterface *RI, FMaterialPass *Pass);
    bool SetupSecondPass(FRenderInterface *RI, FMaterialPass *Pass);
    void SetupThirdPass(FRenderInterface *RI, FMaterialPass *Pass);
    bool IsShaderMaterial();
    bool IsReflective();
    bool IsLit();
    bool IsTranslucent();
    bool WritesDepth();
    INT GetBlendingMode();
    bool IsSelfLit();
    FLOAT GetLightingTranslucency();
    bool CastsShadow();
    bool HasNormalMap();
    BYTE GetPunchThroughLevel(AActor *Owner);
    UMaterial *GetBaseMaterial();
    bool GetDisplayColor(FColor &Color);
    bool GetDescription(FString &Text);
    bool GetFlipParams(FTexFlipParams &Params);
    bool ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X, INT Y,
                      INT Indent);
    void SetShaderModel3();
    void ClearShaderModel3();
    void CheckCPUTextures(FFeedbackContext &Ar);

    UTexture *Base;  // 0x48
    UTexTransform *BaseTransform;  // 0x4c
    BYTE Alpha;  // 0x50
    BYTE BlendingMode;  // 0x51 EBlendingMode
    BYTE LightingMode;  // 0x52 ELightingMode
    BYTE Brightness;  // 0x53
    BYTE Hue;  // 0x54
    BYTE Saturation;  // 0x55

    DECLARE_LAZY_CLASS(USCX_unlit_material)
};

// Engine.SCX_volumetric_material: 0x4c bytes
class USCX_volumetric_material : public URenderedMaterial {
public:
    void PostEditChange();
    void GetReferences(TArray<FMaterialReference> &References);
    INT MaterialUSize();
    INT MaterialVSize();
    UBitmapMaterial *GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
                                     BYTE &AlphaRef, UBOOL &Blended);
    void CollectStreamedTextures(TArray<UTexture *> &Textures);
    void CollectMaterials(TArray<UMaterial *> &Materials);
    void CheckTextures();
    void SetupPass(FRenderInterface *RI, FMaterialPass *Pass);
    bool SetupSecondPass(FRenderInterface *RI, FMaterialPass *Pass);
    void SetupThirdPass(FRenderInterface *RI, FMaterialPass *Pass);
    bool IsShaderMaterial();
    bool IsReflective();
    bool IsLit();
    bool IsTranslucent();
    bool WritesDepth();
    INT GetBlendingMode();
    bool IsSelfLit();
    FLOAT GetLightingTranslucency();
    bool CastsShadow();
    bool HasNormalMap();
    BYTE GetPunchThroughLevel(AActor *Owner);
    UMaterial *GetBaseMaterial();
    bool GetDisplayColor(FColor &Color);
    bool GetDescription(FString &Text);
    bool GetFlipParams(FTexFlipParams &Params);
    bool ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X, INT Y,
                      INT Indent);

    BYTE FogBrightness;  // 0x48
    BYTE FogHue;  // 0x49
    BYTE FogSaturation;  // 0x4a

    DECLARE_LAZY_CLASS(USCX_volumetric_material)
};

// Engine.SCX_water_material: 0x94 bytes
class USCX_water_material : public URenderedMaterial {
public:
    void PostEditChange();
    void GetReferences(TArray<FMaterialReference> &References);
    INT MaterialUSize();
    INT MaterialVSize();
    UBitmapMaterial *GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
                                     BYTE &AlphaRef, UBOOL &Blended);
    void CollectStreamedTextures(TArray<UTexture *> &Textures);
    void CollectMaterials(TArray<UMaterial *> &Materials);
    void CheckTextures();
    void SetupPass(FRenderInterface *RI, FMaterialPass *Pass);
    bool SetupSecondPass(FRenderInterface *RI, FMaterialPass *Pass);
    void SetupThirdPass(FRenderInterface *RI, FMaterialPass *Pass);
    bool IsShaderMaterial();
    bool IsReflective();
    bool IsLit();
    bool IsTranslucent();
    bool WritesDepth();
    INT GetBlendingMode();
    bool IsSelfLit();
    FLOAT GetLightingTranslucency();
    bool CastsShadow();
    bool HasNormalMap();
    BYTE GetPunchThroughLevel(AActor *Owner);
    UMaterial *GetBaseMaterial();
    bool GetDisplayColor(FColor &Color);
    bool GetDescription(FString &Text);
    bool GetFlipParams(FTexFlipParams &Params);
    bool ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X, INT Y,
                      INT Indent);
    void CheckCPUTextures(FFeedbackContext &Ar);
    virtual void SetThermalRange(FLOAT NewFar, FLOAT NewNear)                           // 53
    {
        fThermalFar = NewFar;
        fThermalNear = NewNear;
    }
    virtual void SetShaderModel3Textures() {}       // 54
    virtual void ClearShaderModel3Textures();       // 55

    UTexture *Refraction;  // 0x48
    UTexture *Environment;  // 0x4c
    BYTE WaterBrightness;  // 0x50
    BYTE WaterHue;  // 0x51
    BYTE WaterSaturation;  // 0x52
    BYTE RefrBrightness;  // 0x53
    BYTE RefrHue;  // 0x54
    BYTE RefrSaturation;  // 0x55
    BYTE EnvBrightness;  // 0x56
    BYTE EnvHue;  // 0x57
    BYTE EnvSaturation;  // 0x58
    BYTE Fresnel;  // 0x59
    FLOAT RefrDepth;  // 0x5c
    FLOAT RefrAttenuation;  // 0x60
    FLOAT RefrTexSize;  // 0x64
    INT m_patchSet;  // 0x68
    AEOceanWaterInfo *m_oceanwater_info;  // 0x6c
    FVector m_Min;  // 0x70
    FVector m_Max;  // 0x7c
    FLOAT fThermalFar;  // 0x88
    FLOAT fThermalNear;  // 0x8c
    DWORD m_bWireFrame : 1;  // 0x90

    DECLARE_LAZY_CLASS(USCX_water_material)
};

// Engine.SCX_gui_material: 0x6c bytes
class USCX_gui_material : public URenderedMaterial {
public:
    void PostEditChange();
    void GetReferences(TArray<FMaterialReference> &References);
    INT MaterialUSize();
    INT MaterialVSize();
    UBitmapMaterial *GetSimpleBitmap(UBOOL &Glows, UBOOL &Unlit, UBOOL &TwoSided, UBOOL &Masked,
                                     BYTE &AlphaRef, UBOOL &Blended);
    void CollectStreamedTextures(TArray<UTexture *> &Textures);
    void CollectMaterials(TArray<UMaterial *> &Materials);
    void CheckTextures();
    void SetupPass(FRenderInterface *RI, FMaterialPass *Pass);
    bool SetupSecondPass(FRenderInterface *RI, FMaterialPass *Pass);
    void SetupThirdPass(FRenderInterface *RI, FMaterialPass *Pass);
    bool IsShaderMaterial();
    bool IsReflective();
    bool IsLit();
    bool IsTranslucent();
    bool WritesDepth();
    INT GetBlendingMode();
    bool IsSelfLit();
    FLOAT GetLightingTranslucency();
    bool CastsShadow();
    bool HasNormalMap();
    BYTE GetPunchThroughLevel(AActor *Owner);
    UMaterial *GetBaseMaterial();
    bool GetDisplayColor(FColor &Color);
    bool GetDescription(FString &Text);
    bool GetFlipParams(FTexFlipParams &Params);
    bool ListTextures(FBeginTextureFunc Begin, FDrawTextureFunc Draw, void *Context, INT X, INT Y,
                      INT Indent);
    void SetShaderModel3();
    void ClearShaderModel3();
    void CheckCPUTextures(FFeedbackContext &Ar);

    UTexture *Base;  // 0x48
    FMatrix22 TransformPos;  // 0x4c
    FVector2 Pivot;  // 0x5c
    BYTE BlendingMode;  // 0x64 EBlendingMode
    DWORD UVAddressClamp : 1;  // 0x68

    DECLARE_LAZY_CLASS(USCX_gui_material)
};

#endif // CAMPAIGN_MATERIALS_SHADER_MATERIALS_H
